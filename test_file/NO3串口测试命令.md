# NO3 串口测试命令

参考：

- `../file/otp/otp_要求/串口命令接口清单.md`
- `../file/otp/otp_要求/串口命令测试顺序.md`
- `../file/otp/otp_要求/串口命令接口验证文档.md`
- `../file/otp/otp_要求/空片验证流程.md`

适用固件：

```text
otp_main_only_full_test_uart_NO3
```

串口：

```text
UART1，115200 / 8N1，TX=PN04，RX=PN03
```

> 以下路径均相对于 `otp_patch` 目录；命令默认在 `otp_patch` 下执行。

> 本文是给客户的完整命令表，包含 OTP 读、写、销毁相关命令的格式。
>
> ⚠ 标记的命令会写 OTP 或销毁 OTP，常规测试不要发送；
> 只在产线或客户明确授权时执行。本文其余命令不写 OTP。
>
> SM3 统一用 `0x41`，SM4 统一用 `0x40`；短帧 SM3、SM4 ECB/CBC 不在本文范围。

---

## 1. 发送方式

### 1.1 小命令

PING、GET_INFO、GET_UID、AUTH、GENKEY、GETPUBKEY、KEY_STORE、
KEY_LOAD、KEY_DESTROY、SM2、SELFTEST 等：

- 串口工具用 **HEX 发送、HEX 显示**
- 帧格式：

```text
请求：5A | CMD | LEN_H | LEN_L | DATA
应答：5A | CMD | STATUS | LEN_H | LEN_L | DATA
```

- LEN 是 DATA 字节数，大端，最大 512B
- LEN 必须和实际 DATA 完全一致
- DATA 可以为 0B（LEN=0000）
- 口令按原始字节发送，不带结尾 `'\0'`

### 1.2 大数据命令 0x40 / 0x41

它们不是 2 字节 LEN，而是 **4 字节 LEN**：

```text
请求：5A | CMD | LEN0 | LEN1 | LEN2 | LEN3 | DATA
应答：5A | CMD | STATUS | LEN0 | LEN1 | LEN2 | LEN3 | DATA
```

- 0x41 的 DATA 最大 131072B（128KB）
- 0x40 的 DATA = 3B 参数 + 可选口令 + 可选 IV + 数据，
  数据部分最大 131072B
- 0x40 头部最多 `3 + 1 + 32 + 16 = 52B`，所以 0x40 的 LEN 最大为 131124B
- 上位机可以一次 write，也可以拆 n 次 write
- 固件收齐 LEN 后只处理一次，收完只回一帧
- 上位机也可以分 n 次 read 接收应答
- 不能再用 2 字节 LEN 的格式发 0x40/0x41

### 1.3 长度错误和异常帧行为

| 情况 | 设备行为 |
|---|---|
| LEN 比实际 DATA 大 | 继续等剩余字节；超时后丢弃，无应答 |
| LEN 比实际 DATA 小 | 多余字节被当成下一帧内容，可能吞掉下一帧 |
| 普通命令 LEN > 512 | 状态机直接丢弃，无应答 |
| 0x41 LEN > 131072 | 0x41 处理函数返回 `0xFE`（LEN 最大可收到 131124） |
| 0x40/0x41 LEN > 131124 | 帧层直接丢弃，无应答 |
| 未知 CMD | 返回 `0x02` |
| 帧头/长度字段损坏 | 当前实现直接丢弃并重新找 `0x5A`，不返回 `0x01` |

- 普通帧半帧超时：`CMD_FRAME_GAP_CNT = 0x4E20`
- 大数据帧空闲超时为 1 秒，从最后收到的字节计时。
- 整帧时限从帧头计时，4 字节长度字段收齐前为 2 秒。收齐合法长度后，时限为 2 秒加两倍
  115200 8N1 线速传输时间，包含 6 字节帧头，起点仍为原帧头。
  128 KiB 数据的大帧约为 24.8 秒。达到任一时限后丢弃未完成的帧，恢复接收下一帧。

128KB 不建议在串口助手里手工粘贴，直接用本文后面的 Python 脚本。

---

## 2. 状态码

| STATUS | 含义 |
|---|---|
| `00` | 成功 |
| `FF` | 通用错误（-1） |
| `FE` | id/参数/长度非法（-2） |
| `FD` | 权限不足/口令错误（-3） |
| `FC` | SM4-GCM 解密（`0x22`）的认证标签校验失败（-4） |
| `FB` | 保留（-5） |
| `FA` | OTP 损坏（-6） |
| `F9` | 槽位/密码已存在（-7） |
| `F8` | 槽位/密码未设置（-8） |
| `01` | 帧错误（协议保留，当前不主动返回） |
| `02` | 未知命令 |
| `03` | 数据/应答超长 |

STATUS 是 `int8_t` 补码：`-3` 发送为 `0xFD`，`-8` 发送为 `0xF8`。

---

## 3. 密钥槽

| ID | 名称 | 存储 | 使用方式 |
| --- | --- | --- | --- |
| 0 | OTP SM2 解密密钥 | OTP | `KEY_LOAD(0)` 只读加载 |
| 1 | OTP SM2 签名密钥 | OTP | `KEY_LOAD(1)` 只读加载 |
| 2 | OTP SM4 密钥 | OTP | `KEY_LOAD(2)` 只读加载 |
| 3 | 临时 SM2 解密密钥 | RAM | `GENKEY(3)` |
| 4 | 临时 SM2 签名密钥 | RAM | `GENKEY(4)` |
| 5 | 临时 SM4 密钥 | RAM | `GENKEY(5)` |

