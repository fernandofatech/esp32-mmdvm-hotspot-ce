# 诊断

## `diag`：快速检查

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` 标记值得查看的项目。各行含义：

| 行 | 查看要点 |
|---|---|
| Wi-Fi | 信号：优于 −60 dBm 为良好，低于 −72 dBm 可能出现音频断续 |
| DNS | 主站名称能否解析。此处失败说明问题在你的互联网或 DNS，而不在 DMR 网络 |
| Network | 登录状态，以及上次被拒绝的步骤和距今时间（见[网络](networks.md#login-problems)） |
| Latency | 到主站的 ping 时间。超过 250 ms 说明网络较远或互联网繁忙 |
| Audio | *Underruns*（欠载）：通话中途调制解调器的语音帧用完了（音频断续）。*Dropped*（丢弃）：我们的队列溢出。*Overlapping*（重叠）：播放一个流时又来了第二个流，已被忽略 |
| Modem | MMDVM_HS 固件版本。“no answer” 表示扩展板没有与 ESP32 通信 |
| Memory | 自启动以来内部 RAM 的最低剩余量。低于 20 KB 时会开始出现故障 |
| Security | 来自主站以外地址的数据包已被忽略 |

## `stats`：计数器

`stats` 以 JSON 输出自启动以来的所有数据：

| 字段 | 含义 |
|---|---|
| `server`, `master_ip`, `connected_s` | 连接到哪里、哪个地址、已连接多久 |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | 登录历史 |
| `dns_failures` | 主站名称查询失败次数 |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | 保活和往返时间 |
| `rx_packets`, `tx_packets`, `tx_errors` | 与主站之间收发的数据包 |
| `foreign_packets` | 来自其他地址的数据包（已忽略） |
| `net_calls`, `net_frames` | 从网络收到的呼叫和语音帧 |
| `net_queue_drops`, `net_contention` | 因队列已满而丢失的帧、被忽略的重叠流 |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | 无线电侧的音频断续、始终未到的调制解调器状态回复、调制解调器队列大小 |

## 日志

- 控制台：`log on` 查看实时日志，`logs 100` 查看最近的行。
- 网页：*串口监视器*。
- MQTT：配置 MQTT 后，每次呼叫和每个事件都会发布。

## 网络抖动测试

!!! tip "应用户要求"
    你的互联网足以支持 DMR 吗？热点每秒 ping 一次 DMR 主站，持续 30 秒，然后用通俗的话给出结论。

在网页上启动（**信息 → 系统状态**，**诊断**卡片，*运行抖动测试*），或在串口控制台输入 `jitter`：约 30 秒后显示结果，之后可用 `jitter result` 再次查看。

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| 结论 | 条件 |
|---|---|
| 语音良好 | 丢失低于 2 %，平均低于 200 ms，且抖动低于 40 ms |
| 可能有机器人声 | 丢失最多 10 %，平均最多 400 ms，或抖动最多 100 ms |
| 差 | 比以上更差，或完全没有应答 |

*抖动*是指相邻两次 ping 的往返时间变化有多大。热点会缓冲少量音频，所以稳定的线路比快速的线路更重要。请在没有人通话时运行测试。它需要连接到 Homebrew 主站（在 ESP-NOW 中继上不可用）。

## 支持文件

!!! tip "应用户要求"
    一个文件包含帮助你所需的全部信息，可以放心分享。

**信息 → 系统状态 → 诊断 → 下载支持文件**会下载 `support-<callsign>-<version>-<date>.txt`，其中包含版本、开发板、运行时间和复位原因、`status`、`diag` 和 `stats` 的输出、上次抖动测试、APRS 状态、所有设置以及最近的日志。所有密码、密钥和令牌（Wi-Fi、网页、DMR、MQTT、Telegram、DAPNET、WireGuard、OTA）都会替换为 *(set, redacted)*（已设置，已隐去）：既按名称模式匹配，也按固定列表处理，因此以后新增的设置也会被覆盖。文件中仍包含你的呼号、DMR ID、Wi-Fi 网络名称、位置和 IP 地址：公开发布前请先阅读，并删除你不想公开的内容。控制台的 `support` 会输出相同的文本。

## 报告问题

请把 `status`、`diag` 和 `stats` 的输出，以及问题发生前后的 `logs 100`，附到 [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) 中。它们不含密码。如果愿意，可以删去你的 IP 地址。
最简单的方法：附上前面介绍的[支持文件](diagnostics.md)，它包含以上全部内容。
