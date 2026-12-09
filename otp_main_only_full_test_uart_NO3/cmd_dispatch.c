#include "cmd_dispatch.h"
#include "cmd_uart.h"
#include "asm_swint.h"
#include "otp_patch.h"
#include "v2_swint_request.h"
#include "ls_hal_otp_ctrl.h"
#include "ls_hal_sm4.h"
#include "ls_soc_gpio.h"
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#define CRYPTO_BUSY_GPIO    PH00

typedef int8_t (*cmd_handler_t)(const uint8_t *in, uint16_t in_len,
                                uint8_t *out, uint16_t *out_len);

#define PASSWORD_BYTES 33
static uint32_t s_busy_depth;

/**
 * @brief 进入密码运算计数，最外层调用拉高 PA05。
 */
void crypto_busy_enter(void)
{
    if (s_busy_depth++ == 0) {
        io_set_pin(CRYPTO_BUSY_GPIO);
    }
}

/**
 * @brief 退出密码运算计数，最外层调用结束时拉低 PA05。
 */
void crypto_busy_exit(void)
{
    if (s_busy_depth && --s_busy_depth == 0) {
        io_clr_pin(CRYPTO_BUSY_GPIO);
    }
}

/* ---------- 工具 ---------- */
/**
 * @brief 将 V2 返回值转换为串口应答的单字节状态码。
 * @param ret V2 返回的状态值。
 * @return 值 2 转换为 ACK_ERR_INVALID_ID，其他值转换为 int8_t。
 */
static int8_t map_status(int ret)
{
    if (ret == 2) {                     /* GenerateKey 非法 id 返回 +2 */
        return ACK_ERR_INVALID_ID;
    }
    return (int8_t)ret;
}

/**
 * @brief 擦除口令暂存区的全部 33 字节，包括旧口令的尾部。
 * @param pwd 待清零的口令缓冲区。
 */
static void clear_password(char *pwd)
{
    volatile char *bytes = pwd;

    for (size_t i = 0; i < PASSWORD_BYTES; i++)
        bytes[i] = 0;
}

/**
 * @brief 将串口口令复制到临时缓冲区，处理末尾 NUL 和超长口令。
 * @param in 口令原始字节。
 * @param in_len 口令字节数。
 * @param pwd 至少有 33 字节的输出缓冲区。
 * @param forward_overlong 为 true 时保留超长口令的前 33 字节，交由 V2 拒绝。
 * @return 复制成功返回 ACK_SUCCESS，包含 NUL 或当前路径要求拒绝超长口令时返回 ACK_ERR_INVALID_ID。
 */
static int8_t copy_password(const uint8_t *in, uint16_t in_len, char *pwd,
                            bool forward_overlong)
{
    if ((!forward_overlong && in_len >= PASSWORD_BYTES) || memchr(in, 0, in_len))
        return ACK_ERR_INVALID_ID;

    if (in_len >= PASSWORD_BYTES) {
        memcpy(pwd, in, PASSWORD_BYTES);
    } else {
        memcpy(pwd, in, in_len);
        pwd[in_len] = '\0';
    }
    return ACK_SUCCESS;
}

/* Explicit password for this request only. */
static char s_req_pwd[PASSWORD_BYTES];

/**
 * @brief 从请求固定字段后提取本次口令。
 * @param in 请求数据。
 * @param in_len 请求字节数。
 * @param fixed_len 固定字段的字节数。
 * @param pwd 输出指针，指向本帧口令暂存区。尾部为空时写入 NULL。
 * @param forward_overlong 是否把超长口令交由 V2 拒绝。
 * @return 解析成功返回 ACK_SUCCESS，固定字段不完整或口令格式有误时返回 ACK_ERR_INVALID_ID。
 */
static int8_t take_password(const uint8_t *in, uint16_t in_len, uint16_t fixed_len,
                            const char **pwd, bool forward_overlong)
{
    uint16_t pwd_len;

    if (in_len < fixed_len) {
        return ACK_ERR_INVALID_ID;
    }

    if (in_len == fixed_len) {
        *pwd = NULL;
        return ACK_SUCCESS;
    }

    pwd_len = (uint16_t)(in_len - fixed_len);
    if (copy_password(in + fixed_len, pwd_len, s_req_pwd, forward_overlong) != ACK_SUCCESS) {
        return ACK_ERR_INVALID_ID;
    }
    *pwd = s_req_pwd;
    return ACK_SUCCESS;
}

/* ---------- 0x01 PING ---------- */
/**
 * @brief 返回空数据的成功应答，供客户端确认串口连通。
 * @param in 无请求字段，参数保留给统一的处理函数接口。
 * @param in_len 请求无数据，处理函数忽略该长度。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 返回 ACK_SUCCESS。
 */
static int8_t h_ping(const uint8_t *in, uint16_t in_len,
                     uint8_t *out, uint16_t *out_len)
{
    (void)in; (void)in_len; (void)out;
    *out_len = 0;
    return ACK_SUCCESS;
}