`KEY_STORE` 的固化对应关系：

```text
临时槽 3 -> OTP 槽 0
临时槽 4 -> OTP 槽 1
临时槽 5 -> OTP 槽 2
```

- 临时槽复位后丢失
- OTP 槽 0/1/2 不能用 `GENKEY` 直接生成；必须先 `GENKEY(3/4/5)`
  生成临时密钥，再 `KEY_STORE(3/4/5)` 写入
- `GETPUBKEY(0/1)` 读取已加载到 SRAM 的密钥对应公钥，可先用 `KEY_LOAD(0/1)` 加载。
- OTP 槽参与解密、签名、密钥导入拆包或 SM4 运算时，由 片内密码引擎 校验本次口令并只读加载相应密钥
- 空片没有口令时，`AUTH`/`CHECK_PASSWORD` 返回 `0xF8`

---

## 4. 建议测试顺序

```text
1. PING / GET_INFO / GET_UID
2. SELFTEST
3. AUTH / LOGOUT / CHECK_PASSWORD
4. SM2 临时密钥：GENKEY / GETPUBKEY / SM2_ENC / SM2_DEC / SM2_SIGN / SM2_VERIFY
5. SM4 0x40：GENKEY(5) / ECB / CBC；需要时验证 SM4-GCM 0x21 / 0x22
6. SM3 0x41
7. 临时槽密钥导入：使用已生成的临时槽 3 拆包
8. OTP 槽验证：已固化的槽直接加载验证。授权测试空片时，先设置口令，再生成临时密钥并固化所需槽
9. 速率/异常测试（可选）
10. OTP 销毁（仅产线授权时）：完成所有依赖该槽的验证后执行
```

- SELFTEST 的 SM2 分项会覆盖槽 4，应在生成后续签名测试密钥之前执行。
- 空片口令未设置时，AUTH 和 CHECK_PASSWORD 返回 `0xF8`。使用 OTP 槽的请求各自携带口令。
- 若要验证 OTP 槽 1 拆包，先固化槽 1 并完成该用例，再固化槽 0。槽 0 已固化时用槽 0 拆包。

### 4.1 命令覆盖表

| CMD | 命令 | 本文是否包含 |
|---|---|---|
| `0x01` | PING | 是 |
| `0x02` | AUTH | 是 |
| `0x03` | LOGOUT | 是 |
| `0x04` | GET_INFO | 是 |
| `0x05` | SET_PASSWORD | 是 ⚠ 写 OTP |
| `0x06` | CHECK_PASSWORD | 是 |
| `0x11` | GENKEY | 是 |
| `0x12` | GETPUBKEY | 是 |
| `0x13` | EXPORT_KEY | 是 |
| `0x14` | KEY_IMPORT | 是（只写临时槽） |
| `0x15` | LOAD_PUBKEY | 是 |
| `0x16` | KEY_STORE | 是 ⚠ 写 OTP |
| `0x17` | KEY_LOAD | 是（只读） |
| `0x18` | KEY_DESTROY | 是 ⚠ 销毁 OTP |
| `0x21` | SM4_GCM_ENC | 是 |
| `0x22` | SM4_GCM_DEC | 是 |
| `0x23` | SM2_ENC | 是 |
| `0x24` | SM2_DEC | 是 |
| `0x30` | SM2_SIGN | 是 |
| `0x31` | SM2_VERIFY | 是 |
| `0x40` | SM4_BULK | 是 |
| `0x41` | SM3_BULK | 是 |
| `0x50` | SELFTEST | 是 |
| `0x60` | GET_UID | 是 |
| `0x7E` | 密码引擎参数诊断 | 是，诊断用 |

说明：

- `0x1A/0x1B/0x1C` SM3 流式已从固件删除
- `0x40/0x41` 只对 NO3 固件有效，NO2 没有这两个命令

### 4.2 命令总表

