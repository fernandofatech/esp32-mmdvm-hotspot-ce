# 首次设置

热点需要四样东西：一个 Wi-Fi 网络、你的呼号和 DMR ID、一个频率，以及一个 DMR
网络和它的密码。选择你最喜欢的方式即可。

=== "手机（设置网络）"

    1. 附近没有已保存的 Wi-Fi 时，热点会打开自己的网络 **`MMDVM-Setup`**
       （密码 `mmdvm1234`）。
    2. 用手机连接它：设置页面会自动打开（也可以访问 `http://192.168.4.1`）。
    3. 用 **admin / pi-star** 登录，并立即修改这个密码（*管理*）。
    4. 在 *WiFi 配置* 中添加你的 Wi-Fi：最多 6 个网络，例如家里的 Wi-Fi 和手机的个人热点。热点会按顺序尝试（从 0 号位开始），只有全部连接不上时才会再次打开 `MMDVM-Setup`。

=== "电脑（USB 控制台）"

    用任意串口终端以 **115200 波特率**打开（Arduino Serial Monitor、`screen`、PuTTY、
    `tools/console.py`），然后输入：

    ```text
    wifi add "Home WiFi" homepassword
    wifi add "My Phone" phonepassword
    set callsign N0CALL
    set id 1234567
    set essid 1
    set rx 433050000
    set tx 433050000
    set cc 1
    set server 2001.master.brandmeister.network
    set password your-hotspot-password
    reboot
    ```

    控制台从不显示任何机密内容：`get password` 只会告诉你是否已设置密码。

=== "网页界面"

    热点连上你的 Wi-Fi 之后，打开 `http://esp32-mmdvm.local`（或屏幕上显示的
    IP 地址），进入*热点配置*和 *DMR 模式*。

## 逐项说明

| 设置 | 填写内容 |
|---|---|
| 呼号 | 你执照上的呼号 |
| DMR ID | 你在 [radioid.net](https://radioid.net) 获得的 7 位 ID |
| ESSID | `0` 表示不使用，或 `1`–`99`：网络看到的是 `ID × 100 + ESSID`（9 位数）。你的每台热点都要使用不同的 ESSID。 |
| 接收 / 发射频率 | 单位为 Hz，例如 `433050000`。单工热点的两个值相同。请使用你所在国家允许的热点频率，避开中继台的输入频率和卫星频段。 |
| 色码 | 通常为 `1`。必须与电台信道上的设置一致。 |
| 服务器 | 你所用网络的一个主服务器：参见[网络](networks.md) |
| 密码 | BrandMeister 和 TGIF：你在其自助页面设置的个人**热点密码**。其他网络：公共密码，网页上会自动填好。 |

## 电台

在电台上写入一个信道：相同的频率（单工）、相同的色码、**时隙 2**，以及你想使用的通话组联系人（例如 TG 91，全球）。如果也想从电台上断开通话组，再添加一个私人呼叫联系人 **4000**。使用这个版本，你也可以在热点上完成这一操作：参见[通话组](talkgroups.md)。

## 屏幕上下颠倒

不同商品外壳的屏幕安装方向不同。可以在旋钮菜单中翻转（*旋转屏幕*，Rotate screen），也可以在控制台输入 `set flip 1`，或在网页仪表板上使用*屏幕旋转 180°*。立即生效，重启后仍然保留。

## 屏幕语言和版本

在你选择语言之前（旋钮菜单 → *语言*（Language），或在控制台输入 `set lang`），屏幕使用首次设置时所用浏览器的语言。每次热点启动时，都会用大号字体显示固件版本；其他查看位置参见[更新](update.md#which-version-do-i-have)。