/* ---------- 0x02 AUTH ---------- */
/**
 * @brief 核验本帧口令并擦除临时副本。
 * @param in 本帧口令字节。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_auth(const uint8_t *in, uint16_t in_len,
                     uint8_t *out, uint16_t *out_len)
{
    char pwd[PASSWORD_BYTES] = {0};
    int8_t st;
    int ret;

    (void)out;
    *out_len = 0;

    st = copy_password(in, in_len, pwd, true);
    if (st != ACK_SUCCESS) {
        clear_password(pwd);
        return st;
    }

    ret = Invoke_Check_password(pwd);
    clear_password(pwd);
    return map_status(ret);
}

/* ---------- 0x03 LOGOUT ---------- */
/**
 * @brief 为已有串口客户端返回空数据的登出应答。
 * @param in 无请求字段，参数保留给统一的处理函数接口。
 * @param in_len 请求无数据，处理函数忽略该长度。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 返回 ACK_SUCCESS。
 */
static int8_t h_logout(const uint8_t *in, uint16_t in_len,
                       uint8_t *out, uint16_t *out_len)
{
    (void)in; (void)in_len; (void)out;
    *out_len = 0;
    return ACK_SUCCESS;
}

/* ---------- 0x04 GET_INFO ---------- */
/**
 * @brief 返回协议版本、会话状态、功能位与测试固件标识。
 * @param in 无请求字段，参数保留给统一的处理函数接口。
 * @param in_len 请求无数据，处理函数忽略该长度。
 * @param out 4 字节设备信息输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 返回 ACK_SUCCESS。
 */
static int8_t h_get_info(const uint8_t *in, uint16_t in_len,
                         uint8_t *out, uint16_t *out_len)
{
    (void)in; (void)in_len;
    out[0] = 1;                        /* 协议版本 */
    out[1] = 0;                        /* 无鉴权会话 */
    out[2] = NO3_FEATURE_IMPORT_PASSWORD | NO3_FEATURE_SM4_GCM |
             NO3_FEATURE_SM2_INTERNAL_K;
#ifdef NO3_SRAM_TEST
    out[3] = 0x53;  /* GET_INFO identifies the SRAM fixture before mock OTP tests. */
#else
    out[3] = 0;
#endif
    *out_len = 4;
    return ACK_SUCCESS;
}

/* ---------- 0x05 SET_PASSWORD（产线专用） ---------- */
#if CMD_ENABLE_SET_PASSWORD
/**
 * @brief 把串口口令转换为 V2 使用的字符串并请求设置。
 * @param in 待设置的口令字节。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_set_password(const uint8_t *in, uint16_t in_len,
                             uint8_t *out, uint16_t *out_len)
{
    char pwd[33] = {0};
    int8_t st;

    (void)out;
    *out_len = 0;

    st = copy_password(in, in_len, pwd, true);
    if (st != ACK_SUCCESS) {
        return st;
    }
    st = map_status(Invoke_Set_password(pwd));
    clear_password(pwd);
    return st;
}
#endif

/* ---------- 0x06 CHECK_PASSWORD ---------- */
/**
 * @brief 向 V2 核验串口口令，再擦除临时副本。
 * @param in 待校验的口令字节。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_check_password(const uint8_t *in, uint16_t in_len,
                               uint8_t *out, uint16_t *out_len)
{
    char pwd[33] = {0};
    int8_t st;

    (void)out;
    *out_len = 0;

    st = copy_password(in, in_len, pwd, true);
    if (st != ACK_SUCCESS) {
        return st;
    }
    st = map_status(Invoke_Check_password(pwd));
    clear_password(pwd);
    return st;
}

/* ---------- 0x10 SM3 ---------- */
/**
 * @brief 计算本帧的 SM3 摘要。
 * @param in 待计算摘要的原始数据。
 * @param in_len 请求数据的字节数。
 * @param out 32 字节摘要输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm3(const uint8_t *in, uint16_t in_len,
                    uint8_t *out, uint16_t *out_len)
{
    int ret = Invoke_SM3_cal(in, in_len, out);
    if (ret != ACK_SUCCESS)
        return map_status(ret);
    *out_len = 32;
    return ACK_SUCCESS;
}

/* ---------- 0x11 GENKEY ---------- */
/**
 * @brief 解析 TMP 槽号并请求 V2 生成密钥。
 * @param in 单字节 TMP 槽号。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_genkey(const uint8_t *in, uint16_t in_len,
                       uint8_t *out, uint16_t *out_len)
{
    key_id_x id;
    int ret;

    (void)out;
    *out_len = 0;

    if (in_len != 1) {
        return ACK_ERR_INVALID_ID;
    }

    id = (key_id_x)in[0];

    ret = Invoke_GenerateKey(id);
    return map_status(ret);
}

/* ---------- 0x12 GETPUBKEY ---------- */
/**
 * @brief 从指定 SM2 私钥槽导出 64 字节公钥。
 * @param in 单字节源槽号。
 * @param in_len 请求数据的字节数。
 * @param out 64 字节公钥输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_getpubkey(const uint8_t *in, uint16_t in_len,
                          uint8_t *out, uint16_t *out_len)
{
    key_id_x id;
    int ret;

    if (in_len != 1) {
        return ACK_ERR_INVALID_ID;
    }

    id = (key_id_x)in[0];

    ret = Invoke_GetPubKey(id, out);
    if (ret != ACK_SUCCESS) {
        return map_status(ret);
    }

    *out_len = 64;
    return ACK_SUCCESS;
}

/* ---------- 0x13 SM4_EXPORT ---------- */
/**
 * @brief 解析导出参数和可选口令，返回 V2 加密的密钥包。
 * @param in 槽号、密文格式及可选口令。
 * @param in_len 请求数据的字节数。
 * @param out 包裹密文。SM4 密钥包为 112 字节，SM2 密钥包为 128 字节。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm4_export(const uint8_t *in, uint16_t in_len,
                           uint8_t *out, uint16_t *out_len)
{
    struct otp_export_request request = {
        .ciphertext = out, .capacity = CMD_MAX_DATA,
    };
    int ret;

    if (in_len < 2)
        return ACK_ERR_INVALID_ID;

    request.id = (key_id_x)in[0];
    request.standard_mode = in[1];
    ret = take_password(in, in_len, 2, &request.password, request.id == IDx_OTP_SM4);
    if (ret != ACK_SUCCESS)
        return ret;

    ret = Invoke_ExportKey(&request);
    if (ret != ACK_SUCCESS)
        return map_status(ret);

    *out_len = (request.id == IDx_OTP_SM4 || request.id == IDx_TMP_SM4) ? 112 : 128;
    return ACK_SUCCESS;
}

/* ---------- 0x14 KEY_IMPORT ---------- */
/**
 * @brief 按目标槽确定密钥包长度，将请求转交 V2 解包。
 * @param in 目标槽、解包槽、密文格式、密钥包及 OTP 解包所需口令。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_key_import(const uint8_t *in, uint16_t in_len,
                           uint8_t *out, uint16_t *out_len)
{
    struct otp_import_request request;
    uint16_t fixed_len;
    int ret;

    (void)out;
    *out_len = 0;
    if (in_len < 3)
        return ACK_ERR_INVALID_ID;

    request.target = (key_id_x)in[0];
    request.root = (key_id_x)in[1];
    request.standard_mode = in[2];
    request.ciphertext = (uint8_t *)in + 3;
    /* 目标槽交给 V2 校验，NO3 按槽类型确定密文边界。 */
    request.length = request.target == IDx_TMP_SM4 ? 0x70 : 0x80;
    fixed_len = 3u + request.length;

    request.password = NULL;
    if ((unsigned)request.root <= IDx_OTP_SM2_SIGN) {
        ret = take_password(in, in_len, fixed_len, &request.password, true);
        if (ret != ACK_SUCCESS)
            return ret;
    } else if (in_len != fixed_len) {
        return ACK_ERR_INVALID_ID;
    }

    return map_status(Invoke_ImportKey(&request));
}