| CMD | 名称 | 请求 DATA | 应答 DATA | 鉴权 / OTP |
| --- | --- | --- | --- | --- |
| `0x01` | PING | 无 | 无 | 无 |
| `0x02` | AUTH | 口令 12~32B | 无 | 无 |
| `0x03` | LOGOUT | 无 | 无 | 清除会话 |
| `0x04` | GET_INFO | 无 | 4B | 无 |
| `0x05` | SET_PASSWORD | 口令 12~32B | 无 | ⚠ 写 OTP |
| `0x06` | CHECK_PASSWORD | 口令 12~32B | 无 | 不建立会话 |
| `0x11` | GENKEY | id 1B（3/4/5） | 无 | 只写 RAM |
| `0x12` | GETPUBKEY | id 1B（0/1/3/4） | 公钥 64B | OTP 槽需先 KEY_LOAD |
| `0x13` | EXPORT_KEY | id 1B + std 1B [+ 口令] | 112B 或 128B | 需先 LOAD_PUBKEY，OTP 槽 2 需口令 |
| `0x14` | KEY_IMPORT | target + dec_id + std + 密文 [+ 口令] | 无 | 只写临时槽 3/4/5，OTP 拆包需口令 |
| `0x15` | LOAD_PUBKEY | 公钥 64B | 无 | 只写 SRAM |
| `0x16` | KEY_STORE | id 1B（3/4/5）+ 口令 | 无 | ⚠ 写 OTP，需口令 |
| `0x17` | KEY_LOAD | id 1B（0/1/2）+ 口令 | 无 | 只读 OTP，需口令 |
| `0x18` | KEY_DESTROY | id 1B（0..5）[+ 口令] | 无 | ⚠ 仅销毁 OTP 槽时需口令 |
| `0x21` | SM4_GCM_ENC | 固定头 + [口令] + IV + AAD + 明文 | 密文 + Tag | OTP 槽 2 需口令 |
| `0x22` | SM4_GCM_DEC | 固定头 + [口令] + IV + AAD + Tag + 密文 | 明文 | OTP 槽 2 需口令 |
| `0x23` | SM2_ENC | format + 公钥 64B + 明文 | 密文 96+pt_len | 无 |
| `0x24` | SM2_DEC | id + std + pt_len + 密文 [+ 口令] | 明文 | OTP id=0 需口令 |
| `0x30` | SM2_SIGN | id + digest 32B [+ 口令] | 签名 64B | OTP id=1 需口令 |
| `0x31` | SM2_VERIFY | 公钥 64B + digest 32B + sig 64B | 结果 1B | 无 |
| `0x40` | SM4_BULK | id + mode + op [+ 口令] [+ IV] + data | 与 data 等长 | OTP id=2 需口令 |
| `0x41` | SM3_BULK | data（0..131072B） | 摘要 32B | 无 |
| `0x50` | SELFTEST | mask 2B（可选） | result 4B | 无，只用 RAM |
| `0x60` | GET_UID | type 1B | UID 8B | 只读 OTP |
| `0x7E` | 密码引擎参数诊断 | 无，模拟版另支持 `01` | 各项诊断状态码 | 诊断用，只用 RAM |

---

## 5. 链路与信息命令

### 5.1 PING（0x01）

发送：

```text
5A 01 00 00
```

应答：

```text
5A 01 00 00 00
```

用途：确认串口链路和固件在线。

### 5.2 GET_INFO（0x04）

发送：

```text
5A 04 00 00
```

应答：

```text
5A 04 00 00 04 01 00 1A 00
```

DATA 4B：

```text
DATA[0] = 协议版本，当前 01
DATA[1] = 00，无鉴权会话
DATA[2] = 1A，bit 1 为 KEY_IMPORT 帧尾口令，bit 3 为 SM4-GCM，bit 4 为 SM2 内部生成 k
DATA[3] = 00，模拟 OTP 测试固件为 53
```

### 5.3 GET_UID（0x60）

type 0（OTP 0x170 起 8B UID）：

```text
发送：5A 60 00 01 00
应答：5A 60 00 00 08 + 8B UID
```

type 1（OTP 0x00 起 8B 生产信息）：

```text
发送：5A 60 00 01 01
应答：5A 60 00 00 08 + 8B
```

- type 0/1 都只读 OTP
- 其它 type 返回 `0xFE`
- 空片 type 0 返回 8 个 `FF` 是正常现象
- 对应 OTP 块受读保护或读取失败时，返回 `0xFF`，应答 DATA 为空

命令行：

```bash
python3 test_tools/读取id/get_uid.py COM24 --type all
python3 test_tools/读取id/get_uid.py COM24 --type 0
python3 test_tools/读取id/get_uid.py COM24 --type 1
```

报告：

```text
test_tools/读取id/get_uid_report.md
```

### 5.4 未知命令

发送未注册的 CMD（例如 `5A 7F 00 00`）返回：

```text
5A <CMD> 02 00 00
```

即 STATUS=`0x02`，无 DATA。

---

## 6. SELFTEST（0x50）

发送默认 mask：

```text
5A 50 00 00
```

或指定 mask：

```text
5A 50 00 02 00 0F
```

预期：

```text
5A 50 00 00 04 00 00 00 00
```

result=0x00000000 表示：

```text
bit0 TRNG OK
bit1 SM3 KAT OK
bit2 SM4 KAT OK
bit3 SM2 KAT OK
```

单项失败时 result：

```text
TRNG = 00 00 00 01
SM3  = 00 00 00 02
SM4  = 00 00 00 04
SM2  = 00 00 00 08
```

组合失败按 bit 或，例如 `00 00 00 05` = TRNG + SM4 失败。
result 是位图，不是错误码。

- 不传 DATA 时固件使用 mask=0xFFFF
- mask 中为 0 的位不执行，结果位也不置位
- DATA 长度只能是 0B 或 2B，否则返回 `0xFE`
- TRNG 分项只采样一次。失败时通过 bit0 返回当次结果，开机自检的两次复检适用于启动流程
- SELFTEST 只使用 RAM 临时槽，不写 OTP
- SM2 KAT 会重新生成临时槽 4 的密钥，再对固定摘要签名、验签。槽 4 的已有密钥会被覆盖，签名随机数由片内密码引擎的硬件 TRNG 生成

命令行：

```bash
python3 test_tools/指令自检/selftest.py COM24
python3 test_tools/指令自检/selftest.py COM24 --mask 0x0000 --timeout 5
python3 test_tools/指令自检/selftest.py COM24 --mask 0x0001
python3 test_tools/指令自检/selftest.py COM24 --mask 0x0002
python3 test_tools/指令自检/selftest.py COM24 --mask 0x0004
python3 test_tools/指令自检/selftest.py COM24 --mask 0x0008
python3 test_tools/指令自检/selftest.py COM24 --mask 0x000F
```

报告：

```text
test_tools/指令自检/selftest_report.md
```

无应答时先复位，再单项定位，不要连续重复发送。

