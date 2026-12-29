# 语音模式

热点支持 **DMR、C4FM（YSF 和 FCS）、D-Star、M17、P25 和 NXDN**，还能让 C4FM 电台上 DMR 通话组。一次只有一种模式处于活动状态；切换只需一秒，无需重启。本页是每种模式的简要说明：电台要怎样写频，以及如何选择在哪里通话。详细内容见[网络](networks.md)。

!!! info "模式 wiki"
    各模式的历史、支持它的电台、完整的电台设置示例和现成的写频文件，见[模式 wiki](wiki/index.md)。

| 你的电台 | 热点上的模式 | 通话去处 | 你需要 |
|---|---|---|---|
| DMR | DMR | BrandMeister、TGIF、FreeDMR、ADN、DMR+、SystemX 通话组 | DMR ID |
| DMR | 使用 XLX 反射器的 DMR | 一个 XLX 模块（A 到 Z） | DMR ID |
| Yaesu C4FM | YSF | YSF 反射器或 FCS 房间 | 呼号 |
| Yaesu C4FM (DN) | C4FM > DMR | 一个 DMR 通话组 | DMR ID |
| D-Star | D-STAR | XLX、DCS 和 XRF 反射器 | 呼号 |
| M17 | M17 | M17 反射器 (mrefd)，模块 A 到 Z | 呼号 |
| P25 | P25 | P25 反射器（编号就是通话组） | DMR ID |
| NXDN | NXDN | NXDN 反射器（编号就是通话组） | NXDN ID |

在所有模式下，电台的 RX 和 TX 都使用**热点频率**（单工）。

## 切换模式

* **屏幕：** 按下旋钮 → *模式 (Mode)*，转到所需模式并按下。
* **网页：** 仪表板上的*当前模式*选择框。
* **控制台：** `mode dmr`、`mode ysf`、`mode dstar`、`mode m17`、`mode p25`、`mode nxdn`、`mode ysf2dmr`、`mode off`。

重启后模式保持不变。*关闭（无语音模式）(Off (no voice mode))* 会保持 Wi-Fi 和网页运行，而调制解调器静默。