/* ---------- 0x15 LOAD_PUBKEY ---------- */
/**
 * @brief 将外部公钥和实际长度转给 V2 校验并加载。
 * @param in 64 字节 SM2 公钥。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_load_pubkey(const uint8_t *in, uint16_t in_len,
                            uint8_t *out, uint16_t *out_len)
{
    int ret;

    (void)out;
    *out_len = 0;

    ret = Invoke_LoadPublicKeySized(in, in_len);
    return map_status(ret);
}

/* ---------- 0x16 KEY_STORE ---------- */
/**
 * @brief 解析 TMP 槽和本次口令，请求 V2 把该密钥固化到 OTP。
 * @param in TMP 槽号及口令。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_key_store(const uint8_t *in, uint16_t in_len,
                          uint8_t *out, uint16_t *out_len)
{
    const char *pwd;
    int ret;

    (void)out;
    *out_len = 0;

    /* 先用 take_password 确认帧中有槽号，再读取 in[0]。 */
    ret = take_password(in, in_len, 1, &pwd, true);
    if (ret != ACK_SUCCESS) {
        return ret;
    }

    return map_status(Invoke_StoreKey((key_id_x)in[0], pwd));
}

/* ---------- 0x17 KEY_LOAD ---------- */
/**
 * @brief 解析 OTP 槽和本次口令，请求 V2 将密钥加载到 SRAM。
 * @param in OTP 槽号及口令。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_key_load(const uint8_t *in, uint16_t in_len,
                         uint8_t *out, uint16_t *out_len)
{
    key_id_x id;
    const char *pwd;
    int ret;

    (void)out;
    *out_len = 0;
    ret = take_password(in, in_len, 1, &pwd, true);
    if (ret != ACK_SUCCESS)
        return ret;

    id = (key_id_x)in[0];
    return map_status(Invoke_Load_sram_otp(id, pwd));
}

/* ---------- 0x18 KEY_DESTROY ---------- */
/**
 * @brief 解析目标槽和可选口令，请求 V2 销毁密钥。
 * @param in 目标槽号。销毁 OTP 槽时还包含本次口令。
 * @param in_len 请求数据的字节数。
 * @param out 此命令无应答数据，参数保留给统一的处理函数接口。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_key_destroy(const uint8_t *in, uint16_t in_len,
                            uint8_t *out, uint16_t *out_len)
{
    const char *pwd;
    int ret;

    (void)out;
    *out_len = 0;

    /* 先用 take_password 确认帧中有槽号，再读取 in[0]。 */
    ret = take_password(in, in_len, 1, &pwd, true);
    if (ret != ACK_SUCCESS) {
        return ret;
    }

    return map_status(Invoke_DestroyKey((key_id_x)in[0], pwd));
}

/**
 * @brief 解析 0x20 短帧和 0x40 大帧共用的 SM4 ECB/CBC 请求。
 * @param in 槽号、模式、方向、可选口令、CBC IV 和待处理数据。
 * @param in_len 请求数据的字节数。
 * @param out 加密或解密结果。
 * @param out_len 写入应答数据长度。
 * @param max_data 调用方提供的最大输出容量。
 * @return 成功返回 ACK_SUCCESS，解析或 V2 处理失败时返回对应状态码。
 */