---

## 7. 口令与鉴权命令

### 7.1 口令规则与鉴权方式

口令长度：

```text
12~32 字节，按字节计，不能包含 0x00
```

需要口令的命令在本次请求中携带口令，由 片内密码引擎 校验。`AUTH` 和 `CHECK_PASSWORD` 只核验本次口令。

规则：

- 缺少口令或口令错误 → `0xFD`
- 口令字段含 `0x00` → `0xFE`
- 口令长度应为 12~32B。`AUTH`、`CHECK_PASSWORD`、`SET_PASSWORD` 的长度非法时返回 `0xFE`。其他需鉴权的命令在 片内密码引擎 校验口令失败时返回 `0xFD`，NO3 拒绝无效帧格式时返回 `0xFE`

需要口令的命令：

| CMD | 命令 | 基本 DATA | 本次口令位置 |
| --- | --- | --- | --- |
| `0x13` | EXPORT_KEY | `id + std` | OTP 槽 2 在末尾追加 `pwd` |
| `0x14` | KEY_IMPORT | `target + dec_id + std + 密文` | OTP 槽 0/1 拆包时在末尾追加 `pwd` |
| `0x16` | KEY_STORE | `id` | `id + pwd` |
| `0x17` | KEY_LOAD | `id` | `id + pwd` |
| `0x18` | KEY_DESTROY | `id` | OTP 槽 0/1/2 带 `id + pwd` |
| `0x21/0x22` | SM4_GCM_ENC / SM4_GCM_DEC | `固定头 + IV + AAD + ...` | OTP 槽 2 在固定头之后、IV 之前带 `pwd` |
| `0x24` | SM2_DEC | `id + std + pt_len + 密文` | OTP 槽 0 在末尾追加 `pwd` |
| `0x30` | SM2_SIGN | `id + digest` | OTP 槽 1 在末尾追加 `pwd` |
| `0x20/0x40` | SM4_CRYPT / SM4_BULK | `id + mode + op + ...` | OTP 槽 2 设 `mode.bit7=1`，在 op 后带 `pwd_len + pwd` |

示例口令：

```text
Abcd1234Efghijkm
= 41 62 63 64 31 32 33 34 45 66 67 68 69 6A 6B 6D
```

### 7.2 AUTH（0x02）

```text
发送：5A 02 00 10 + 16B 口令
应答：5A 02 00 00 00
```

- 只校验本次口令。成功后，GET_INFO 的 DATA[1] 仍为 `00`
- 口令错误：`0xFD`
- OTP 未设置口令（空片）：`0xF8`
- 口令长度非法：`0xFE`
- AUTH 不写 OTP

### 7.3 LOGOUT（0x03）

```text
发送：5A 03 00 00
应答：5A 03 00 00 00
```

LOGOUT 保留用于兼容已有客户端，直接返回成功。LOGOUT 本身不要求先 AUTH。

### 7.4 CHECK_PASSWORD（0x06）

```text
发送：5A 06 00 10 + 16B 口令
应答：5A 06 00 00 00
```

- 只校验口令，不建立会话
- 口令错误：`0xFD`
- OTP 未设置口令（空片）：`0xF8`

### 7.5 SET_PASSWORD（0x05）⚠ 写 OTP

用途：给空片设置 OTP 口令，属于产线一次性操作。

```text
发送：5A 05 00 10 + 16B 口令
应答：5A 05 00 00 00
```

DATA：

```text
口令 12~32B
```

状态：

| STATUS | 含义 |
|---|---|
| `00` | 设置成功 |
| `F9` | 密码已经存在，不能重复设置 |
| `FE` | 口令长度非法 |
| `FA` | OTP 损坏 |
| `FF` | 其它错误 |

安全说明：

- `SET_PASSWORD` 会在 OTP 中写入口令，成功后不能通过复位清除
- 开启后，任何能访问串口的人都可以认领空片
- 当前测试固件 `CMD_ENABLE_SET_PASSWORD=1`；正式/产线版本建议关闭
- 常规测试不要发送此命令

---

## 8. SM2 测试

### 8.1 生成临时密钥（0x11 GENKEY）

```text
GENKEY(3)：5A 11 00 01 03
GENKEY(4)：5A 11 00 01 04
```

应答：

```text
5A 11 00 00 00
```

- id 只允许 `3/4/5`
- `3` = 临时 SM2 解密私钥
- `4` = 临时 SM2 签名私钥
- `5` = 临时 SM4 密钥
- OTP 槽 `0/1/2` 不能生成，返回 `0xFE`
- GENKEY 只写 RAM，不写 OTP

### 8.2 读公钥（0x12 GETPUBKEY）

```text
GETPUBKEY(3)：5A 12 00 01 03
GETPUBKEY(4)：5A 12 00 01 04
```

应答：

```text
5A 12 00 00 40 + 64B 公钥
```

- id 支持 `0/1/3/4`
- 公钥格式：`X(32B) || Y(32B)`，大端
- OTP 槽 0/1 可先用 `KEY_LOAD(0/1)` 加载到 SRAM。对应 SRAM 槽无有效密钥时返回 `0xF8`
- 临时槽 3/4 需先生成或导入密钥

### 8.3 加载包裹公钥（0x15 LOAD_PUBKEY）

```text
发送：5A 15 00 40 + 64B 公钥
应答：5A 15 00 00 00
```

