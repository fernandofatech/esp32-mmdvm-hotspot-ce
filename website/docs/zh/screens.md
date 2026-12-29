# 屏幕

口袋热点有一个电源开关和一个**旋钮**：**旋转**可在六个页面之间切换，**按下**打开菜单，**长按**返回。底部的圆点表示当前显示的是六个页面中的哪一个。下面的所有图片都是用 `tools/screenshot.py` 从真实设备上截取的，使用的是示例电台（`set privacy 1` 和 `demo`）。

## 通话中

![通话](../assets/screens/tft-call.png){ width="480" }

显示谁在讲话（呼号、姓名、城市、国家和国旗）、通话组和时隙、通话已持续的时间，以及世界地图上从您的热点到对方电台的连线。顶部的 **TX** 表示热点正在向您的电台发射。

## 空闲

![空闲](../assets/screens/tft-idle.png){ width="480" }

最近听到的电台会连同听到的时间一起留在屏幕上。

## 最近的呼叫

![最近的呼叫](../assets/screens/tft-recent.png){ width="480" }

## 网络

![网络](../assets/screens/tft-network.png){ width="480" }

连接状态和主服务器、已启用的模式、Wi-Fi 网络、信号和地址。

## 系统

![系统](../assets/screens/tft-system.png){ width="480" }

## 通话组

![通话组菜单](../assets/screens/tft-tg-menu.png){ width="480" }

| 列表 | 选择中 | 已连接 |
|---|---|---|
| ![通话组列表](../assets/screens/tft-tg-list.png) | ![选择](../assets/screens/tft-choose-tg.png) | ![已连接](../assets/screens/tft-linked.png) |

