# 串口控制台

用 USB 连接热点，以 **115200 波特**打开任意串口终端。输入 `help`。控制台不需要密码：能够物理接触 USB 端口就是授权。机密信息永远不会显示出来。

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## 命令

| 命令 | 作用 |
|---|---|
| `help` | 命令列表 |
| `version` | 本固件的社区版版本号（报告问题时请注明） |
| `status` | 一行 JSON：固件、内存、Wi-Fi、网络、频率、电池 |
| `stats` | 以 JSON 显示网络和音频计数器（见[诊断](diagnostics.md)） |
| `telemetry` · `telemetry send` | 匿名 ping 究竟发送了什么，以及上次的结果；`send` 立即发送一次。`set telemetry 0` 将其关闭，`set map 1` 在地图上显示你的呼号（[遥测与隐私](privacy.md)） |
| `diag` | 易读的检查结果：Wi-Fi、DNS、主站、延迟、音频、调制解调器、内存 |
| `jitter` · `jitter result` | 对 DMR 主站进行 30 秒 ping 测试：延迟、抖动、丢失的 ping 和结论（[诊断](diagnostics.md)） |
| `support` | 用于报告问题的支持文件，已移除所有机密信息（[诊断](diagnostics.md)） |
| `aprs` · `aprs now` | APRS-IS 位置报告：状态和上次结果，或立即发送一次（[网络](networks.md)） |
| `log on` / `log off` | 在此端口显示或隐藏实时日志 |
| `logs [n]` | 最近 *n* 行日志（默认 40） |
| `wifi list` | 已保存的网络（不含密码）；`*` 标记正在使用的网络 |
| `wifi use <slot>` | 立即连接到该槽位中保存的网络 |
| `wifi scan` | 覆盖范围内的网络，附信号强度和信道 |
| `wifi add <ssid> [password]` | 将网络保存到第一个空闲槽位。名称含空格时请加引号 |
| `wifi del <slot>` | 清除槽位 0–5 |
| `get <key>` / `set <key> <value>` | 读取或更改设置（立即保存） |
| `reconnect` | 重新登录 DMR 网络 |
| `tg <number>` | 连接一个通话组 |
| `xlx` | 以 XLX 反射器作为 DMR 网络：反射器、模块和连接状态（[网络](networks.md#xlx)） |
| `xlx list [text]` | XLX 反射器（编号、地址、启动模块、国家），按 `text` 搜索 |
| `xlx link <nnn> [module]` | 使用 XLX 反射器 `nnn` 作为 DMR 网络，模块 A-Z (`xlx link 950 D`)；无需重启 |
| `xlx module <A-Z>` | 切换到同一反射器的另一个模块 |
| `xlx off` | 回到 DMR 主站（BrandMeister、TGIF 等） |
| `private <call>` · `private <id>` · `private off` | 私人呼叫模式：你电台的呼叫发往该台（[通话组](talkgroups.md)） |
| `bm static` | 热点在 BrandMeister 或 TGIF 上的静态（和动态）通话组（[BrandMeister 管理器](talkgroups.md#bm-manager)） |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | 添加或移除静态通话组（未指定时为时隙 2） |
| `bm drop` | 通过 BrandMeister API 断开动态通话组 |
| `unlink` | 断开动态通话组 (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | 常用通话组 |
| `profile [list]` | 已保存的配置档案（网络、服务器、频率、通话组）；`*` 标记当前使用的档案。密码只显示为 *set*（已设置）/ *not set*（未设置）（[网络](networks.md#profiles)） |
| `profile save <n> [name]` | 将当前网络/无线电设置保存为配置档案 1–5 |
| `profile load <n>` | 应用配置档案 *n*，将其保存为当前设置并重新连接（无需重启） |
| `profile rename <n> <name>` · `profile del <n>` | 重命名或删除配置档案 |
| `hose [all\|country]` | 此刻活跃的 BrandMeister 通话组（即 BM LIVE 页面），正在进行的通话排在前面；`all` / `country` 更改筛选。会连接数据源约 15 秒（[屏幕](screens.md#bm-live)） |
| `power [performance\|balanced\|saver]` | 电源配置 |
| `today` | 以 JSON 显示今天的呼叫数、通话时长和最繁忙的通话组 |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|ysf2dmr\|off]` | 显示或切换当前语音模式（无需重启），附调制解调器计数器。`ysf2dmr` 是 C4FM > DMR 跨模式 |
| `xmode [tg <n>\|on]` | C4FM > DMR 跨模式：通话组、DMR 网络状态和计数器；`xmode tg 91` 选择通话组（会保存，模式处于活动状态时立即连接）；`xmode on` 切换到该模式（[C4FM 电台上 DMR 通话组](crossmode.md)） |
| `ysf [link <n\|name\|host:port>\|unlink\|find <text>\|fav [<n>]]` | YSF：反射器、连接状态、最近的呼叫者和收发数据包；连接、断开、搜索反射器列表、收藏（[网络](networks.md#ysf-system-fusion)） |
| `ysf fcs <room>\|list [server]\|find <text>\|fav [<room>]` | FCS 房间：连接房间（`00450`、`FCS00450` 或 `FCS004-50`）、列出服务器或某个服务器的已命名房间、搜索、收藏的房间。`ysf status` 显示已连接的房间（[网络](networks.md#fcs-rooms)） |
| `dstar [link <refl> <module>\|unlink\|find <text>\|fav [<refl> <module>]\|module <A-Z>]` | D-Star：反射器、连接状态、计数器和最近的呼叫者；连接 (`dstar link XLX123 B`)、断开、搜索反射器列表、收藏、本热点的模块（[网络](networks.md#d-star)） |
| `m17 [link <refl> <module>\|host <refl> <host> [port] <module>\|unlink\|parrot\|find <text>\|suffix <letter>\|txl <n>]` | M17：反射器、连接状态、计数器和最近的呼叫者；连接 (`m17 link M17-XOR C`)、连接列表中没有的反射器、断开、回声测试、搜索反射器列表、热点后缀、TX 电平（[M17](m17.md)） |
| `p25` / `nxdn [link <tg> [host:port]\|unlink\|find <text>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN：通话组、连接状态、最近的呼叫者和收发数据包；连接、断开、搜索反射器列表、收藏、跟随电台。`p25 nac <hex>` 和 `nxdn ran <n>` 设置你电台的接入码（[网络](networks.md#p25)） |
| `update [check\|install]` | 在线更新：状态、向 GitHub 查询、安装最新版本（[更新](update.md)） |
| `txtest` | 2 秒测试发射（你的 ID 到 TG 9，TS2） |
| `screen next\|prev\|push\|hold` | 与旋钮相同：右转、左转、按下、长按 |
| `screenshot` | 以 base64 RGB565 输出屏幕内容（`tools/screenshot.py` 可生成 PNG） |
| `demo [0-3]` | 在屏幕上显示示例通话（虚构的电台），用于拍照 |
| `bootlogo reset` | 移除你自己的启动画面并恢复默认（[屏幕](screens.md#custom-boot-screen)） |
| `calib` | RX 和 TX 频偏，以及你电台上次通话的 BER（[校准](screens.md#calibrate)） |
| `reboot` | 重启 |
| `about` | 项目、作者和许可证 |

### `get` 和 `set` 的键

`callsign`、`id`、`essid`、`rx`、`tx`、`cc`、`power`（RF 功率 0–255）、`server`、`server2`、`port`、`password`（只写）、`options`、`single` (0/1)、`flip` (0/1)、`batcal`（[电池校准](power.md)）、`lang`（en、es、pt、it、fr、ja、nl、zh）、`lat`、`lon`、`location`、`description`、`url` 和 `privacy`（0/1：屏幕显示示例呼号、Wi-Fi 名称和地址，并且只显示 `demo` 通话，直到下次重启）。值中含有空格时请加引号：`set location "My Town"`。

`bmkey` 和 `tgifkey` 是 [BrandMeister 和 TGIF 管理器](talkgroups.md#bm-manager)的 API 密钥：`set bmkey <key>` 只回答 *saved*（已保存），`get bmkey` 显示 *set*（已设置）或 *not set*（未设置），`set bmkey -` 将其移除。

无线电设置（`rx`、`tx`、`cc`、`power`）在 `reboot` 后生效；网络设置在 `reconnect` 后生效。

`rxoffset` 和 `txoffset`（频率校正，单位 Hz，-100000 到 100000）会在两次发射之间立即发送给调制解调器，无需重启。`caltx`（0/1，默认 1）：在*校准 (Calibrate)* 屏幕上，TX 频偏跟随 RX 频偏。`rfcmd`（0/1，默认 0）：[从你的电台发送远程命令](talkgroups.md#remote-commands)。`tot`（秒，0 到 3600，默认 180，0 = 关闭）：对你电台呼叫的[发射时间限制](talkgroups.md#tot)，适用于所有模式，立即生效。

## 机器可读的行

以 `@` 开头的行是 JSON（`@status {...}`、`@stats {...}`），便于脚本解析。`tools/console.py --json stats` 只输出这些行。

## 屏幕截图

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