static int8_t sm4_crypt_common(const uint8_t *in, uint32_t in_len,
                               uint8_t *out, uint32_t *out_len,
                               uint32_t max_data)
{
    key_id_x id;
    sm4_mode_t mode;
    sm4_op_t op;
    uint8_t *iv = NULL;
    uint32_t iv_len = 0;
    const char *pwd = NULL;
    uint32_t hdr = 3;
    uint32_t data_len;
    uint8_t mode_raw;
    uint8_t pwd_len = 0;
    bool has_pwd;
    int ret;

    *out_len = 0;

    if (in_len < 3) {
        return ACK_ERR_INVALID_ID;
    }

    id = (key_id_x)in[0];
    mode_raw = in[1];
    op = (sm4_op_t)in[2];

    /* mode bit7=1 表示后面紧跟 [pwd_len][口令]（临时口令扩展） */
    has_pwd = (mode_raw & 0x80) != 0;
    mode = (sm4_mode_t)(mode_raw & 0x7F);
    if (mode != SM4_MODE_ECB && mode != SM4_MODE_CBC) {
        return ACK_ERR_INVALID_ID;
    }

    if (has_pwd) {
        if (in_len < 4) {
            return ACK_ERR_INVALID_ID;
        }
        pwd_len = in[3];
        if (in_len < 4u + pwd_len ||
            copy_password(in + 4, pwd_len, s_req_pwd, id == IDx_OTP_SM4) != ACK_SUCCESS) {
            return ACK_ERR_INVALID_ID;
        }
        pwd = s_req_pwd;
        hdr = 4 + pwd_len;
    }

    if (mode == SM4_MODE_CBC) {
        iv = (uint8_t *)in + hdr;
        iv_len = in_len - hdr;
        if (iv_len > 0x10)
            iv_len = 0x10;
        hdr += iv_len;
    }

    data_len = in_len - hdr;

    ret = Invoke_SM4_forward(id, mode, op, iv, (uint8_t *)in + hdr,
                             out, data_len, iv_len, max_data, pwd);
    if (ret != ACK_SUCCESS) {
        return map_status(ret);
    }

    *out_len = data_len;
    return ACK_SUCCESS;
}

/* ---------- 0x20 SM4_CRYPT（ECB/CBC，小数据） ---------- */
/**
 * @brief 按短帧容量执行 SM4 ECB 或 CBC。
 * @param in SM4 槽号、模式、方向、可选口令、CBC IV 和数据。
 * @param in_len 请求数据的字节数。
 * @param out 密文或明文输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm4_crypt(const uint8_t *in, uint16_t in_len,
                          uint8_t *out, uint16_t *out_len)
{
    uint32_t out32 = 0;
    int8_t status = sm4_crypt_common(in, in_len, out, &out32, CMD_MAX_DATA);

    if (status == ACK_SUCCESS && out32 <= 0xFFFFu) {
        *out_len = (uint16_t)out32;
    } else {
        *out_len = 0;
        if (status == ACK_SUCCESS) {
            status = CMD_ERR_TOO_LONG;
        }
    }
    return status;
}

/**
 * @brief 校验 GCM 短帧，将 IV、标签区、AAD 和数据重排成 V2 要求的连续缓冲区。
 * @param in 槽号、IV 和标签长度、AAD 和口令长度以及对应数据。
 * @param in_len 请求数据的字节数。
 * @param out 加密输出密文和标签，解密输出校验通过的明文。
 * @param out_len 写入应答数据长度。
 * @param encrypt 为 true 时加密，为 false 时校验标签并解密。
 * @return 成功返回 ACK_SUCCESS，解析、鉴权或 GCM 处理失败时返回对应状态码。
 */
static int8_t sm4_gcm_common(const uint8_t *in, uint16_t in_len,
                             uint8_t *out, uint16_t *out_len, bool encrypt)
{
    enum { HEADER_BYTES = 6 };
    uint8_t work[CMD_MAX_DATA + V2_SM4_GCM_TAG_BYTES];
    uint8_t *data;
    const char *password = NULL;
    uint16_t aad_len, data_len;
    uint8_t password_len;
    key_id_x id;
    int ret;

    *out_len = 0;
    if (in_len < HEADER_BYTES || in_len > CMD_MAX_DATA ||
        in[1] != V2_SM4_GCM_IV_BYTES || in[2] != V2_SM4_GCM_TAG_BYTES)
        return ACK_ERR_INVALID_ID;

    id = (key_id_x)in[0];
    aad_len = (uint16_t)(in[3] | ((uint16_t)in[4] << 8));
    password_len = in[5];
    in += HEADER_BYTES;
    in_len -= HEADER_BYTES;
    if (in_len < password_len + V2_SM4_GCM_IV_BYTES + aad_len +
                 (encrypt ? 0 : V2_SM4_GCM_TAG_BYTES))
        return ACK_ERR_INVALID_ID;
    if (password_len) {
        if (copy_password(in, password_len, s_req_pwd, id == IDx_OTP_SM4) != ACK_SUCCESS)
            return ACK_ERR_INVALID_ID;
        password = s_req_pwd;
        in += password_len;
        in_len -= password_len;
    }

    /* 按 V2 的连续缓冲布局拷贝 IV 和 AAD，并为标签留位。 */
    memcpy(work, in, V2_SM4_GCM_IV_BYTES);
    in += V2_SM4_GCM_IV_BYTES;
    memcpy(work + V2_SM4_GCM_HEADER_BYTES, in, aad_len);
    in += aad_len;
    data_len = in_len - V2_SM4_GCM_IV_BYTES - aad_len;
    if (!encrypt) {
        memcpy(work + V2_SM4_GCM_IV_BYTES, in, V2_SM4_GCM_TAG_BYTES);
        in += V2_SM4_GCM_TAG_BYTES;
        data_len -= V2_SM4_GCM_TAG_BYTES;
    }

    data = work + V2_SM4_GCM_HEADER_BYTES + aad_len;
    memcpy(data, in, data_len);

    ret = Invoke_SM4_forward(id, SM4_MODE_GCM,
                             encrypt ? SM4_OP_ENCRYPT : SM4_OP_DECRYPT,
                             work, data, data, data_len,
                             V2_SM4_GCM_HEADER_BYTES + aad_len, data_len, password);
    if (ret != ACK_SUCCESS)
        return map_status(ret);

    memcpy(out, data, data_len);
    if (encrypt) {
        memcpy(out + data_len, work + V2_SM4_GCM_IV_BYTES, V2_SM4_GCM_TAG_BYTES);
        data_len += V2_SM4_GCM_TAG_BYTES;
    }
    *out_len = data_len;
    return ACK_SUCCESS;
}

