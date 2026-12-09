---
description: "CE Lite：コミュニティでいちばん安い DMR ホットスポット。完成品モジュール 3 つ（ESP32-S3 DevKit、MMDVM_HS モデム、1.9\" SPI 画面）を、リード部品だけのシンプルな 98 x 74 mm 基板にまとめ、3D プリントのケースで机の上に立てて使います。約 24〜45 US$。"
image: assets/og/lite-en.jpg
---

# CE Lite：いちばん安いホットスポット

**CE Lite** は、このコミュニティのホットスポットでいちばん安い構成です。[CE Pocket](pocket.md) のように
工場がすべてはんだ付けする 1 枚の基板ではなく、**完成品モジュール 3 つ**をシンプルな基板にまとめます。
部品はリード部品だけなので、普通のはんだごてで組み立てられます。3D プリントのケースに入れて机の上に立て、
画面とノブを手前に、アンテナを上に向けて使います。

![ケースに入れて机に立てた CE Lite、アンテナは上向き](../assets/lite/hero.jpg)

!!! warning "設計のみ：基板はまだ 1 枚も製造されていません"
    基板は自動チェック（DRC と ERC、エラーなし）を通り、ファームウェアもビルドできます
    （`ce-lite`）。しかし**まだ誰も組み立てておらず**、SPI 画面も実機では動かしていません。
    少量を発注して 1 台組み立て、結果を
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) で報告してください。

## 動画

約 2 分、PU2TQF のナレーション：基板に何が載っているか、費用、組み立て方。

<video controls preload="none" poster="../../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/lite-en.mp4"></video>

ナレーションは英語です。

## 内容

| ケースに入れた状態 | 横から |
|---|---|
| ![正面](../assets/lite/caixa-frente.jpg) | ![横から、後ろに 15 度傾いた状態](../assets/lite/caixa-lado.jpg) |
| ![背面：通気口とケーブル溝](../assets/lite/caixa-tras.jpg) | ![開いたケース：前面、基板、スタンド](../assets/lite/caixa-explodida.jpg) |

| 組み立てた基板 | モジュール |
|---|---|
| ![3 つのモジュールを載せた基板](../assets/lite/placa-hero.jpg) | ![ソケットから外したモジュール](../assets/lite/explodida.jpg) |
| ![上から見た図](../assets/lite/frente.jpg) | ![基板の裏面](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8**（または同じ 2 x 22 ピン配置のクローン）：ホットスポット本体で、
  Wi-Fi、ネットワーク、Web ダッシュボードを担当します。USB は下側。
- **MMDVM_HS シンプレックスモデム**（Raspberry Pi Zero サイズ）：市販のホットスポットと同じもので、
  アンテナは上側。
- **1.9" IPS 画面、170 x 320**、8 ピン SPI モジュール。T-Display-S3 と同じパネルなので、
  ファームウェアのどの画面も同じように表示されます。
- 回して押せる EC11 **ノブ**、**NEXT** ボタン、状態表示の **LED**。
- **USB** 給電：バッテリーはありません。
- **98 x 74 mm** の 2 層基板で、10 x 10 cm 以下（基板メーカーでいちばん安いサイズ）。
  **リード部品のみ**：工場での実装は不要です。

## 費用

**ホットスポット 1 台あたり約 24〜45 US$**。ほとんどはモデムと DevKit の代金で、ケースに約 5 US$
かかります。モジュールは価格が毎週変わるショップから買うことになるので、購入前に確認してください。
小さな部品の LCSC 番号も含めた完全な表は
[基板の README](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost) にあります。

| 部品 | 数量 | 目安 (US$) |
|---|---|---|
| 98 x 74 mm 基板、2 層（5 枚単位） | 1 | 0.40 + 送料 |
| ESP32-S3-DevKitC-1 N16R8 またはクローン | 1 | 4.50〜13 |
| MMDVM_HS シンプレックスモデム、Pi Zero サイズ | 1 | 15〜25 |
| 1.9" IPS ST7789 170x320 SPI 画面、8 ピン | 1 | 3〜5 |
| ピンヘッダ：メス 1x22 を 2 本、オス 2x20 を 1 本、メス 1x8 を 1 本 | | 0.60 |
| プッシュ付き EC11 エンコーダ、20 mm 軸、ノブキャップ | 1 | 0.50〜2.30 |
| 6 x 6 mm タクトスイッチ（高さ 5 mm）、3 mm LED、1k 抵抗、100 µF、100 nF | | 0.15 |
| **ケース：** SMA L 型アダプタ、オス-メス | 1 | 1 |
| **ケース：** L 型（90°）プラグの USB-C ケーブル | 1 | 2 |
| **ケース：** M3 x 16 タッピングねじ 3 本と PETG 約 70 g | | 1.60 |

## 接続

| 信号 | DevKit GPIO | 接続先 |
|---|---|---|
| ESP32 UART TX / RX | 17 / 18 | モデム 8 / 10 番ピン |
| モデム BOOT0 / RESET | 16 / 15 | モデム 38 / 40 番ピン |
| 画面 SCL / SDA | 12 / 11 | 画面 |
| 画面 CS / DC / RES / BLK | 10 / 9 / 14 / 13 | 画面 |
| ノブ A / B | 4 / 5 | EC11 |
| ノブのプッシュ | 0 (BOOT) | EC11 |
| NEXT ボタン | 6 | SW2 |
| 状態 LED | 7 | D1（R1 経由） |

!!! tip "はんだ付けの前に画面のピン順を確認"
    1.9" SPI モジュールの多くは `GND VCC SCL SDA RES DC CS BLK` の順ですが、ピンを入れ替えている
    販売店もあります。違う場合は短いジャンパ線で配線してください。

## 1. 基板を発注する

[`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
を [JLCPCB](https://jlcpcb.com) か [PCBWay](https://www.pcbway.com) にアップロードします：**2 層、1.6 mm**、色は自由、
HASL 仕上げ、5 枚。**実装なし**：SMD 部品はありません。回路図と組立図は
[`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab) にあります。

## 2. はんだ付け

![基板、表面](../assets/lite/placa-top.png)

1. 背の低い部品から：R1、C2、NEXT ボタン。
2. DevKit 用の 1x22 メスヘッダ 2 本、モデム用の 2x20 オスヘッダ、画面用の 1x8 メスヘッダ、
   C1（長い足が `+`）、ノブ。
3. **LED**：ケースを使う場合は**足を長いまま**にし、LED の先端が基板から約 15 mm の高さになるように
   します。前面の小さな穴から見えるようにするためです。
4. DevKit を USB が下端に来る向きで、モデムを SMA が上に来る向きで、画面を表を上にして
   差し込みます。

## 3. ケースを印刷する

4 パーツ、**サポートなし**。
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa) にあります：