![旋钮菜单](../assets/screens/tft-mode-menu.png){ width="320" }
![模式](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**电台：** 热点的色码 (1)、**时隙 2**、一个指向通话组的组呼联系人（例如 TG 91），并把通话组加入接收组列表。向 4000 发起私人呼叫可断开；在 BrandMeister 上，向 9990 发起私人呼叫是回声测试 (Parrot)。

**选择通话组：** 从电台在该通话组上按下 PTT，或按下旋钮 → *通话组 (Talkgroups)*，从热点连接它（无需给电台写频）。见[通话组](talkgroups.md)。

## 在 XLX 反射器上使用 DMR { #xlx }

!!! tip "新功能，应用户要求"
    XLX 反射器列表就在热点里：选择编号和模块即可，不用查地址。

**电台：** 使用上面的 DMR 信道，联系人为 **TG 6**（组呼），时隙 2。可选：私人呼叫 4001 到 4026 更换模块（A 到 Z），4000 断开连接。

**选择反射器：** 在网页上，*DMR 模式 → DMR 网络 → 服务器 → XLX 反射器*。然后在屏幕上，按下旋钮 → *通话组*：*XLX 反射器 (XLX reflectors)*（列表，约 900 个）、*输入 XLX 编号 (Type an XLX number)*、*模块 (Module)* 和*断开连接 (Unlink)*。控制台：`xlx link 950 D`、`xlx module E`，用 `xlx off` 回到你的主站。

![XLX 主页](../assets/screens/tft-xlx-home.png){ width="320" }
![XLX 菜单](../assets/screens/tft-xlx-chooser.png){ width="320" }
![XLX 列表](../assets/screens/tft-xlx-list.png){ width="320" }
![XLX 模块](../assets/screens/tft-xlx-module.png){ width="320" }

详情见：[XLX 反射器](networks.md#xlx)。

## C4FM：YSF 反射器

**电台 (Yaesu)：** 一个使用热点频率的信道，数字模式 **DN** 或 **VW**，DG-ID **00**（或关闭）。不使用 Wires-X。

**选择反射器：** 按下旋钮 → *YSF 反射器 (YSF reflectors)*：收藏、按国家、全部按名称，或输入编号。控制台：`ysf link 21080`、`ysf unlink`。

![YSF 主页](../assets/screens/tft-ysf-home.png){ width="320" }
![YSF 反射器](../assets/screens/tft-ysf-chooser.png){ width="320" }
![按国家](../assets/screens/tft-ysf-groups.png){ width="320" }
![反射器列表](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM：FCS 房间 { #fcs }

!!! tip "新功能，应用户要求"
    FCS 是另一个 C4FM 网络。在 YSF 模式下，热点连接一个 YSF 反射器**或**一个 FCS 房间。

**电台：** 与 YSF 相同的 C4FM 信道。

**选择房间：** 按下旋钮 → *YSF 反射器* → *FCS 房间 (FCS rooms)*：收藏的房间、*输入房间编号 (Type a room number)*（例如 `00450` 表示 FCS004-50），或先选服务器再选房间。控制台：`ysf fcs 00450`、`ysf fcs list 4`。

![FCS 房间菜单项](../assets/screens/tft-ysf-fcs.png){ width="320" }
![FCS 服务器](../assets/screens/tft-fcs-servers.png){ width="320" }
![FCS 房间](../assets/screens/tft-fcs-rooms.png){ width="320" }

详情见：[FCS 房间](networks.md#fcs-rooms)。

## C4FM 电台上 DMR 通话组 { #c4fm-dmr }

!!! tip "新功能，应用户要求"
    类似 Pi-Star 上的 YSF2DMR：你的 Yaesu 通过已有的 DMR 登录在 DMR 通话组上通话。

**电台：** 使用 C4FM 信道，但**仅限 DN**（VW 无法转换；屏幕会提示你）。

**选择通话组：** 先设置好 DMR（使用同一个登录）。然后按下旋钮 → *模式* → *C4FM > DMR*，再在菜单中选择 *C4FM > DMR 通话组 (C4FM > DMR talkgroup)*：选一个你收藏的 DMR 通话组或输入编号。控制台：`xmode tg 91`、`mode ysf2dmr`。

![通话中的 C4FM > DMR](../assets/screens/tft-x2d-home.png){ width="320" }
![菜单](../assets/screens/tft-x2d-menu.png){ width="320" }
![通话组](../assets/screens/tft-x2d-tg.png){ width="320" }

详情见：[C4FM 电台上 DMR 通话组](crossmode.md)。

## D-Star

**电台：** 一个使用热点频率的 DR 模式信道：

| 字段 | 设为 |
|---|---|
| MY | 你的呼号 |
| RPT1 | 热点呼号，模块字母在第 8 位 (`PA1ABC B`) |
| RPT2 | 热点呼号，第 8 位为 `G` (`PA1ABC G`) |
| UR | `CQCQCQ` |

**选择反射器：** 按下旋钮 → *D-Star 反射器 (D-Star reflectors)*：收藏、XLX / DCS、XRF 或输入 XLX 编号，然后选择模块。从电台：UR `XLX123BL` 连接，`       U` 断开。控制台：`dstar link XLX123 B`。不支持 REF (DPlus) 反射器。

![D-Star 主页](../assets/screens/tft-ds-home.png){ width="320" }
![D-Star 反射器](../assets/screens/tft-ds-chooser.png){ width="320" }
![反射器列表](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**电台：** 一个使用热点频率的 M17 信道，源 = 你的呼号，CAN 0。目的地可以任意填写：呼叫都会发往已连接的反射器。

**选择反射器：** 按下旋钮 → *M17 反射器 (M17 reflectors)* → *反射器列表 (Reflector list)*，然后选择模块。从电台：目的地 `M17-XOR C` 连接，`UNLINK` 断开，`ECHO` 是回声测试。控制台：`m17 link M17-XOR C`。

详情见：[M17](m17.md)。

## P25

**电台：** 一个使用热点频率的常规 P25 信道，**NAC 293**，通话组为反射器的通话组（例如 10200）。电台 ID 就是你的 DMR ID。

**选择通话组：** 按下旋钮 → *P25 通话组 (P25 talkgroups)*，或从电台呼叫列表中的另一个通话组（TG 9999 断开连接）。控制台：`p25 link 10200`。

![P25 主页](../assets/screens/tft-p25-home.png){ width="320" }
![P25 通话组](../assets/screens/tft-p25-chooser.png){ width="320" }
![P25 列表](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**电台：** 一个使用热点频率的常规 NXDN 信道，**NXDN 4800 (6.25 kHz)**，**RAN 1**，组呼到反射器的通话组（例如 65000）。

**选择通话组：** 按下旋钮 → *NXDN 通话组 (NXDN talkgroups)*，或从电台呼叫它（TG 9999 断开连接）。控制台：`nxdn link 65000`。

![NXDN 主页](../assets/screens/tft-nxdn-home.png){ width="320" }
![NXDN 通话组](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## 在浏览器中收听 { #player }

网页顶栏的 🔊 按钮会打开**播放器**：一个小窗口，在浏览器中播放正在经过热点的通话，延迟约半秒。它能播放全部七种语音模式：**DMR**、**M17**、**P25**、**D-Star**、**NXDN**，以及宽 (VW) 和普通 (DN) 两种模式的 **YSF**，无论来自反射器还是你的电台。加密呼叫保持静音。对于 BrandMeister 通话组，“实时”页面还有一个**在 Hoseline 上收听**链接。

第一次使用时，浏览器会从 GitHub 加载语音解码器（约 200 KB），并交给热点一份副本，热点把它保存在 LittleFS 中供下次使用。播放器及其解码器是 PD2EMC 在原版固件中的作品；解码器包括 Codec 2、RadioFoundry 的 IMBE 和 D-Star 解码器，以及用于 AMBE+2 的 VA3BPF 的 dmr-vocoder，经其许可用于业余无线电（致谢见“许可证”页面）。

### 从播放器讲话 (M17) { #talk }

在 **M17** 模式下连接到反射器时，播放器还会显示**按住说话**按钮。按住它（或空格键）讲话；松开即停止。勾选**点按开始，点按停止**后，点按一次开始，再点按一次停止；播放器播放时，头戴式耳机或耳塞的播放/暂停键也有同样作用。浏览器录制麦克风并自行进行 Codec 2 编码；热点以你的呼号把它作为一次呼叫发送到反射器，仅走网络（不会在 RF 上发射）。有通话正在进行时，按钮会提示“忙”；每次呼叫在 3 分钟后停止。

- **麦克风需要 HTTPS。** 浏览器只在安全页面上开放麦克风，而热点提供的是普通 HTTP。请在你的网络中用带 HTTPS 的反向代理（Traefik、Caddy、nginx）代理它，或在 Chrome 或 Edge（包括 Android）中把热点地址添加到 `chrome://flags/#unsafely-treat-insecure-origin-as-secure`。在 iPhone 或 iPad 上只能使用 HTTPS。
- **蓝牙耳机：** 请与手机或电脑配对。ESP32-S3 只有低功耗蓝牙 (Bluetooth LE)，没有耳机所用的经典蓝牙配置文件 (A2DP, HFP)，所以热点自己无法配对耳机。
- 目前仅支持 M17。其他模式需要在浏览器中有语音编码器；DMR 正在等待作者允许使用他的编码器。

## 哪些内容经过了空中测试

每种模式的网络侧都在真实的反射器和通话组上测试过。用真实电台发起的呼叫在 DMR 上测试过。其他模式的无线电侧遵循参考软件（MMDVMHost 和 G4KLX 的各网关）及测试向量，但还没有用真实电台试过。如果你使用其中某种模式，请到[帮助](help.md)告诉我们结果：这对大家都有帮助。