/**
 * @brief 处理 GCM 加密命令。
 * @param in GCM 帧头、可选口令、IV、AAD 和明文。
 * @param in_len 请求数据的字节数。
 * @param out 依次写入密文和 16 字节认证标签。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm4_gcm_enc(const uint8_t *in, uint16_t in_len,
                           uint8_t *out, uint16_t *out_len)
{
    return sm4_gcm_common(in, in_len, out, out_len, true);
}

/**
 * @brief 处理 GCM 解密命令，认证标签校验成功后才返回明文。
 * @param in GCM 帧头、可选口令、IV、AAD、标签和密文。
 * @param in_len 请求数据的字节数。
 * @param out 明文输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm4_gcm_dec(const uint8_t *in, uint16_t in_len,
                           uint8_t *out, uint16_t *out_len)
{
    return sm4_gcm_common(in, in_len, out, out_len, false);
}

/* ---------- 0x23 SM2_ENC ---------- */
/**
 * @brief 解析新格式标记、公钥和明文，交给 V2 使用内部随机数加密。
 * @param in 格式字节 0x80 或 0x81、64 字节公钥和 1 到 255 字节明文。
 * @param in_len 请求数据的字节数。
 * @param out 密文输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm2_enc(const uint8_t *in, uint16_t in_len,
                       uint8_t *out, uint16_t *out_len)
{
    enum { HEADER_BYTES = 1 + 64, NEW_FORMAT = 0x80 };
    uint32_t pt_len;
    int ret;

    /* 用新格式标记拒绝旧请求，避免把旧报文的随机数字段当作明文。 */
    if (in_len <= HEADER_BYTES || in_len > HEADER_BYTES + 255 ||
        (in[0] & 0xfeu) != NEW_FORMAT)
        return ACK_ERR_INVALID_ID;

    pt_len = in_len - HEADER_BYTES;
    ret = Invoke_SM2_encrypt(in + 1, in + HEADER_BYTES, pt_len,
                             out, CMD_MAX_DATA, (in[0] & 1u) != 0);
    if (ret != ACK_SUCCESS)
        return map_status(ret);

    *out_len = 96 + pt_len;
    return ACK_SUCCESS;
}

/* ---------- 0x24 SM2_DEC ---------- */
/**
 * @brief 解析 SM2 密文和预期明文长度，为 OTP 解密槽提取本次口令。
 * @param in 槽号、密文格式、两字节大端明文长度、密文和可选口令。
 * @param in_len 请求数据的字节数。
 * @param out 明文输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm2_dec(const uint8_t *in, uint16_t in_len,
                        uint8_t *out, uint16_t *out_len)
{
    key_id_x id;
    uint32_t std;
    uint32_t pt_len;
    uint32_t ct_len;
    uint32_t fixed_len;
    const char *pwd = NULL;
    int ret;

    if (in_len < 4) {
        return ACK_ERR_INVALID_ID;
    }

    id = (key_id_x)in[0];
    std = in[1];
    pt_len = ((uint32_t)in[2] << 8) | in[3];

    ct_len = 0x60 + pt_len;
    fixed_len = 4 + ct_len;
    if (in_len < fixed_len || id != IDx_OTP_SM2_DEC)
        ct_len = in_len - 4u;
    else {
        ret = take_password(in, in_len, (uint16_t)fixed_len, &pwd, true);
        if (ret != ACK_SUCCESS)
            return ret;
    }

    ret = Invoke_SM2_decryptForward(id, in + 4, ct_len, out, pt_len,
                                    std, CMD_MAX_DATA, pwd);
    if (ret != ACK_SUCCESS) {
        return map_status(ret);
    }

    *out_len = pt_len;
    return ACK_SUCCESS;
}

/* ---------- 0x30 SM2_SIGN ---------- */
/**
 * @brief 读取摘要和签名槽，由 V2 生成签名随机数并签名。
 * @param in 槽号、32 字节摘要及 OTP 签名槽所需口令。
 * @param in_len 请求数据的字节数。
 * @param out 64 字节签名输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_sm2_sign(const uint8_t *in, uint16_t in_len,
                         uint8_t *out, uint16_t *out_len)
{
    key_id_x id;
    const char *pwd = NULL;
    int ret;

    if (in_len < 1 + 32)
        return ACK_ERR_INVALID_ID;

    id = (key_id_x)in[0];
    /* 只有 OTP 签名帧携带口令，槽号由 V2 校验。 */
    if (id == IDx_OTP_SM2_SIGN) {
        ret = take_password(in, in_len, 1 + 32, &pwd, false);
        if (ret != ACK_SUCCESS)
            return ret;
    } else if (in_len != 1 + 32) {
        return ACK_ERR_INVALID_ID;
    }

    ret = Invoke_SM2_sign(id, in + 1, out, pwd);
    if (ret != ACK_SUCCESS) {
        return map_status(ret);
    }

    *out_len = 64;
    return ACK_SUCCESS;
}