- 只写 SRAM，不写 OTP
- DATA 必须正好 64B，且公钥必须是有效 SM2 曲线点，否则返回 `0xFE`
- `EXPORT_KEY` 前必须先执行此命令

### 8.4 导出密钥（0x13 EXPORT_KEY）

DATA：

```text
[id][std] + [口令 12~32B，仅 id=2 必须携带]
```

示例：

```text
EXPORT_KEY(3,1)：5A 13 00 02 03 01
EXPORT_KEY(4,1)：5A 13 00 02 04 01
EXPORT_KEY(5,1)：5A 13 00 02 05 01
```

应答长度：

```text
id=2/5（SM4 密钥 16B）：0x40 + 0x20 + 16 = 112B，LEN=0x70
id=3/4（SM2 私钥 32B）：0x40 + 0x20 + 32 = 128B，LEN=0x80
```

前置条件：

- 已通过 `LOAD_PUBKEY` 加载包裹公钥
- 密钥槽非空
- id=2（OTP SM4）每帧在 `[id][std]` 后追加 12~32B 口令，由 片内密码引擎 校验并加载
- id=3/4/5 使用临时槽，无需口令；id=0/1 禁止导出，返回 `0xFE`
- `std=1` 为 `C1 || C3 || C2`，`std=0` 为 `C1 || C2 || C3`；包裹随机数由片内密码引擎的硬件 TRNG 生成

说明：`EXPORT_KEY` 是 0x13，历史名字叫 `SM4_EXPORT`，实际是通用密钥导出，
不是 SM4 加密。

### 8.5 SM2_ENC（0x23）

DATA：

```text
[format 1B] + [public 64B] + [明文]
```

请求：

```text
5A 23 + LEN + format + pub64 + pt
```

应答：

```text
5A 23 00 + LEN + 密文
```

约束：

```text
明文长度 1..255B
应答密文长度 = 96 + pt_len
```

- `format=0x81` 输出 `C1(64B) || C3(32B) || C2(pt_len)`；`format=0x80` 输出 `C1(64B) || C2(pt_len) || C3(32B)`
- 片内密码引擎 从硬件 TRNG 生成加密随机数。DATA 不含 `k`。旧请求首字节 `00/01` 或明文长度不合法时返回 `0xFE`
- 使用 GET_INFO 的 DATA[2] bit 4 识别该格式

### 8.6 SM2_DEC（0x24）

DATA：

```text
[id] + [std] + [pt_len_H] + [pt_len_L] + [密文] + [口令，仅 id=0]
```

请求：

```text
5A 24 + LEN + id + std + pt_len + 密文 [+ pwd]
```

应答：

```text
5A 24 00 + LEN + 明文
```

约束：

```text
id 只能是 0（OTP）或 3（临时）
pt_len 必须是 1..64
密文长度 = 96 + pt_len
id=0 必须在末尾追加 12~32B 口令
id=3 不允许追加口令
```

- 明文最大 64B，这是 ROM `boot_sm2_decrypt` 固定栈帧的限制
- `pt_len > 64` 返回 `0xFE`
- `std=1` 解析 `C1 || C3 || C2`，`std=0` 解析 `C1 || C2 || C3`。密文校验失败返回 `0xFF`
- id=0 且本帧没带口令 → `0xFD`

### 8.7 SM2_SIGN（0x30）

DATA：

```text
[id] + [digest 32B] + [口令，仅 id=1]
```

请求：

```text
5A 30 00 21 04 + 32B digest
5A 30 00 31 01 + 32B digest + 16B 口令
```

应答：

```text
5A 30 00 00 40 + 64B 签名
```

约束：

```text
id 只能是 1（OTP）或 4（临时）
digest 是 32B 摘要，不是原文
id=1 必须在摘要后追加 12~32B 口令
id=4 不允许追加口令
```

- 片内密码引擎 从硬件 TRNG 生成签名随机数。DATA 只带摘要和所需口令
- id=1 且本帧没带口令 → `0xFD`；id=4 请求长度必须为 33B，追加旧 `k` 字段返回 `0xFE`
- 签名格式：`r(32B) || s(32B)`

### 8.8 SM2_VERIFY（0x31）

DATA：

```text
[pub 64B] + [digest 32B] + [sig 64B]
```

请求：

```text
5A 31 00 A0 + pub + digest + sig
```

应答：

```text
5A 31 00 00 01 + 结果
```

结果：

```text
01 = 验签通过
00 = 验签失败
```

- DATA 必须正好 160B（LEN=0x00A0）
- 公钥与长度有效时，验签失败的 STATUS 仍为 `0x00`，由结果字节区分
- 公钥无效或 DATA 长度不是 160B 时，返回 `0xFE`，DATA 为空

### 8.9 SM2 命令行与报告

```bash
python3 test_tools/sm2/sm2密钥对生成/sm2_keypair.py COM24
python3 test_tools/sm2/sm2加解密/sm2_crypt.py COM24
python3 test_tools/sm2/sm2签名验签/sm2_sign_verify.py COM24
python3 "test_tools/sm2/sm2加解密密钥导入/sm2_key_import.py" COM24 --password "<OTP 口令>"
```

报告：

```text
test_tools/sm2/sm2_report/sm2_keypair_report.md
test_tools/sm2/sm2_report/sm2_crypt_report.md
test_tools/sm2/sm2_report/sm2_sign_verify_report.md
test_tools/sm2/sm2_report/sm2_key_import_report.md
```

---

## 9. SM4 大数据 0x40

前置：生成临时槽 5 密钥：

