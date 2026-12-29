# 通话组

使用单信道电台时，以前要换通话组，得先拨 4000 断开原来的通话组，再在新的通话组上按下 PTT。在这个版本中，由**热点**来完成这件事。

## 连接通话组

| 位置 | 方法 |
|---|---|
| 屏幕 | **按下旋钮** → *通话组*（Talkgroups）→ *收藏*（Favourites）（或其他选项，见[下文](#on-the-screen-the-talkgroups-menu)），转到想要的通话组，**按下**连接 |
| 网页 | *DMR 模式 → 通话组*：在收藏上按**连接**、输入编号，或浏览列表 |
| 控制台 | `tg 91` |

热点会向该通话组发送一次短呼叫（约一秒，没有声音），与在电台上对它按一下 PTT
完全一样，网络随即把它添加为动态通话组。该通话组上的其他人可能会短暂看到你的呼号。

## 在屏幕上：通话组菜单 {#on-the-screen-the-talkgroups-menu}

*应用户要求添加。* **按下旋钮** → *通话组*会打开一个小的选择菜单：

| 选项 | 作用 |
|---|---|
| *收藏* | 你的收藏，和以前一样：转动，**按下**连接 |
| *全部BrandMeister通话组*（All BrandMeister talkgroups） | 按地区列出的完整 BrandMeister 列表：首先是你自己的国家（DMR ID 的前三位），然后是*全球*（Worldwide，编号小于 1000），接着是其他所有国家。打开一个地区，转到某个通话组，**按下**连接 |
| *输入通话组*（Type a talkgroup） | 数字键盘（最多 7 位）。编号在 BrandMeister 列表中时会显示名称；按 **OK** 连接 |
| *单呼*（Private call） | 输入呼号或 DMR ID：见下文的[私人呼叫模式](#private-call-mode-new) |
| *静态通话组 (BM)*（Static talkgroups (BM)） | 仅在保存了 API 密钥时出现：热点在 BrandMeister 或 TGIF 上的静态通话组，参见 [BrandMeister 管理器](#bm-manager) |

**长按**旋钮返回上一步。在长列表中快速转动时，每次移动五行。

热点会在你第一次打开时下载 BrandMeister 列表（约 45 KB），保存在内存中，并在闪存中存一份副本，因此重启后仍然可用；七天后会重新下载。没有互联网时屏幕会给出提示：**按下**重试。

| 通话组菜单 | 所有 BrandMeister 通话组 | 某个地区的列表 |
|---|---|---|
| ![通话组菜单](../assets/screens/tft-tg-menu.png) | ![BrandMeister 地区](../assets/screens/tft-tg-bm-regions.png) | ![BrandMeister 列表](../assets/screens/tft-tg-bm-list.png) |

屏幕上的选择菜单显示*收藏 (3)*（数字是你保存的收藏数量）、*所有 BrandMeister 通话组*、*输入通话组*和*私人呼叫*。地区列表会显示每个地区有多少个通话组；进入地区后，底部一行显示*按下：连接   长按：返回*（push: link   hold: back）。

![输入通话组](../assets/screens/tft-tg-type.png){ width="480" }

*输入通话组*：转到一个数字，**按下**输入，*删除*（del）用于擦除，**OK** 用于连接。编号与
BrandMeister 列表匹配时，名称会立即显示在编号上方（这里是 724，*Brazil Nacional*）。

## 私人呼叫模式（新） {#private-call-mode-new}

!!! warning "尚未经过实际通联测试"
    *应用户要求添加。* 私人呼叫模式是 v2026.12.07.3 的新功能，尚未经过实际通联测试。如果你试用了，请在[帮助](help.md)中告诉我们结果。

用只有通话组信道的电台，私下呼叫某一个电台。**按下旋钮** →
*通话组* → *私人呼叫*，输入呼号（或 DMR ID）并选择 **OK**：热点会在
radioid.net 上查询，并显示姓名、城市和 ID。**按下**开始，**长按**取消。

| 呼号或 DMR ID | 屏幕上的 PRIV | 取消私人呼叫 |
|---|---|---|
| ![私人呼叫键盘](../assets/screens/tft-tg-private.png) | ![PRIV 标记](../assets/screens/tft-tg-priv-marker.png) | ![取消私人呼叫](../assets/screens/tft-tg-menu-priv.png) |

键盘上显示*输入呼号或DMR ID,按OK查询*（Callsign or DMR ID, OK looks it up）：转到一个键，**按下**输入，*删除*用于擦除，**OK** 查询该电台。

开启期间：

- 你的电台发出的每次呼叫，都会以**对该电台的私人呼叫**发送到网络，无论电台设置在哪个通话组。对 4000（断开连接）和 9990（回声测试 Parrot）的呼叫不受影响；
- 屏幕顶部显示 **PRIV** 和对方的呼号；
- 如果你的电台 **10 分钟**内没有呼叫，它会自动结束；也可以用旋钮菜单中的*取消私人呼叫 …*（Cancel private call …）结束。

控制台：`private PU2XYZ`、`private 7241234`、`private off`，以及用 `private` 查看状态。

!!! note
    你的电台仍然显示它呼叫的通话组：热点是在发往网络的途中更改了目的地。对方的应答会以私人呼叫的形式发到你自己的 DMR ID。

## 断开所有通话组 (4000)

| 位置 | 方法 |
|---|---|
| 屏幕 | **按下旋钮** → *断开 TG (4000)*（Disconnect TG (4000)）→ **按下** |
| 网页 | **断开通话组 (4000)** |
| 控制台 | `unlink` |

BrandMeister、TGIF 和 XLX 会收到对 4000 的私人呼叫；FreeDMR、ADN 和 SystemX 会收到对
TG 4000 的组呼，这正是它们各自所要求的方式。静态通话组（在 BrandMeister SelfCare 中或用
RPTO 选项设置）不受影响。

## BrandMeister 管理器和 TGIF 管理器 { #bm-manager }

!!! tip "应用户要求添加"
    类似 Pi-Star 和 WPSD 的 BM Manager：直接在热点上查看、添加和移除热点在 BrandMeister 或
    TGIF 上的**静态**通话组，并断开动态通话组。

!!! warning "尚未经过实际通联测试"
    BrandMeister 管理器和 TGIF 管理器是新功能，尚未经过实际通联测试（它们需要你自己的 API 密钥）。如果你试用了，请在[帮助](help.md)中告诉我们结果。

静态通话组在网络上一直保持连接，重启后也不例外，直到你移除它们。动态通话组（通过按 PTT 连接）会在一段时间后断开，也可以用 4000 断开。

当 DMR 主服务器是 BrandMeister（`*.brandmeister.network`）或 TGIF
（`tgif.network`）时，会出现管理器。它使用热点登录时的 ID：DMR ID，或者 DMR ID 后面加上两位 ESSID（`724123401`）。网页上的卡片会显示这个 ID。

### API 密钥

更改需要个人密钥。热点把它保存在设置中，之后不再显示：网页和控制台只会说明是否已保存密钥，导出配置时也不包含它。

**BrandMeister**

1. 登录 [BrandMeister SelfCare](https://brandmeister.network/)。
2. 打开 *Profile settings*（右上角你的呼号）→ *API keys* → *Add*。
3. 起一个名称，创建密钥，并立即**复制完整的密钥**：它很长，而且 BrandMeister
   只显示一次。
4. 粘贴到热点上：*DMR 模式 → BrandMeister 管理器 → API 密钥* → **保存密钥**，或者在[控制台](console.md)输入 `set bmkey <key>`。

读取列表不需要密钥；添加、移除和断开则需要。密钥必须属于拥有该热点 DMR ID 的账户。

**TGIF**

1. 登录 [TGIF Self Care](https://tgif.network/)。
2. 打开 *Static Talkgroups & API Tokens*，输入热点的准确 ID（带 ESSID，与卡片显示的一致），需要的话加一个标签，然后创建令牌。
3. 立即复制：TGIF 只显示一次，而且它只对该 ID 有效。它不是热点密码。
4. 粘贴到热点上：*DMR 模式 → TGIF 管理器 → API 密钥*，或输入 `set tgifkey <token>`。

TGIF 要求客户端不要轮询：热点只在你打开页面时和每次更改后读取一次列表；**刷新**会重新读取。TGIF 没有用于动态通话组的 API：请使用**断开通话组 (4000)**。可选的时隙以 TGIF 报告的为准（单工热点：TS2），每个时隙的数量上限也是如此。

### 在网页上

*DMR 模式*，位于*通话组*下方：静态通话组，用 **✕** 移除；编号和时隙，配合**添加静态**（默认 TS2）；动态通话组，配合**断开动态通话组**（仅限 BrandMeister）；以及**刷新**。出现问题时卡片上会有说明：没有密钥、密钥被拒绝 (401)、密钥不允许用于此 ID (403)、网络尚不认识该热点、没有互联网。

!!! note "用哪个时隙？"
    单工热点工作在 TS2，所以默认是 TS2。较早的 BrandMeister 设置对单工热点使用
    TS0：如果静态通话组在 TS2 上收不到，请试试 TS0。**断开动态通话组**会清除 TS0、TS1 和 TS2。

### 在屏幕上

为当前网络保存密钥后，**按下旋钮** → *通话组*会多出一个选项*静态通话组 (BM)*（或 *(TGIF)*）。它从网络读取列表：

- 第一行 *+ 将 TG 91 设为静态*（+ Make TG 91 static）把你当前连接的通话组设为静态 (TS2)。只有该通话组还不是静态时才会显示；
- 转到一个静态通话组并**按下**：*从静态列表中移除?*（Remove it from the static list?）**按下**移除，**长按**取消。

列表下方一行显示*正在查询网络...*（Asking the network...）、*完成*（Done）或出错原因。密钥本身需要在网页或控制台上设置。

### 在控制台上

| 命令 | 作用 |
|---|---|
| `bm static` | 热点的静态（在 BrandMeister 上还有动态）通话组 |
| `bm add <tg> [slot]` | 添加静态通话组（不指定时为时隙 2） |
| `bm del <tg> [slot]` | 移除静态通话组 |
| `bm drop` | 断开动态通话组 (BrandMeister) |
| `set bmkey <key>` · `set tgifkey <token>` | 保存密钥；回答只有 *saved*。`set bmkey -` 会删除它 |
| `get bmkey` · `get tgifkey` | *set*（已设置）或 *not set*（未设置）（从不显示密钥） |


## 一次一个通话组

用网页上的开关或 `set single 1` 打开。当你的电台呼叫另一个通话组时，呼叫照常通过；松开 PTT 后，热点会断开其他通话组 (4000)，并重新连接新的通话组。这样始终只保留你最后呼叫的那个通话组。

FreeDMR 内置了同样的功能：[选项](networks.md#options-rpto)中的 `SINGLE=1`。

## 用电台发送远程命令 { #remote-commands }

!!! tip "应用户要求添加"
    类似 Pi-Star 的 RemoteCommand：用电台控制热点，在够不到屏幕和网页时很方便。

!!! warning "尚未经过实际通联测试"
    用电台发送的远程命令尚未经过实际通联测试。如果你试用了，请在[帮助](help.md)中告诉我们结果。

用网页界面 DMR 页面上的开关**来自我的电台的远程命令**打开，或在控制台输入 `set rfcmd 1`（默认关闭）。之后，从你的电台向以下任一 ID 发起**私人呼叫**就会执行一条命令：

| 私人呼叫 | 结果 |
|---|---|
| 999001 | 重启热点（3 秒后） |
| 999002 | 加载下一个已保存的配置档案（没有保存时，屏幕显示*无档案*（No profiles）） |
| 999003 | 重新登录 DMR 网络 |
| 999004 | 在热点频率上用 CW 发送你的呼号和热点的 IP 地址：没有屏幕时，用电台收听 |
| 999005 | 打开或关闭“一次一个通话组” |

在电台中为每条命令写入一个私人呼叫联系人。规则如下：

- 只有来自**你自己的 DMR ID**（热点设置中的那个）的呼叫才有效。范围内其他电台呼叫同一号码会被忽略，来自网络的任何呼叫也会被忽略；
- 该呼叫**不会发送到网络**，也不会连接或断开任何通话组；
- 屏幕显示*远程命令*（REMOTE COMMAND）和执行的操作，日志中会有一行 `[RFCMD]`。

## 用电台收发 SMS 和 GPS (BrandMeister) { #sms-gps }

来自 DMR 电台的文字短信和 GPS 位置现在可以双向通过热点，和 Pi-Star 热点一样：数据前导、数据头及其数据块会发往网络，来自网络的消息（发给你的短信）会发射给电台。热点不读取文字内容；屏幕显示*短信 / 数据*（SMS / data）以及来源和目的地，日志中会有一行
`[DMR] SMS/data`。`stats` 和 `diag` 会统计两个方向的数据呼叫次数。

**发送测试短信。** 在 BrandMeister 上，短信服务 **262993** 会回复消息。在电台上写一条内容为 `help` 的短信，在热点的信道 (TS2) 上以**私人**消息发送到 ID 262993，等待几秒钟：带有命令列表的回复会以短信形式发回电台。电台的短信格式必须与 BrandMeister SelfCare 中设置的 **Brand**
一致；如果没有收到回复，请试试电台的其他短信格式（在 AnyTone 上：*Motorola*、*Hytera* 或
*DMR standard*）。在 BrandMeister 自己的仪表板 (*Last Heard*) 上，这条消息显示为从你的 ID 到
262993 的数据呼叫。

**GPS 到 APRS。** 带 GPS 的电台会以私人数据呼叫的形式，把位置发送到 BrandMeister 的 APRS
网关，其 ID 为 **MCC + 999**：前三位是你的 BrandMeister 主服务器的国家代码（美国为 310999，德国为 262999，巴西为 724999）。在电台中为该 ID 建立一个私人联系人，把它选为 GPS 目的地，并设置发送间隔。在 BrandMeister SelfCare 中设置你的
APRS 呼号、SSID、图标和 **Brand**。几分钟后，电台就会以该呼号出现在
[aprs.fi](https://aprs.fi) 上。

!!! note "BrandMeister 的服务"
    262993 和 APRS 网关是 BrandMeister 的服务。在其他网络上，数据呼叫同样会通过热点，但只有该网络提供这项服务时才会得到回应。

## 发射时间限制 { #tot }

如果你的电台单次发射超过限制（默认 **180 秒**），热点会停止向网络转发，直到你松开 PTT。这就是 MMDVMHost 的 `Timeout`：PTT 卡住的电台，或者一直按着发射键的电台，不会为所有人堵塞通话组或反射器。它在所有模式下都有效（DMR、YSF、D-Star、P25、NXDN、M17 和 C4FM > DMR）。发生时屏幕显示 *发射超时*（TX time limit），日志中也会记录；下一次发射重新从零计时。

可以在网页上设置（**设置 → Modem 设置**，*RF 设置*卡片，*TX 时间限制*字段），也可以在控制台输入
`set tot 300`。`set tot 0` 会关闭它。`status` 会显示该值 (`tot_s`)，以及启动以来被切断的发射次数 (`tot_hits`)。

## 收藏

最多 16 个带名称的通话组，显示在 TALKGROUPS 屏幕上。

- 网页：按编号或目录条目旁边的 **★ 添加**，按 **✕** 移除。
- 控制台：`fav`、`fav add 91 World-wide`、`fav del 91`。

## BrandMeister 目录

在网页上打开**浏览 BrandMeister 通话组**：官方列表（155 个国家的约 1,850 个通话组）由你的浏览器直接从
`api.brandmeister.network` 加载（屏幕有自己的副本，见上文）。选择国家，或按名称或编号搜索，然后按**连接**或 **★**。

!!! note
    有些地区通话组不在 BrandMeister 的公开列表中，请直接输入编号。其他网络没有公开列表：请使用编号和收藏。

想在连接之前看看哪些通话组正忙，可以把旋钮转到 **BM LIVE**
页面（[屏幕](screens.md#bm-live)），或在仪表板的*活跃通话组（BrandMeister）*卡片上按**查看**：在某一行上按下（或按**连接**）即可连接。

## XLX 反射器

在 XLX 反射器上，对 **4001–4026** 的私人呼叫用于选择模块 A–Z，4000 用于断开连接；然后在 TG 9、时隙 2 上通话。`tg 4001` 可在热点上连接模块 A。