/* ---------- 0x31 SM2_VERIFY ---------- */
/**
 * @brief 将公钥、摘要和签名交给 V2 验证。
 * @param in 64 字节公钥、32 字节摘要和签名。
 * @param in_len 请求数据的字节数。
 * @param out 一字节结果，1 表示验签通过，0 表示验签失败。
 * @param out_len 写入应答数据长度。
 * @return 参数有效时返回 ACK_SUCCESS，参数无效时返回 ACK_ERR_INVALID_ID。
 */
static int8_t h_sm2_verify(const uint8_t *in, uint16_t in_len,
                           uint8_t *out, uint16_t *out_len)
{
    int ret;

    if (in_len < 64 + 32) {
        return ACK_ERR_INVALID_ID;
    }

    ret = Invoke_SM2_verify(in, in + 64, in + 96, in_len - 96u);
    if (ret == ACK_ERR_INVALID_ID)
        return map_status(ret);
    out[0] = (ret == ACK_SUCCESS) ? 1 : 0;
    *out_len = 1;
    return ACK_SUCCESS;       /* 验签失败由结果字节体现 */
}

/* ---------- 0x50 SELFTEST ---------- */
/**
 * @brief 计算固定消息 abc 的 SM3 摘要并与已知值比较。
 * @return 一致时返回 0，调用失败或结果不一致时返回 -1。
 */
static int sm3_kat(void)
{
    static const uint8_t msg[] = "abc";
    static const uint8_t exp[32] = {
        0x66,0xC7,0xF0,0xF4,0x62,0xEE,0xED,0xD9,
        0xD1,0xF2,0xD4,0x6B,0xDC,0x10,0xE4,0xE2,
        0x41,0x67,0xC4,0x87,0x5C,0xF2,0xF7,0xA2,
        0x29,0x7D,0xA0,0x2B,0x8F,0x4B,0xA8,0xE0
    };
    uint8_t out[32];

    if (Invoke_SM3_cal(msg, 3, out) != ACK_SUCCESS)
        return ACK_ERR_GENERIC;
    return (memcmp(out, exp, 32) == 0) ? 0 : -1;
}

/**
 * @brief 通过 V2 以公开的固定测试向量完成 SM4 单块加密并比较密文。
 * @return 一致时返回 0，调用失败或结果不一致时返回 -1。
 */
static int sm4_kat(void)
{
    static const uint8_t key[16] = {
        0x01,0x23,0x45,0x67,0x89,0xAB,0xCD,0xEF,
        0xFE,0xDC,0xBA,0x98,0x76,0x54,0x32,0x10
    };
    static const uint8_t exp[16] = {
        0x68,0x1E,0xDF,0x34,0xD2,0x06,0x96,0x5E,
        0x86,0xB3,0xE9,0x4F,0x53,0x6E,0x42,0x46
    };
    uint8_t out[16];

    /* KAT 需要用标准原始密钥，不能用密钥槽接口 SM4_enc_dec_process；
     * 本地 HAL 的 MSP init 访问 CLIC，因此走 Invoke 的 M 模式调用门 */
    if (Invoke_SM4_KAT(key, out, sizeof(out)) != ACK_SUCCESS)
        return ACK_ERR_GENERIC;

    return (memcmp(out, exp, 16) == 0) ? 0 : -1;
}

/**
 * @brief 在临时签名槽 4 生成密钥，签名固定摘要并用对应公钥验签。
 * @return 各步均通过时返回 ACK_SUCCESS，否则返回失败步骤的状态码。
 */
static int sm2_sign_selftest(void)
{
    _Alignas(uint32_t) uint8_t public_key[64];
    _Alignas(uint32_t) uint8_t digest[32] = {0};
    _Alignas(uint32_t) uint8_t signature[64];
    int ret;

    /* 复用业务签名路径，生成测试密钥时会替换 RAM 槽 4 的原密钥。 */
    ret = Invoke_GenerateKey(IDx_TMP_SM2_SIGN);
    if (ret != ACK_SUCCESS)
        return ret;

    ret = Invoke_GetPubKey(IDx_TMP_SM2_SIGN, public_key);
    if (ret != ACK_SUCCESS)
        return ret;

    /* 签名随机数由 V2 内部硬件 TRNG 生成。临时槽无需口令。 */
    ret = Invoke_SM2_sign(IDx_TMP_SM2_SIGN, digest, signature, NULL);
    if (ret != ACK_SUCCESS)
        return ret;

    return Invoke_SM2_verify(public_key, digest, signature, sizeof(signature));
}