```text
发送：5A 11 00 01 05
应答：5A 11 00 00 00
```

临时槽复位后丢失，重新跑前再发一次 GENKEY(5)。

### 9.1 帧格式

```text
请求：5A 40 LEN0 LEN1 LEN2 LEN3
      [id] [mode] [op]
      [可选 pwd_len + 临时口令]
      [CBC 时 16B IV]
      data

应答：5A 40 STATUS LEN0 LEN1 LEN2 LEN3
      DATA
```

### 9.2 PAYLOAD 细节

```text
[id]     1B：2=OTP 槽（需口令），5=临时槽
[mode]   1B：低 7 位 0=ECB，1=CBC；bit7=1 表示后面带临时口令
[op]     1B：0=加密，1=解密
```

`mode.bit7=1` 时紧跟：

```text
[pwd_len 1B] + [口令 12~32B]
```

CBC 时再跟：

```text
[IV 16B]
```

最后是数据：

```text
data：16 的正整数倍，最大 131072B
```

应答 DATA 与输入 data 等长。

鉴权：

- id=5：不需要口令
- id=2：每帧设 `mode.bit7=1`，紧跟 op 的字段为 `pwd_len + pwd`
- id=2 且本帧没带口令 → `0xFD`
- id=2 会先执行 `KEY_LOAD(2)` 只读加载，不写 OTP

### 9.3 ECB 16B 示例

```text
发送：
5A 40 00 00 00 13
05 00 00
<16B 明文>

应答：
5A 40 00 00 00 00 10
<16B 密文>
```

### 9.4 CBC 16B 示例

IV 默认：

```text
00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F
```

```text
发送：
5A 40 00 00 00 23
05 01 00
<16B IV>
<16B 明文>

应答：
5A 40 00 00 00 00 10
<16B 密文>
```

解密时把 op 改成 01，data 换成密文，IV 保持不变。

### 9.5 128KB ECB 示例

```text
PAYLOAD = 3B 参数 + 131072B 数据
LEN = 0x00020003 = 131075

发送：
5A 40 00 02 00 03
05 00 00
<131072B 数据>

应答：
5A 40 00 00 02 00 00
<131072B 结果>
```

### 9.6 128KB CBC 示例

```text
PAYLOAD = 3B 参数 + 16B IV + 131072B 数据
LEN = 0x00020013 = 131091

发送：
5A 40 00 02 00 13
05 01 00
<16B IV>
<131072B 数据>

应答：
5A 40 00 00 02 00 00
<131072B 结果>
```

128KB 用脚本发送，不要手工粘贴。

### 9.7 OTP 槽 2 示例

在 mode 中设置口令标志，并携带本次口令：

```text
发送：
5A 40 00 00 00 24
02 80 00
10
<16B 口令>
<16B 明文>
```

`LEN=0x0024 = 36 = 3B 参数 + 1B pwd_len + 16B 口令 + 16B 数据`。

- `mode=0x80` 表示 ECB + 临时口令
- `mode=0x81` 表示 CBC + 临时口令
- 临时口令长度必须为 12~32B，且 `pwd_len` 与实际一致

### 9.8 命令行与报告

```bash
# 密钥生成（0x40）
python3 test_tools/sm4/sm4密钥生成/sm4_key_40.py COM24

# ECB / CBC 正确性
python3 test_tools/sm4/sm4ecb加解密/sm4_ecb_40.py COM24
python3 test_tools/sm4/sm4cbc加解密/sm4_cbc_40.py COM24

# 异常输入
python3 test_tools/sm4/sm4异常输入/sm4_abnormal_40.py COM24

# 128KB 大帧
python3 test_tools/sm4/sm4ecb加解密/sm4_ecb_40.py COM24 --lengths 131072
python3 test_tools/sm4/sm4cbc加解密/sm4_cbc_40.py COM24 --lengths 131072

# 速率
python3 test_tools/sm4/sm4ecb_speed/sm4_ecb_speed.py COM24
python3 test_tools/sm4/sm4cbc_speed/sm4_cbc_speed.py COM24
```

报告：

```text
test_tools/sm4/sm4_report/sm4_key_40_report.md
test_tools/sm4/sm4_report/sm4_ecb_40_report.md
test_tools/sm4/sm4_report/sm4_cbc_40_report.md
test_tools/sm4/sm4_report/sm4_abnormal_40_report.md
test_tools/sm4/sm4_report/sm4_bulk_report.md
test_tools/sm4/sm4_report/sm4_ecb_speed_report.md
test_tools/sm4/sm4_report/sm4_cbc_speed_report.md
test_tools/sm4/sm4_report/sm4_key_import_40_report.md
```

---

## 10. SM3 大数据 0x41

### 10.1 帧格式

```text
请求：5A 41 LEN0 LEN1 LEN2 LEN3 data
应答：5A 41 STATUS LEN0 LEN1 LEN2 LEN3 32B 摘要
```

- LEN 是 data 字节数，0..131072
- 没有 key/mode/op/IV
- 0x41 是 NO3 的逻辑大帧

### 10.2 小数据示例

SM3("abc")：

```text
发送：
5A 41 00 00 00 03 61 62 63

应答：
5A 41 00 00 00 00 20
66 C7 F0 F4 62 EE ED D9 D1 F2 D4 6B DC 10 E4 E2
41 67 C4 87 5C F2 F7 A2 29 7D A0 2B 8F 4B A8 E0
```

### 10.3 空消息示例