| ファイル | パーツ | 印刷の向き |
|---|---|---|
| `frente.stl` | 前面：画面の窓、ノブ、NEXT、LED、アンテナの開口部 | 表を下に |
| `fundo.stl` | 背面：基板の受け、ねじ穴、通気口 | 背中を下に |
| `pe.stl` | スタンド：15° 傾いた受け台、ケーブル溝 | 底面を下に |
| `botao.stl` | NEXT ボタンのプランジャ | 頭を下に |

PETG または ASA、積層 0.2 mm、壁 3 層、インフィル 20%。閉じたケースは 105 x 82.5 x 25 mm です。

## 4. 組み立てる

1. モジュールを載せた基板を、背面パーツの受けに置きます。
2. NEXT のプランジャを前面パーツの穴に内側から入れ、基板の上から前面を閉じます。
   **M3 x 16** ねじ 3 本を背面から入れ、基板を通して前面の柱に留めます。前面のパッドが
   モデムをヘッダに押さえます。
3. ノブキャップをエンコーダの軸にはめます。
4. 上の角の開口部から、**SMA L 型アダプタ**をモデムの SMA にねじ込み、
   上向きに回してアンテナを取り付けます。アンテナなしで送信しないでください。
5. **L 型プラグ**の USB-C ケーブルを DevKit の **USB** と書かれたポート（下側）に挿し、ケースを
   スタンドに載せ、ケーブルを溝に通して後ろへ出します。

## 5. ファームウェアをインストールする

1. Chrome か Edge で [Web インストーラ](web-installer.md) を開き、**Community Edition** と
   **CE Lite (DevKit + SPI TFT)** ボードを選んで **Connect and install** をクリックします。
2. ホットスポットが自分の Wi-Fi ネットワークを立ち上げます。それに接続し、[初期設定](setup.md) を終えます。
3. モデムにファームウェアが入っていない、または古い場合は、Web ページの
   **System > Firmware > MMDVM Modem Firmware** からモデムのファームウェアを書き込みます。
4. 表示が上下逆さまなら、[シリアルコンソール](console.md) で `set flip 1` と入力します。

## テストリスト

写真付きで issue に報告してください：

- [ ] 電源を入れる前に、**3V3** と **GND** の間がショートしていないこと。
- [ ] Web インストーラで書き込みができ、画面に表示が出ること（SPI 画面が新しい部分です）。
- [ ] ノブ：回すと画面が切り替わり、押すとメニューが開くこと。NEXT と LED が動作すること。
- [ ] モデムが検出され、無線機がホットスポットと通信できること。
- [ ] ケースに入れた状態：窓から画面全体が見え、ノブと NEXT がこすれず、LED が
      見えること。
- [ ] L 型アダプタに付けたアンテナがしっかり固定され、USB ケーブルがスタンドの溝に収まること。

## ライセンス

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt)。アマチュア無線のコミュニティが、Gustavo（PU4BLA）を
偲んで作りました。ファイル、それを生成するスクリプト、詳しいノートは
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite) にあります。