/**
 * @brief 按请求掩码运行 TRNG、SM3、SM4 和 SM2 生成、签名及验签自检。
 * @param in 可选的两字节大端掩码。空请求选择全部自检项。
 * @param in_len 请求数据的字节数。
 * @param out 4 字节大端失败位图，每个置位的位对应一个失败项。
 * @param out_len 写入应答数据长度。
 * @return 掩码长度有效时返回 ACK_SUCCESS，否则返回 ACK_ERR_INVALID_ID。
 */
static int8_t h_selftest(const uint8_t *in, uint16_t in_len,
                         uint8_t *out, uint16_t *out_len)
{
    uint32_t result = 0;
    uint32_t mask = 0xFFFF;

    if (in_len != 0 && in_len != 2)
        return ACK_ERR_INVALID_ID;
    if (in_len == 2) {
        mask = ((uint32_t)in[0] << 8) | in[1];
    }

    if ((mask & (1u << 0)) && Invoke_Security_TRNG_SelfTest() != 0) result |= (1u << 0);
    if ((mask & (1u << 1)) && sm3_kat() != 0)                       result |= (1u << 1);
    if ((mask & (1u << 2)) && sm4_kat() != 0)                       result |= (1u << 2);
    if ((mask & (1u << 3)) && sm2_sign_selftest() != 0)                    result |= (1u << 3);

    out[0] = (uint8_t)(result >> 24);
    out[1] = (uint8_t)(result >> 16);
    out[2] = (uint8_t)(result >> 8);
    out[3] = (uint8_t)result;
    *out_len = 4;
    return ACK_SUCCESS;
}

/* ---------- 0x60 GET_UID ---------- */
/**
 * @brief 通过 V2 读取 8 字节设备 UID 或批次信息。
 * @param in 可选的单字节类型，0 为 UID，1 为批次信息。
 * @param in_len 请求数据的字节数。
 * @param out 8 字节标识输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
static int8_t h_get_uid(const uint8_t *in, uint16_t in_len,
                        uint8_t *out, uint16_t *out_len)
{
    uint8_t type = (in_len >= 1) ? in[0] : 0;

    if (type == 0) {
        /* type 0：OTP 0x170 起始 8 字节唯一标识
         * 用户模式不能直接访问 OTP 控制器，走 M 模式 Invoke 调用门 */
        if (Invoke_HAL_OTP_Read(0x170, out, 8) != HAL_OK) {
            return ACK_ERR_GENERIC;
        }
    } else if (type == 1) {
        /* type 1：OTP 0x00 起始 8 字节生产信息（LotID + waferid） */
        if (Invoke_HAL_OTP_Read(0x00, out, 8) != HAL_OK) {
            return ACK_ERR_GENERIC;
        }
    } else {
        return ACK_ERR_INVALID_ID;
    }

    *out_len = 8;
    return ACK_SUCCESS;
}

/**
 * @brief 分发 0x40 SM4 大帧，处理完成后清除本帧暂存口令。
 * @param in 与 0x20 相同的 ECB/CBC 请求字段，数据部分最大 128 KiB。
 * @param in_len 请求数据的字节数。
 * @param out 密文或明文输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
int8_t cmd_bulk_dispatch(const uint8_t *in, uint32_t in_len,
                         uint8_t *out, uint32_t *out_len)
{
    int8_t status = sm4_crypt_common(in, in_len, out, out_len, CMD_BULK_MAX_DATA);

    clear_password(s_req_pwd);
    return status;
}

/**
 * @brief 分发 0x41 SM3 大帧，支持空消息摘要。
 * @param in 待计算摘要的原始数据，最多 128 KiB。
 * @param in_len 请求数据的字节数。
 * @param out 32 字节摘要输出缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 成功返回 ACK_SUCCESS，失败返回请求校验或 V2 状态码。
 */
int8_t cmd_sm3_bulk_dispatch(const uint8_t *in, uint32_t in_len,
                             uint8_t *out, uint32_t *out_len)
{
    if (in_len > CMD_BULK_MAX_DATA) {
        return ACK_ERR_INVALID_ID;
    }

    int ret = Invoke_SM3_cal(in, in_len, out);
    if (ret != ACK_SUCCESS)
        return map_status(ret);
    *out_len = 32;
    return ACK_SUCCESS;
}

/**
 * @brief 用固件内置参数执行调用门参数自检，返回每次调用的原始状态字节。
 * @param in SRAM 测试版可用 0x01 选择补充测试，常规测试使用空请求。
 * @param in_len 请求数据的字节数。
 * @param out 接收每次 V2 调用的单字节状态。
 * @param out_len 写入应答数据长度。
 * @return 已执行测试时返回 ACK_SUCCESS，请求格式无效时返回 ACK_ERR_INVALID_ID。
 */