```text
发送：
5A 41 00 00 00 00

应答：
5A 41 00 00 00 00 20
1A B2 1D 83 55 CF A1 7F 8E 61 19 48 31 E8 1A 8F
22 BE C8 C7 28 FE FB 74 7E D0 35 EB 50 82 AA 2B
```

空消息是合法输入，LEN=0 时固件立即处理，不需要额外数据。

### 10.4 128KB 示例

```text
LEN = 0x00020000 = 131072

发送：
5A 41 00 02 00 00
<131072B 数据>

应答：
5A 41 00 00 00 00 20
<32B 摘要>
```

### 10.5 命令行与报告

```bash
python3 test_tools/sm3/sm3单帧/sm3_oneshot_41.py COM24
python3 test_tools/sm3/sm3异常输入/sm3_abnormal_41.py COM24
python3 test_tools/sm3/sm3_speed/sm3_speed.py COM24
```

报告：

```text
test_tools/sm3/sm3_report/sm3_oneshot_41_report.md
test_tools/sm3/sm3_report/sm3_abnormal_41_report.md
test_tools/sm3/sm3_report/sm3_speed_report.md
```

---

## 11. OTP 与密钥管理命令

本节命令涉及 OTP 密钥的固化、加载和销毁。`KEY_LOAD` 只读；
`KEY_STORE` 写 OTP；`KEY_DESTROY` 销毁 OTP；`KEY_IMPORT` 只写临时槽。

### 11.1 KEY_STORE（0x16）⚠ 写 OTP

用途：把临时槽 3/4/5 的密钥固化到 OTP 槽 0/1/2。

DATA：

```text
[id] + [口令 12~32B]
```

- id 只允许 `3/4/5`
- 对应关系：`3 -> 0`，`4 -> 1`，`5 -> 2`
- 口令只对本次命令有效
- 没带口令 → `0xFD`
- 口令错误 → `0xFD`
- OTP 槽已经有密钥 → `0xF9`
- 口令正确且目标 OTP 槽尚未固化时，临时槽为空 → `0xF8`

示例（固化临时槽 5 到 OTP 槽 2，带 16B 口令）：

```text
发送：
5A 16 00 11
05
41 62 63 64 31 32 33 34 45 66 67 68 69 6A 6B 6D

应答：5A 16 00 00 00
```

`LEN=0x0011 = 17 = 1B id + 16B 口令`。

⚠ KEY_STORE 是一次性 OTP 写入；重复固化同一槽返回 `0xF9`，不能用它覆盖。

### 11.2 KEY_LOAD（0x17）只读

用途：把 OTP 槽 0/1/2 的密钥加载到 SRAM，供 SM2/SM4 使用。

DATA：

```text
[id] + [口令 12~32B]
```

- id 只允许 `0/1/2`
- 没带口令 → `0xFD`
- 口令错误 → `0xFD`
- OTP 槽为空 → `0xF8`
- 槽已销毁或记录校验不通过 → `0xFA`
- 重复加载返回 `0x00`
- 只读 OTP，不修改 OTP

示例（加载 OTP 槽 0，带 16B 口令）：

```text
发送：
5A 17 00 11
00
41 62 63 64 31 32 33 34 45 66 67 68 69 6A 6B 6D

应答：5A 17 00 00 00
```

### 11.3 KEY_DESTROY（0x18）⚠ 销毁 OTP

用途：销毁 OTP 槽 0/1/2 的密钥，或清除临时槽 3/4/5。

DATA：

```text
OTP 槽：[id] + [口令 12~32B]
临时槽：[id]
```

- id 允许 `0..5`
- OTP 槽 0/1/2 销毁后不可恢复
- 临时槽 3/4/5 只清除 RAM，复位后本来也会丢失
- OTP 槽 0/1/2 缺少口令或口令错误 → `0xFD`
- OTP 槽为空 → `0xF8`。销毁后再加载返回 `0xFA`，重新固化返回 `0xF9`
- 临时槽 3/4/5 无需口令。空临时槽及重复清除均返回 `0x00`

示例（销毁 OTP 槽 2，带 16B 口令）：

```text
发送：
5A 18 00 11
02
41 62 63 64 31 32 33 34 45 66 67 68 69 6A 6B 6D

应答：5A 18 00 00 00
```

示例（清除临时槽 5）：

```text
发送：5A 18 00 01 05
应答：5A 18 00 00 00
```

⚠ OTP 槽销毁不可恢复；执行前必须确认槽号和授权。

### 11.4 KEY_IMPORT（0x14）

用途：用 OTP 或临时槽的 SM2 私钥解开包裹密钥，导入到临时槽 3/4/5。

DATA：

```text
[target] + [dec_id] + [std] + [包裹密文] + [口令，仅 OTP 拆包]
```

- target：`3/4/5`
- dec_id：`0/1` 使用对应 OTP SM2 私钥解密，在密文后追加 12~32B 口令。
  `3` 使用有效的临时槽 3 私钥解密，帧尾不带口令
- std：1=标准模式，0=非标准模式
- 包裹密文长度：
  - target=5：112B（SM4 密钥 16B）
  - target=3/4：128B（SM2 私钥 32B）

示例（OTP 槽 0 拆包，导入 SM4 到临时槽 5，带 16B 口令）：

```text
LEN = 3 + 112 + 16 = 131 = 0x0083

发送：
5A 14 00 83
05 00 01
<112B 包裹密文>
<16B 口令>

应答：5A 14 00 00 00
```

