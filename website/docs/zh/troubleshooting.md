# 故障排除

??? question "电台听不到网络的声音"
    - `diag`：*Network* 是否为 OK？如果不是，请查看登录那一行和[登录问题](networks.md#login-problems)。
    - 电台上的频率和色码必须与热点完全一致，使用**时隙 2**。
    - 是否连接了通话组？BrandMeister 只发送你订阅的内容：可用 `tg 91` 测试。
    - `txtest`：电台应显示你的呼号和 TG 9。如果没有，问题出在射频侧（频率、色码或电台的接收组列表）。

??? question "网络听不到我"
    - 按下 PTT 时，日志应显示 `RF→Net`。什么都没有：说明热点没有解码出你的电台。检查频率、色码和时隙 2，并换一个频率试试。
    - 日志中出现 `RS FAILED`：信号太弱或频率有偏差。靠近一些，或调整调制解调器的接收频偏（*Modem 设置*）。

??? question "声音断断续续或像机器人"
    - `diag` → *Audio underruns*（音频欠载）和 *Latency*（延迟）。有欠载，同时延迟高或 Wi-Fi
      信号弱：靠近接入点，或使用 `performance` 电源配置。
    - 连接良好却仍有欠载：请提交 issue 并附上 `stats`。

??? question "我的电台声音断续，或 BER 很高"
    调制解调器的频率可能有一点偏差。请进行校准：旋钮菜单，*校准*（Calibrate）（[方法](screens.md#calibrate)）。按住 PTT，转动旋钮直到 BER 最低，按下保存。没有屏幕时：`calib` 显示上一次通话的 BER，`set rxoffset <Hz>` /
    `set txoffset <Hz>` 可立即更改频偏；再次按下 PTT 并比较。

??? question "登录被拒绝"
    参见[登录问题](networks.md#login-problems)。最常见的原因：在 BrandMeister 或 TGIF 上使用了账户密码，而不是**热点**密码；或者两台热点使用同一个 ID
    却没有设置不同的 ESSID。

??? question "它总是打开 MMDVM-Setup"
    已保存的 Wi-Fi 网络都没有响应。`wifi scan` 显示附近有哪些网络，`wifi list`
    显示已保存的网络。使用手机个人热点时：打开*最大兼容性*（iPhone），仅支持 2.4 GHz。

??? question "更新后屏幕是黑的"
    TFT 开发板上装了用于 OLED 开发板的固件。请从[安装页面](install.md)安装
    `tdisplay-s3` 版本。

??? question "屏幕变黑，但热点仍在工作"
    已在 v2026.12.07.3 中修复：热点现在每隔几秒以及每次通话之后都会刷新面板；旋钮一分钟没有动过之后，第一次转动会重新启动面板。如果是较早的版本，请[更新](update.md)。

    如果仍然出现：转动一下旋钮，等一秒钟。如果屏幕还是黑的，请[提交 issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose)，写明版本（网页的页脚，或控制台的 `version`）以及当时热点正在做什么。

??? question "屏幕上下颠倒"
    在控制台输入 `set flip 1`，或在网页仪表板上使用*屏幕旋转 180°*。

??? question "忘记了网页密码"
    使用控制台：所有设置都可以在那里完成，不需要网页登录。作为最后的办法，在开机画面期间按三次旋钮，再按三次确认：这会**清除所有设置**（恢复为 admin / pi-star，没有 Wi-Fi）。

??? question "恢复出厂固件"
    如果是用 `tools/flash-app1.sh` 安装的：`tools/slot.py app0`。如果擦除过设备：写入你的备份（`esptool write_flash 0 backup-16MB.bin`）。没有备份时，参见[出厂固件存档](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica)。

报告问题时，请注明版本号：它显示在菜单底部、*菜单 → 致谢*（Menu → Credits）、网页的页脚，以及控制台 `version` 命令的回答中。也请附上 `diag` 的输出。或者直接附上[支持文件](diagnostics.md)：它包含以上所有内容，且所有密码都已去除。