旋钮菜单 → *通话组*（Talkgroups）会打开选择界面：*收藏*（Favourites）、*所有 BrandMeister 通话组*（All BrandMeister talkgroups，按地区排列的完整官方列表）、*输入通话组*（Type a talkgroup）和*单呼*（Private call）。在列表中，旋转移动，**按下**连接；绿点标记已连接的通话组。要全部断开：菜单 → *断开通话组 (4000)*（Disconnect TG (4000)）。所有选项及图片见：[通话组](talkgroups.md#on-the-screen-the-talkgroups-menu)。

## BrandMeister 实时 { #bm-live }

!!! tip "应用户要求"
    第六个页面 **BM LIVE** 显示 BrandMeister 上此刻哪些通话组正忙，类似 [Hoseline](https://hose.brandmeister.network)：通话组号码和名称、谁在讲话（附呼号所属国家的国旗），通话进行中显示**现在**（now），否则显示上一次通话结束了多久。正在进行的通话排在最前，然后是最近的通话；屏幕可显示六行。

- **筛选**（Filter）：*我的国家*（My country，默认）按您 DMR ID 的前三位数字显示所属国家的通话组（724 巴西：724、7240、72411……）。*整个 BrandMeister*（All of BrandMeister）显示全部，包括 91 等全球通话组。如果您的 DMR ID 没有国家代码，页面会显示全部。
- **按下**旋钮进行选择：列表停止滚动，**旋转**移动，在某一行上**按下**即可连接该通话组（与从通话组菜单连接相同）。在*筛选*行按下可在*我的国家*和*整个 BrandMeister* 之间切换（会保存）。**长按**则退出而不连接。
- 不碰旋钮时，该页面最多在屏幕上停留 10 分钟。您的热点上有通话时仍会占用屏幕，结束后再回到该页面。
- 热点**仅在该页面显示于屏幕时**（或仪表板卡片正在查看，或控制台命令 `hose` 正在运行时）才连接 BrandMeister Last Heard 数据源，离开几秒后即断开，因此绝不会与您的 DMR 音频争抢带宽。屏幕休眠时不会连接。
- 在其他网络（TGIF、FreeDMR……）上，该页面只显示*仅限 BrandMeister*（BrandMeister only）。如果数据源没有响应，则显示*数据不可用*（Feed unavailable）并持续重试。
- 网页仪表板的**活跃通话组（BrandMeister）**卡片中有同样的列表：点击**查看**（仅在查看开启且标签页可见时才连接），选择筛选条件，然后**连接**某个通话组。

## 旋钮菜单

| 菜单 | 通话中或通话后 |
|---|---|
| ![菜单](../assets/screens/tft-menu.png) | ![带“连接 TG”的菜单](../assets/screens/tft-menu-heard.png) |

| 项目 | 作用 |
|---|---|
| 模式：*DMR*（Mode） | 当前语音模式：DMR、YSF、D-Star、P25、NXDN 或关闭（Off）。按下某一项立即切换，无需重启（见[网络](networks.md#ysf-system-fusion)）。只列出本固件支持的模式 |
| YSF 反射器（YSF reflectors） | 仅当 YSF 是当前模式时出现（并排在最前）：收藏、按国家、按名称列出全部、输入号码、把已连接的反射器加入或移出收藏、断开连接。YSF 为当前模式时，通话组项目会隐藏 |
| D-Star 反射器（D-Star reflectors） | 仅当 D-Star 是当前模式时出现（并排在最前）：收藏、XLX / DCS、XRF、输入 XLX 号码，然后旋转到模块字母并按下；把已连接的反射器加入或移出收藏、断开连接。D-Star 为当前模式时，通话组项目会隐藏 |
| P25 通话组 / NXDN 通话组（P25 / NXDN talkgroups） | 仅当 P25 或 NXDN 是当前模式时出现（并排在最前）：收藏、所有通话组、输入通话组号码、把已连接的加入或移出收藏、断开连接。反射器号码就是通话组（见[网络](networks.md#p25)） |
| 连接 TG *n*（*呼号*）（Link TG） | 当某电台正在（或刚刚）在您未连接的通话组上讲话时出现：按一下即可连接。通话期间菜单会直接打开在这一项 |
| 通话组（Talkgroups） | 收藏、按地区列出的所有 BrandMeister 通话组、输入号码，或私呼（见[通话组](talkgroups.md)） |
| 取消私呼 *呼号*（Cancel private call） | 仅在私呼模式开启时出现：结束私呼模式 |
| 断开通话组 (4000)（Disconnect TG (4000)） | 断开动态通话组（会显示已连接的通话组，例如 *Disconnect TG 724*） |
| Wi-Fi 网络（Wi-Fi networks） | 已保存的网络及其信号；按下某一项切换过去，或搜索新网络并用旋钮输入密码 |
| 网页（二维码）（Web page (QR code)） | 显示二维码：用手机相机对准即可打开仪表板 |
| 今天（Today） | 午夜以来的呼叫数、通话时长和最繁忙的通话组 |
| 电台设置（Radio setup） | 电台需要写入的内容：频率、色码、时隙、ID |
| 配置档案（Profiles） | 您保存的网络/射频配置档案，当前使用的带绿点：按下某一项即可载入并重新连接，无需重启；最后一行把当前设置保存为新配置档案。没有保存任何档案时会说明如何创建（见[网络](networks.md#profiles)） |
| 校准（Calibrate） | 根据您电台发射信号的 BER 微调调制解调器频率（见[校准](#calibrate)） |
| 亮度（Brightness） | 高、中、低（会保存） |
| 关闭屏幕（Screen off） | 关闭背光；旋转或按下旋钮即可唤醒 |
| 屏幕超时（Screen timeout） | 从不，或无操作 1、5、15、30 分钟后（会保存） |
| 省电（Battery saver） | 使用电池时，*高*亮度变为*中*（会保存，默认开启） |
| 统计（Statistics） | 开启或关闭匿名使用统计（默认开启）。关闭会删除服务器上本热点的记录。见[遥测与隐私](privacy.md) |
| 在地图上显示（Show on map） | 仅在统计开启时可用：在[社区地图](map.md)上显示您的呼号，位置取整到约 10 km（默认关闭） |
| 旋转屏幕（Rotate screen） | 将画面旋转 180°（会保存） |
| 语言（Language） | 屏幕语言：English、Español、Português、Italiano、Français、日本語、Nederlands、中文。每按一次切换到下一种（会保存） |
| 发送 CW ID（Send CW ID） | 在热点频率上用莫尔斯电码发送您的呼号 |
| 固件更新（Firmware update） | 检查新版本并安装（见[更新](update.md)）。有新版本等待时显示 *Firmware update: vX ready* |
| 致谢（Credits） | 版本、固件作者，以及对 Gustavo（PU4BLA）的纪念（见[致谢](#credits)） |
| 重启热点（Restart hotspot） | 按两次确认 |
| 返回（Back） | 关闭菜单（或长按旋钮） |

菜单可以滚动；右侧的滚动条显示当前位置。菜单会在您上次使用的项目上打开，无操作 15 秒后自动关闭（下面的各页面为 60 秒）。

## 屏幕语言

!!! tip "应用户要求"
    屏幕支持英语、西班牙语、葡萄牙语、意大利语、法语、日语、荷兰语和简体中文。打开菜单，转到**语言**（Language），按旋钮直到菜单显示您想要的语言；它会立即切换，重启后仍然保留。这一项的末尾始终带有英文 *(Language)*，因此即使看不懂屏幕上的文字也能找到它。在串口控制台中：`set lang pt`（`en`、`es`、`pt`、`it`、`fr`、`ja`、`nl`、`zh`）。

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

在您选择语言之前，屏幕会跟随首次设置时所用浏览器的语言（网页会告知热点一次）；之后只要在旋钮或控制台上选择过，就会保持您的设置。

## 自定义开机画面 {#custom-boot-screen}

!!! tip "应用户要求"
    直接在网页界面中把您自己的图片或呼号放到开机画面上：**设置 → 硬件设置**，**开机画面**卡片（仅限带屏幕的开发板）。

| 网页上 | 热点上 |
|---|---|
| ![开机画面卡片](../assets/screens/web/bootlogo.png) | ![自定义开机画面](../assets/screens/tft-bootlogo.png) |

- **图片**：选择 PNG、JPG、GIF 或 WebP 文件。图片会缩放到适合屏幕，并加上背景色（取自图片左上角，可以更改）；*裁剪填充*则会铺满整个区域。
- **文本**：一个呼号（最多 16 个字符）和可选的较小第二行，可设置文字颜色和背景色。文字会以能放下的最大字号显示。

预览与屏幕实际显示的完全一致，包括底部的条带：版本和作者署名始终保留在那里。**保存到热点**会存储画面，热点立即显示 3 秒，之后每次启动都会显示。**恢复默认**会将其删除（也可在串口控制台使用 `bootlogo reset`）。

## 网页二维码

![二维码](../assets/screens/tft-qr.png){ width="480" }

不用输入 IP 地址：打开菜单，选择*网页（二维码）*，用手机相机对准屏幕。如果热点处于自己的接入点模式（首次设置），请先加入它的 Wi-Fi。

## Wi-Fi 网络 {#wi-fi-networks}

![Wi-Fi 网络](../assets/screens/tft-wifi.png){ width="480" }

显示热点上保存的网络（最多 6 个），正在使用的标为绿色，并显示范围内每个网络的信号（不在范围内则显示*未发现*，not seen）。旋转选择，**按下**打开该网络的选项：

- **连接**（Connect）：热点连接到该网络并显示结果。如果没有响应，则像开机时一样依次尝试所有已保存的网络。
- **忘记此网络**（Forget this network）：从热点中删除名称和密码。按一次，该行变红并显示*再按一次删除*（Push again to forget），再按一次确认。如果它是正在使用的网络，热点会断开并寻找另一个已保存的网络。
- **返回**（Back），或长按旋钮，回到列表。

### 用旋钮加入新网络

!!! tip "应用户要求"
    应用户要求在 v2026.12.07.1 中加入：只用旋钮就能加入新的 Wi-Fi 网络，不需要手机或电脑。

列表的最后一行*搜索网络...*（Search for networks...）会查找范围内的网络。

| 范围内的网络 | 密码键盘 |
|---|---|
| ![范围内的网络](../assets/screens/tft-wifi-scan.png) | ![密码键盘](../assets/screens/tft-wifi-keyboard.png) |
| **正在连接** | **密码错误** |
| ![正在连接](../assets/screens/tft-wifi-joining.png) | ![密码错误](../assets/screens/tft-wifi-wrong.png) |

1. 按下*搜索网络...*。几秒后，列表会按信号由强到弱显示范围内的网络：正在使用的（*使用中*，in use）、已保存的（*已保存*，saved）、开放的（*开放*，open），有密码的带锁图标，并显示以 dBm 为单位的信号。末尾的*重新搜索*（Search again）会再查找一次。
2. 按下某个网络。已保存的会立即连接，有密码的会打开键盘。开放网络（无密码）需要**按两次**：第一次只会标上*重试?*（again?），这样多按一下也不会让您误连到别人的开放网络。
3. 在键盘上，**旋转**逐键移动（最后一个键之后回到第一个），**按下**输入。底行：`ABC`/`abc` 切换大小写，`#+=` 符号，`space` 空格，`del` 删除最后一个字符，`hide`/`show` 隐藏或显示密码，`OK` 连接。Wi-Fi 密码至少有 8 个字符。
4. 连接时屏幕显示*正在连接到 ...*（Connecting to ...）。连接成功后，该网络会**保存**到空闲位置（如果该名称已保存，则使用原位置；如果 6 个位置都已占用，则替换最后一个既非默认也非正在使用的网络），热点随即使用它继续工作，包括 DMR 网络。连接失败时，键盘会带着您输入的内容重新出现，方便修改，并显示原因：*检查密码*（check the password，密码被拒绝）、*找不到网络*（network not found，超出范围或仅有 5 GHz）、*没有获得 IP*（got no IP，已加入，但网络没有分配地址）或*无响应*（no answer，网络没有响应）。热点最多等待 30 秒；如果已加入、只差地址，则最多等待 45 秒：手机热点，尤其是 iPhone，唤醒较慢。在 iPhone 上，请打开*最大兼容性*，并在连接期间保持“个人热点”界面打开。

**长按**返回上一步：键盘、网络列表、已保存的网络、菜单。仍然可以在网页、控制台或[安装器](web-installer.md)中添加网络。

## 今天

![今天](../assets/screens/tft-today.png){ width="480" }

从本地时间午夜起统计：呼叫次数（以及其中有多少来自您的电台）、通话时长、最长的一次通话和最繁忙的通话组。控制台中的同样数据：`today`。

## 电台设置

![电台设置](../assets/screens/tft-radio.png){ width="480" }

用大字显示您电台信道所需的全部内容：频率、色码、时隙、一个入门通话组，以及您的 DMR ID。外出时给电台写频很方便。

## 校准 { #calibrate }

!!! tip "应用户要求"
    类似 Pi-Star 中的校准（MMDVMCal），但只用旋钮，不需要电脑。

!!! warning "尚未经过空中实测"
    校准画面可以工作，但根据真实电台的 BER 进行校准尚未在空中测试过。如果您试过，请在[帮助](help.md)中告诉我们结果。

便宜的 MMDVM_HS 调制解调器经常有几百 Hz 的频率偏差。热点仍能解码您的电台，但会有误码：网络上的音频断断续续或像机器人，日志中出现 `RS FAILED`。**按下旋钮**，选择*校准*：

- 左侧的大数字是以 Hz 为单位的 **RX 频偏**；右侧是您电台发射信号的 **BER**（误码率），讲话时实时更新，之后保留：低于 1 % 为绿色，低于 3 % 为黄色，更高为红色；
- **按下电台的 PTT**，讲几秒钟。任何通话组都可以：此画面打开期间，不会向网络发送任何内容；
- **旋转**旋钮，每格将频偏移动 25 Hz（快速旋转为 100 Hz）。松开 PTT 后，调制解调器立即使用新值，无需重启（其间显示*本次通话后生效...*，applying after this call...）；
- 再次发射并比较。每次发射都会在下方的历史记录中增加一条（频偏和 BER，最新的在前）；
- **按下**保存 BER 最低的频偏；**长按**退出并恢复原来的值。

TX 频偏会同步移动相同的量（屏幕上显示*（跟随 RX）*，(follows RX)），因为这类调制解调器的 RX 和 TX 共用同一颗晶振。只校准 RX：在控制台输入 `set caltx 0`。频偏也可在网页上设置（*Modem 设置*、*RF 设置*，附上一次通话的 BER），或通过控制台：`calib`、`set rxoffset -150`。

好的结果是 BER 低于 1 %。如果始终降不到 3 % 以下，在向任一方向偏离超过约 2 kHz 之前，请先检查距离、色码和天线。

## 固件更新

![固件更新](../assets/screens/tft-update.png){ width="480" }

打开该页面会在 GitHub 上检查最新版本。如果有更新的版本，按一次准备，再按一次安装；进度显示在屏幕上，热点会自动重启。见[更新](update.md)。

## 致谢 {#credits}

![致谢](../assets/screens/tft-credits.png){ width="480" }

菜单 → *致谢*：版本、PD2EMC 和 PD8JO 的原版固件、CA6JAU 的调制解调器固件、PU2TQF 的社区版，以及对 Gustavo（PU4BLA，2024 年 Silent Key）的纪念。见[纪念 PU4BLA](in-memory.md)。

### 在哪里查看版本

版本（例如 *v2026.12.07.3*）以大字显示在开机画面上，也显示在菜单和列表的左下角、*致谢*中、网页的页脚，以及串口控制台的 `version` 命令中。报告问题时请注明版本。

## 网页界面

![仪表板](../assets/screens/web/dashboard.png)

*仪表盘*：热点的实时屏幕，带有与旋钮相同的控制，以及最近的通话和每个模式、服务的状态。

![DMR 页面](../assets/screens/web/dmr.png)

*DMR 模式*：网络、端口、密码（保存后不再显示）、备用主服务器、选项，以及**通话组**卡片，其中有收藏、BrandMeister 目录、断开按钮和“一次一个通话组”。

### 语言

![日语的固件页面](../assets/screens/web/firmware-ja.png)

网页界面支持英语、西班牙语、葡萄牙语、意大利语、法语、日语、荷兰语和简体中文。它会跟随浏览器的语言；右上角的选择器（EN、ES、PT、IT、FR、JA、NL、ZH）可以更改，所选语言会保存在该浏览器中。

### 实时 { #live }

!!! tip "应用户要求"
    在世界地图上显示谁在讲话的全屏页面。可用于电台旁边的平板或手机、墙上的电视，或直播（OBS）。

![通话中的实时页面](../assets/screens/web/live-call.png)

打开 `http://<hotspot>/live`、菜单中的*实时*，或仪表板 *ON AIR* 卡片上的*⛶ 实时*。通话期间：

- 一条线从呼叫者所在国家出发，沿地球上的最短路径到达您的电台，地图会放大以同时显示两端；
- 卡片显示呼号和国旗、姓名、城市、州/省和国家、通话组及其名称、时隙、时长、到您的大致距离（从呼叫者国家中心到您的网格定位方格，也标注在弧线上方），以及电台发送的呼叫者别名（如果有）；
- 来自您自己电台的通话（*RF*）为绿色，地图会放大到您所在的区域。

无人讲话时，地图显示以您的电台为中心的世界，最近听到的电台所在的每个国家各有一个点，右侧列表显示每个电台的发射时长（⏱）。顶栏显示您的呼号、网格定位方格、模式、网络，以及今天的通话次数和音频分钟数。

![空闲时的实时页面](../assets/screens/web/live-idle.png)

**隐私：**该页面绝不显示您的准确位置，只显示 4 位网格定位方格（约 100 × 200 km）。呼叫者显示在其国家的中心。如果连方格也要隐藏，请加上 `?hideme`。

**轻量：**地图、脚本和样式保存在浏览器缓存中（压缩后约 15 KB，只下载一次）。之后页面只获取不到 1 KB 的 JSON：通话期间每 1.5 秒一次，空闲时每 3 秒一次，标签页隐藏时不获取。热点最多每 0.7 秒生成一次该 JSON，因此同时打开多个屏幕的开销与一个相同。动画只使用浏览器能加速的效果，并在系统开启*减弱动态效果*时停止。

| 地址 | 用途 |
|---|---|
| `/live` | 地图、卡片和列表（电视、平板） |
| `/live?view=map` | 不带列表 |
| `/live?view=card` | 只有呼叫者卡片，铺满窗口（OBS 中的浏览器源） |
| `/live?view=card&bg=clear` | 同上，但背景透明，可叠加在摄像头画面上 |
| `/live?hideme` | 地图上不显示您的位置 |

♫ 按钮会在通话开始时播放两声短提示音（默认关闭；选择保存在浏览器中）。⛶ 切换到全屏；在浏览器允许的情况下，页面打开期间屏幕保持常亮。竖屏时，地图位于顶部的横条中，列表在下方。它使用与其他页面相同的登录。

<img src="../assets/screens/web/live-phone.png" alt="手机上的实时页面" width="260">

!!! tip "用 OBS 直播"
    添加一个*浏览器源*（Browser Source），地址为 `http://<hotspot>/live?view=card&bg=clear`，宽 1280、高 320，放在场景的一角。文字大小随源的尺寸变化。如果启用了网页登录，请通过该源的*交互*（Interact）按钮登录一次。

![用于 OBS 的卡片](../assets/screens/web/live-obs.png)

## 自己截图

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