示例（OTP 槽 0 拆包，导入 SM2 到临时槽 3，带 16B 口令）：

```text
LEN = 3 + 128 + 16 = 147 = 0x0093

发送：
5A 14 00 93
03 00 01
<128B 包裹密文>
<16B 口令>

应答：5A 14 00 00 00
```

示例（临时槽 3 拆包）：

```text
5A 14 00 73 05 03 01 <112B 包裹密文>
5A 14 00 83 04 03 01 <128B 包裹密文>
```

前置条件：

- OTP 拆包时，片内密码引擎 校验本次口令并加载密钥。若需要先读取 OTP 公钥生成密钥包，上位机先执行 `KEY_LOAD` 和 `GETPUBKEY`
- OTP 槽 1 仅在槽 0 尚未固化时可用于拆包。槽 0 已固化或已销毁时，用槽 1 拆包返回 `0xFD`
- target 只能是临时槽 3/4/5，不能写入 OTP
- 使用 OTP 拆包时，缺少口令或口令错误返回 `0xFD`，已通过鉴权但密钥未配置返回 `0xF8`
- 包裹密文、长度或解出的 SM2 私钥无效时返回 `0xFE`，目标临时槽原有密钥保留

### 11.5 OTP 命令执行前提

发送 `0x05`、`0x16`、`0x18` 前必须确认：

```text
1. 已获得产线/客户明确授权
2. 确认芯片处于空片或允许操作的状态
3. 确认槽号正确：KEY_STORE 只允许 3/4/5；KEY_DESTROY 允许 0..5
4. 确认口令为 12~32B
5. 确认操作不可撤销（SET_PASSWORD / KEY_STORE / KEY_DESTROY）
```

常规功能测试不发送这三条命令，只用临时槽 3/4/5。

### 11.6 命令行与报告

SM2 导入临时槽 3：

```bash
python3 "test_tools/sm2/sm2加解密密钥导入/sm2_key_import.py" COM24 --password "<OTP 口令>"
```

SM4 导入临时槽 5：

```bash
python3 test_tools/sm4/sm4密钥导入导出/sm4_key_import_40.py COM24 --password "<OTP 口令>"
```

报告：

```text
test_tools/sm2/sm2_report/sm2_key_import_report.md
test_tools/sm4/sm4_report/sm4_key_import_40_report.md
```

---

## 12. 安全红线

- `0x05 SET_PASSWORD`：写 OTP 口令，一次性，常规测试不发送
- `0x16 KEY_STORE`：把临时密钥固化到 OTP，一次性，常规测试不发送
- `0x18 KEY_DESTROY`：销毁 OTP 密钥，不可恢复，常规测试不发送
- `0x17 KEY_LOAD`：只读 OTP，不修改 OTP
- `0x14 KEY_IMPORT`：只写临时槽 3/4/5，不写 OTP
- 本文所有常规测试只使用临时槽 3/4/5
- 测试脚本禁止发送 `SET_PASSWORD`、`KEY_STORE`、`KEY_DESTROY`
- 失败时不要用写 OTP 的方式“修复”

---

## 13. 其他说明

- SM3 统一用 `0x41`，SM4 统一用 `0x40`
- SM3 流式 `0x1A/0x1B/0x1C` 已从固件删除
- `0x40/0x41` 只对 NO3 固件有效；NO2 没有这两个命令
- 128KB 测试建议直接用 Python 脚本，不建议手工发送

## 14. SM4-GCM（0x21 / 0x22）

两个命令使用小命令帧。DATA 起始的六个字节：

| 偏移 | 字段 | 取值 |
| --- | --- | --- |
| 0 | 密钥槽 | 2 为 OTP SM4 槽，5 为临时 SM4 槽 |
| 1 | IV 长度 | 12B（`0C`） |
| 2 | Tag 长度 | 16B（`10`） |
| 3–4 | AAD 长度 | 16 位小端 |
| 5 | 口令长度 | OTP 槽 2 携带 12~32B 口令，临时槽 5 用 0 |

```text
0x21 请求 DATA：固定头 + [口令] + IV + AAD + 明文
0x21 应答 DATA：密文 + Tag
0x22 请求 DATA：固定头 + [口令] + IV + AAD + Tag + 密文
0x22 应答 DATA：明文
```

- AAD 和明文或密文可以为空。请求 DATA 最大 512B；不带口令且 AAD 为空时，明文最多 494B，解密请求的密文最多 478B。
- OTP 槽口令缺失或错误返回 `0xFD`。认证标签校验失败返回 `0xFC`，DATA 为空。
- 同一密钥的每次加密须使用不同的 IV。GET_INFO 的 DATA[2] bit 3 表示支持此命令。

## 15. 密码引擎参数诊断（0x7E）

诊断用命令。空请求 `5A 7E 00 00` 会使用临时 SM4 槽 5，覆盖原密钥。应答 DATA 按顺序给出各项参数诊断的返回值。

- 正式 NO3：`00 00 FE FE FE FE`，依次对应生成槽 5 密钥、SM4-CBC 正常加密、非整块长度、缺少 IV、零长度、非法密钥槽。
- 模拟 OTP NO3：空请求多返回一个 `FE`，对应 SM2 签名空摘要指针。另可发 `5A 7E 00 01 01`，应答 DATA 为 `FE FE`，对应 SM4-CBC 的短 IV 和 SM3 非零长度空输入。
- 正式 NO3 的 `0x7E` 仅接受空请求，其他请求返回 `0xFE`。
