# 帮助和常见问题

## 去哪里提问

| 你想要 | 前往 |
|---|---|
| 提问、分享技巧 | [Discussions 中的 Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| 报告故障 | [新建 issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| 建议新功能 | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| 展示你的作品 | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| 报告安全问题 | [私密安全通告](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

使用任何语言都可以。附上 `diag` 的输出（USB 控制台，或[网页安装器](web-installer.md)中的**运行 diag**），大多数问题马上就能得到解答。

报告 bug 时，请附上支持文件：**信息 → 系统状态 → 诊断 → 下载支持文件**（或在控制台输入 `support`）。它包含版本、`diag`、`stats`、设置和最近的日志，所有密码都已去除（[诊断](diagnostics.md)）。

## 常见问题

??? question "它支持哪些 DMR 网络？"
    BrandMeister、TGIF、FreeDMR、ADN Systems、DMR+ (IPSC2)、SystemX (FreeSTAR) 和 XLX
    反射器：它们都使用同一种 Homebrew 协议。到目前为止，BrandMeister 的实际通联测试最多；非常欢迎反馈其他网络的使用情况。参见[网络](networks.md)。

??? question "这是官方固件吗？"
    不是。这是在 PD2EMC 和 PD8JO 的工作基础上制作的社区版，他们不对它负责。这个版本的问题请提交到我们的 issues，不要找他们。

??? question "不知道 IP 地址，怎么打开仪表板？"
    按下旋钮 → *网页（二维码）*（Web page (QR code)），用手机相机对准屏幕。地址也显示在状态页面（转动旋钮）上，还可以访问 `http://<hostname>.local/`。

??? question "开机后屏幕是黑的"
    转动或按下旋钮：屏幕可能已关闭（菜单 → *关闭屏幕*，Screen off）或已休眠（*屏幕超时*，Screen timeout）。旋钮功能更新之前的版本，在冷启动后也可能一直黑屏，直到下一次重新上电：请更新固件。如果屏幕变黑而热点仍在工作，参见[故障排除](troubleshooting.md)（已在 v2026.12.07.3 中修复）。

??? question "如何更新固件？"
    直接在热点上更新，不需要电脑：按下旋钮 → *固件更新*（Firmware update），或者使用网页的*固件*页面，或在控制台输入 `update install`。参见[更新](update.md)。

??? question "网页可以显示我的语言吗？"
    可以：英语、西班牙语、葡萄牙语、意大利语、法语、日语、荷兰语和简体中文。使用每个页面右上角的选择框；默认跟随浏览器的语言。

??? question "如何在家里的 Wi-Fi 和手机之间切换？"
    两个都保存（网页的 *WiFi 配置*、控制台的 `wifi add` 或安装器）。出门在外时，热点会自动找到附近可用的网络；要强制使用某个网络，按下旋钮 → *Wi-Fi 网络*（Wi-Fi networks），再按下该网络。

??? question "它能配合我的电台使用吗？"
    任何 DMR (Tier II) 电台都可以。写入一个单工信道，使用热点的频率、相同的色码和**时隙 2**。

??? question "单工还是双工？用哪个时隙？"
    支持的扩展板是单工的（带一个 ADF7021 的 MMDVM_HS），所以热点工作在时隙 2。

??? question "D-Star、YSF、P25 和 NXDN 呢？"
    YSF (System Fusion)、D-Star、P25 和 NXDN 都可以使用：在屏幕、网页或控制台上把其中一个选为当前模式，再选择反射器或通话组（参见 [YSF](networks.md#ysf-system-fusion)、
    [D-Star](networks.md#d-star)、[P25](networks.md#p25) 和 [NXDN](networks.md#nxdn)）。同一时间只有一种模式处于活动状态，切换无需重启。这四种模式的网络侧已经过测试；来自 YSF、D-Star、P25 或 NXDN 电台的呼叫尚未经过实际通联测试，欢迎反馈。

??? question "不用电台怎么切换通话组？"
    在屏幕上（TALKGROUPS 页面）、在网页上，或在控制台输入 `tg 91`。要全部断开：按下旋钮 → *断开 TG (4000)*（Disconnect TG (4000)）。参见[通话组](talkgroups.md)。

??? question "我连接了一个通话组，过一会儿就没声音了"
    如果你一段时间没有在动态通话组上发射，它就会过期（时长由网络决定）。重新连接它，或在网络的自助页面把它设为静态。

??? question "可以恢复出厂固件吗？"
    可以：[网页安装器](web-installer.md) → *出厂固件*。也可以两个都保留，用 `tools/slot.py` 切换（[安装](install.md#3-keep-the-factory-firmware-dual-boot)）。

??? question "更新会丢失设置吗？"
    不会，只要你不选择 *Erase device*。网页更新（*固件*）和
    `write_flash 0x10000 <board>-app.bin` 都会保留设置。

??? question "可以使用手机的个人热点吗？"
    可以：把它保存为六个 Wi-Fi 网络之一。在 iPhone 上请打开*最大兼容性*
    (2.4 GHz)。热点会按顺序尝试已保存的网络。

??? question "我有两台热点使用同一个 DMR ID"
    给每台设置不同的 ESSID（`set essid 1`、`set essid 2`），否则网络会断开其中一台。

??? question "应该用哪个频率？"
    使用你所在国家频率规划中允许热点使用的频率，避开中继台的输入频率和卫星频段。拿不准时，请咨询本国的业余无线电协会。

??? question "电池能用多久？"
    取决于电池和使用情况。`balanced` 配置（默认）和较低的屏幕亮度有助于省电；参见[电源和电池](power.md)。

??? question "可以销售装有此固件的热点吗？"
    未经 PD2EMC 和 PD8JO 书面同意不可以：许可证限定为非商业用途。参见[致谢与许可证](credits.md)。

仍然没有解决？参见[故障排除](troubleshooting.md)和[诊断](diagnostics.md)，然后到
[Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) 提问。
