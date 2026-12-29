# 更新

热点可以从本项目的[发布页面](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
自行更新：不需要电脑，也不需要下载文件，只要它的 Wi-Fi 能上网。

## 通道：稳定版和 beta 版 {#channels-stable-and-beta}

| 通道 | 内容 | 版本号示例 |
|---|---|---|
| **稳定版**（默认） | 经过更多人实际通联测试的版本。推荐所有人使用。 | `v2026.12.08.2` |
| **beta** | 包含最新改动的测试版本，在成为稳定版之前发布。比它更新的稳定版也会出现在这里。 | `v2026.12.09.1-beta` |

通道只决定热点把哪个版本作为*更新*提供给你。无论在哪个通道，你都可以手动安装列表中的任何版本。

切换通道可以用旋钮（更新页面的第一行）、网页（*更新通道*）或控制台（`update channel beta`）。beta 版固件会自动使用 beta 通道。

!!! tip "在 beta 版中发现问题？"
    请提交 [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)，写明版本（例如 *v2026.12.09.1-beta*）和发生的情况。退回稳定版只需要一分钟（见下文）。

## 用旋钮更新

菜单 → **固件更新**（Firmware update）。页面显示：

- 热点上的版本和状态（*已是最新*（Up to date）、*有可用更新：vX*（Update available: vX）……）；
- 第一行是**通道：稳定版 / beta**（Channel: Stable / Beta），按下即可切换；
- GitHub 上适用于这块开发板的版本，最新的在前，每个版本都标有*稳定版*（stable）或 *beta*，以及*已安装*（installed）、*最新*（newest）或发布日期。

转到某个版本并按下：提示变为*再按一次安装 vX*（PUSH AGAIN TO INSTALL vX）。再按一次。热点会重启，启动后立即下载该版本（大约一分钟，*请勿断电*），然后再次重启并运行新版本。

有更新可用时，菜单项本身会显示*固件更新：vX 已就绪*（Firmware update: vX ready）。

## 退回到较早的版本（回滚） {#rollback}

在同一个列表中选择较早的版本（旋钮、网页或 `update install <version>`）。它的安装过程与更新完全一样。设置会保留。

!!! note "v2026.12.08.2 之前的版本"
    这些版本没有通道，也没有版本列表。如果退回到其中一个，它自带的更新功能会把你带到最新的**稳定版**；要安装 beta 版或其他版本，请使用[网页安装器](web-installer.md)，不要擦除。

## 用网页更新

*菜单 → 系统 → 固件*。**ESP32 固件**卡片显示当前版本、**更新通道**选择框和该通道的最新版本（*立即检查*会重新查询 GitHub）。*安装更新并重启*会安装它。**选择版本（回滚）**列出所有版本，每个版本都有*安装*按钮。页面会跟踪进度，并在热点恢复后重新加载。

*其他更新选项*保留了原来的方式：上传 `.bin` 文件、安装原版
PD2EMC 和 PD8JO 固件，或者（ETH-Elite）安装出厂镜像。

## 用控制台更新

```text
update                    # state: this build, channel, newest of the channel
update check              # ask GitHub now
update list               # every version for this board, stable and beta
update channel stable     # or: update channel beta
update install            # the newest version of the channel
update install v2026.12.07.4   # exactly this version (newer or older)
```

## 用浏览器更新

[网页安装器](web-installer.md)有一个**版本**选择框：最新稳定版（推荐）、最新 beta 版、较早的版本和开发版。如果想保留设置，就不要擦除。

## 我用的是哪个版本？ {#which-version-do-i-have}

版本号（例如 *v2026.12.08.2*）会在每次热点启动时以大号字体显示，也显示在旋钮菜单的左下角、*菜单 → 致谢*（Menu → Credits）、每个网页的页脚，以及串口控制台
`version` 命令的输出中。报告问题时请注明版本号。

## 更新过程与安全性

- **先重启。** HTTPS 需要一块连续的内部内存，而运行了几个小时的热点已经没有这样的内存（这就是 *Download failed (HTTP -5)* 错误的原因）。因此热点会保存请求，重启，并在启动后立即下载，赶在 DMR 网络和调制解调器占用这块内存之前。然后再重启进入新版本。
- 固件写入**另一个**应用程序分区；在新固件完整写入并通过校验之前，正在运行的固件不受影响。下载失败或中断不会改变任何东西：热点会以原来的版本正常启动，并显示原因。再试一次即可。
- 为其他开发板构建的文件会在写入之前被拒绝（*Wrong firmware*）。
- 设置（Wi-Fi、呼号、网络、收藏）会保留。
- 用你自己的源代码构建的版本显示为 `dev`，并把所有发布版本都视为更新的版本。

!!! warning "与出厂固件双启动"
    如果你把卖家的固件保留在第一个分区，并从第二个分区运行这个固件（[安装 → 双启动](install.md#3-keep-the-factory-firmware-dual-boot)），更新会写入第一个分区，并**覆盖出厂固件**。请保留完整备份（`read_flash 0 ALL`）：有了它，随时可以写回出厂固件，也可以通过[网页安装器](web-installer.md)恢复。

## 版本号

`vYEAR.MONTH.DAY.N`：发布日期，以及当天的发布序号。beta 版会加上 `-beta`
（第二个 beta 版为 `-beta.2`）。同一版本号不带 `-beta` 的比 beta 版更新，表示该 beta 版已成为稳定版。发布通过推送标签完成；CI 会构建两种开发板的固件，把 beta 版作为预发布版本发布，并刷新安装器的版本列表。

## 其他方式

- **浏览器安装器：**重新安装并选择*不*擦除，设置会保留。
- **发布文件：**`esptool write_flash 0x10000 <board>-app.bin`。