static int8_t h_v2_sm4_parameter_test(const uint8_t *in, uint16_t in_len,
                                      uint8_t *out, uint16_t *out_len)
{
    _Alignas(uint32_t) uint8_t input[16] = {0};
    _Alignas(uint32_t) uint8_t output[16];
    _Alignas(uint32_t) uint8_t iv[16] = {0};

#ifdef NO3_SRAM_TEST
    /* Fixed invalid arguments for the V2 ABI; the UART selects only the test. */
    if (in_len == 1 && in[0] == 0x01) {
        _Alignas(uint32_t) uint8_t digest[32];

        out[0] = (uint8_t)Invoke_SM4_forward(IDx_TMP_SM4, SM4_MODE_CBC,
            SM4_OP_ENCRYPT, iv, input, output, sizeof(input), sizeof(iv) - 1,
            sizeof(output), NULL);
        out[1] = (uint8_t)Invoke_SM3_cal(NULL, 1, digest);
        *out_len = 2;
        return ACK_SUCCESS;
    }
#endif

    (void)in;
    *out_len = 0;
    if (in_len != 0)
        return ACK_ERR_INVALID_ID;

    out[0] = (uint8_t)Invoke_GenerateKey(IDx_TMP_SM4);
    out[1] = (uint8_t)Invoke_SM4_enc_dec_process(IDx_TMP_SM4, SM4_MODE_CBC,
        SM4_OP_ENCRYPT, iv, input, output, sizeof(input));
    out[2] = (uint8_t)Invoke_SM4_enc_dec_process(IDx_TMP_SM4, SM4_MODE_CBC,
        SM4_OP_ENCRYPT, iv, input, output, sizeof(input) - 1);
    out[3] = (uint8_t)Invoke_SM4_enc_dec_process(IDx_TMP_SM4, SM4_MODE_CBC,
        SM4_OP_ENCRYPT, NULL, input, output, sizeof(input));
    out[4] = (uint8_t)Invoke_SM4_enc_dec_process(IDx_TMP_SM4, SM4_MODE_ECB,
        SM4_OP_ENCRYPT, NULL, input, output, 0);
    out[5] = (uint8_t)Invoke_SM4_enc_dec_process(IDx_LOAD_PUBKEY, SM4_MODE_CBC,
        SM4_OP_ENCRYPT, iv, input, output, sizeof(input));

    *out_len = 6;
#ifdef NO3_SRAM_TEST
    _Alignas(uint32_t) uint8_t signature[64];
    out[6] = (uint8_t)Invoke_SM2_sign(IDx_TMP_SM2_SIGN, NULL, signature, NULL);
    *out_len = 7;
#endif
    return ACK_SUCCESS;
}

/* ---------- 命令表 ----------
 * 注意：0x40 SM4_BULK / 0x41 SM3_BULK 不在这里。
 * 它们使用 4 字节 LEN 和 128KB 缓冲，由 cmd_uart.c 的 bulk 状态机
 * 直接调用 cmd_bulk_dispatch() / cmd_sm3_bulk_dispatch()。
 * 本表的 handler 只接受 uint16 长度和 <=512B 输出。
 */
static const struct {
    uint8_t cmd;
    cmd_handler_t fn;
} s_cmd_table[] = {
    { CMD_PING,           h_ping           },
    { CMD_AUTH,           h_auth           },
    { CMD_LOGOUT,         h_logout         },
    { CMD_GET_INFO,       h_get_info       },
#if CMD_ENABLE_SET_PASSWORD
    { CMD_SET_PASSWORD,   h_set_password   },
#endif
    { CMD_CHECK_PASSWORD, h_check_password },
    { CMD_SM3,            h_sm3            },
    { CMD_GENKEY,         h_genkey         },
    { CMD_GETPUBKEY,      h_getpubkey      },
    { CMD_SM4_EXPORT,     h_sm4_export     },
    { CMD_KEY_IMPORT,     h_key_import     },
    { CMD_LOAD_PUBKEY,    h_load_pubkey    },
    { CMD_KEY_STORE,      h_key_store      },
    { CMD_KEY_LOAD,       h_key_load       },
    { CMD_KEY_DESTROY,    h_key_destroy    },
    { CMD_SM4_CRYPT,      h_sm4_crypt      },
    { CMD_SM4_GCM_ENC,    h_sm4_gcm_enc    },
    { CMD_SM4_GCM_DEC,    h_sm4_gcm_dec    },
    { CMD_SM2_ENC,        h_sm2_enc        },
    { CMD_SM2_DEC,        h_sm2_dec        },
    { CMD_SM2_SIGN,       h_sm2_sign       },
    { CMD_SM2_VERIFY,     h_sm2_verify     },
    { CMD_SELFTEST,       h_selftest       },
    { CMD_GET_UID,        h_get_uid        },
    { 0x7E, h_v2_sm4_parameter_test },
};

/**
 * @brief 按命令号查找短帧处理函数，执行后擦除本帧暂存口令。
 * @param cmd 串口命令号。
 * @param in 请求数据。
 * @param in_len 请求数据的字节数。
 * @param out 应答数据缓冲区。
 * @param out_len 写入应答数据长度。
 * @return 命令的处理结果，未注册的命令返回 CMD_ERR_UNKNOWN。
 */
int8_t cmd_dispatch(uint8_t cmd,
                    const uint8_t *in, uint16_t in_len,
                    uint8_t *out, uint16_t *out_len)
{
    for (unsigned i = 0; i < sizeof(s_cmd_table) / sizeof(s_cmd_table[0]); i++) {
        if (s_cmd_table[i].cmd == cmd) {
            int8_t status;
            /* PA05 由 Invoke_* 接口内部拉高，这里只负责分发 */
            status = s_cmd_table[i].fn(in, in_len, out, out_len);
            clear_password(s_req_pwd);
            return status;
        }
    }
    return CMD_ERR_UNKNOWN;
}
