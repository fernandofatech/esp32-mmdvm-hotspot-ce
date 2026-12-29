---
description: "将 DMR、C4FM、D-Star、P25、NXDN 或 M17 电台与 ESP32 MMDVM Hotspot CE 搭配使用的示例写频文件和设置：qdmr YAML、OpenGD77 CPS CSV 和设置表。"
---

# 现成的写频文件 (codeplug)

!!! warning "仅为示例：写入电台前请检查"
    这些文件只是起点，不是完成品。请在写频软件中打开它们，检查每一个值（频率、色码、你的 ID），然后才写入电台。请先备份电台中现有的写频文件。

所有文件都使用热点的**出厂默认值**：**434.000 MHz** 单工、**色码 1**、**时隙 2**。如果你在热点设置中改过频率或色码，文件中也要相应修改（旋钮菜单 → *电台设置 (Radio setup)* 会显示电台需要的值）。请把占位内容 **1234567**（DMR ID）和 **N0CALL**（呼号）换成你自己的。

## DMR { #dmr }

所有 DMR 文件都包含相同的信道，全部使用热点频率、TS2、色码 1：

| 信道 | 发射联系人 | 用途 |
|---|---|---|
| HS TG91 World | TG 91，组呼 | BrandMeister 全球 |
| HS TG724 Brazil | TG 724，组呼 | BrandMeister 巴西（请换成你所在国家的 TG） |
| HS TG9 Local | TG 9，组呼 | 本地：只停留在热点上 |
| HS XLX TG6 | TG 6，组呼 | 以 [XLX 反射器](dmr.md#xlx)作为 DMR 网络 |
| HS Parrot 9990 | 9990，私人呼叫 | BrandMeister 回声测试 (Parrot)：回放你说的话 |
| HS Unlink 4000 | 4000，私人呼叫 | 断开动态通话组 |

接收组列表 *Hotspot RX* 包含 TG 9、91、724 和 6，所以在任何一个信道上都能听到它们。所有信道都使用最低功率档：电台就在热点旁边。

不必为每个通话组建一个信道：热点可以从旋钮菜单为你连接任意通话组（见[通话组](../talkgroups.md)），你只用一个信道通话即可。

### qdmr（AnyTone、TYT、Retevis、Radioddity、OpenGD77 等） { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) 是一款适用于 Linux、Windows 和 macOS 的免费写频程序，用同一种写频文件格式支持许多电台：AnyTone AT-D878UV、AT-D868UVE、AT-D578UV、AT-D168UV，TYT MD-UV380 / MD-UV390、MD-390、MD-2017，Retevis RT3S / RT8 / RT82，Radioddity GD-77、GD-73，Baofeng RD-5R 和 DM-32UV，BTECH DMR-6x2，以及使用 OpenGD77 或 OpenUV380 固件的电台（完整列表见 qdmr 的 README）。

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. 打开 qdmr，*File → Open*，选择该文件。
2. 在 *Radio IDs* 中，把 `1234567` / `N0CALL` 改成你的 DMR ID 和呼号。
3. 检查六个信道的频率和色码。
4. *Device → Write codeplug*：qdmr 会检测电台，并补上文件中没有的该电台专用设置。

该文件已对照 qdmr 手册（写频文件格式，格式版本 0.14.0）及其示例文件检查过。电台的各种限制（信道名长度、区域数量）由 qdmr 在写入时处理。

### OpenGD77 CPS (CSV) { #opengd77 }

OpenGD77 CPS 以四个 CSV 文件导入和导出写频数据。这些文件采用 CPS 所读取的列（`Channels.csv`、`Contacts.csv`、`TG_Lists.csv`、`Zones.csv`）：

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)（四个文件打包成一个 zip），或逐个下载：[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv)、[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv)、[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv)、[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv)。

1. 在 OpenGD77 CPS 中从电台读取写频数据并保存（这是你的备份）。
2. 把四个文件解压到一个空文件夹。
3. 使用 CPS 的 CSV 菜单。**Import**（导入）会用文件夹中的内容替换所有信道、联系人、TG 列表和区域；**Append**（追加）则把它们加到现有内容中。菜单用词因 CPS 版本而异：请查找 *CSV*。
4. 你的 DMR ID 和呼号在 CPS 的常规设置中，不在 CSV 文件里。
5. 将写频数据写入电台。

### AnyTone CPS 和 TYT CPS

AnyTone 和 TYT 写频软件的 CSV 格式会随 CPS 版本和电台型号变化，我们无法确认有哪种格式能在所有版本中导入，所以这里没有提供它们的 CSV。请使用 qdmr（可直接写入 AnyTone 和 TYT 电台），或按上面的表格手动输入六个信道：只需几分钟。各电台的分步说明见 [DMR 页面](dmr.md#setting-up-the-radio)。

## C4FM、D-Star、P25、NXDN 和 M17 { #other-modes }

这些电台通常直接在机身上设置，或者其写频软件没有我们能够验证的导入格式。请用以下值设置一个信道：

| 模式 | 频率 | 电台上的模式 | 接入码 | 其他字段 |
|---|---|---|---|---|
| C4FM | 434.000 MHz 单工 | DN（数字窄带） | DG-ID 00（TX 和 RX） | 无；不使用 Wires-X。见 [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434.000 MHz 单工（关闭双工） | DV，DR 模式 | 无 | MY = 你的呼号，RPT1 = `CALL   B`，RPT2 = `CALL   G`，UR = `CQCQCQ`。见 [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434.000 MHz 单工 | P25 常规（第 1 阶段） | NAC 293 | 通话组 = P25 反射器编号，设备 ID (unit ID) = 你的 DMR ID。见 [P25](p25.md#setting-up-the-radio) |
| NXDN | 434.000 MHz 单工 | NXDN 4800 (6.25 kHz) 常规 | RAN 1 | 组呼到 NXDN 反射器编号，使用你的 NXDN ID。见 [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434.000 MHz 单工 | M17 | CAN 0 | 源 = 你的呼号，目的地 `ALL`。见 [M17](m17.md#setting-up-the-radio) |

`CALL` 代表热点呼号，用空格补齐，使模块字母位于第 8 个字符。

## 发现错误了吗？

如果某个文件无法导入你的软件，或某款电台需要其他设置，请到[帮助](../help.md)告诉我们电台型号和软件版本。欢迎指正。
