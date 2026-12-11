---
description: "DMR、C4FM、D-Star、P25、NXDN、M17 の無線機を ESP32 MMDVM Hotspot CE で使うためのコードプラグと設定の例: qdmr の YAML、OpenGD77 CPS の CSV、設定表。"
---

# すぐに使えるコードプラグ

!!! warning "例です: 無線機に書き込む前に確認してください"
    これらのファイルは出発点で、完成したコードプラグではありません。書き込みソフトで開き、すべての値（周波数、
    カラーコード、あなたの ID）を確認してから無線機に書き込んでください。いま無線機に入っているコードプラグの
    バックアップも取っておいてください。

どのファイルもホットスポットの **工場出荷時の初期値** を使っています: **434.000 MHz** シンプレックス、
**カラーコード 1**、**タイムスロット 2**。ホットスポットのセットアップで周波数やカラーコードを変えた場合は、
ファイルでも変えてください（ノブメニュー → *無線機の設定* に無線機に必要な値が表示されます）。仮の値
**1234567**（DMR ID）と **N0CALL**（コールサイン）は、あなたのものに置き換えてください。

## DMR { #dmr }

DMR のファイルには、どれも同じチャンネルが入っています。すべてホットスポットの周波数、TS2、カラーコード 1 です:

| チャンネル | 送信コンタクト | 用途 |
|---|---|---|
| HS TG91 World | TG 91、グループ呼出 | BrandMeister の全世界 |
| HS TG724 Brazil | TG 724、グループ呼出 | BrandMeister のブラジル（あなたの国の TG に置き換えてください） |
| HS TG9 Local | TG 9、グループ呼出 | ローカル: ホットスポットの中にとどまります |
| HS XLX TG6 | TG 6、グループ呼出 | DMR ネットワークとしての [XLX リフレクター](dmr.md#xlx) |
| HS Parrot 9990 | 9990、個別呼出 | BrandMeister の Parrot: 話した内容を再生します |
| HS Unlink 4000 | 4000、個別呼出 | ダイナミックトークグループを解除します |

受信グループリスト *Hotspot RX* には TG 9、91、724、6 が入っているので、どのチャンネルでもすべてが聞こえます。
すべてのチャンネルはいちばん低い出力レベルです: 無線機はホットスポットのすぐそばにあります。

トークグループごとにチャンネルを作る必要はありません: ホットスポットはノブメニューからどのトークグループでも
接続できるので（[トークグループ](../talkgroups.md)を参照）、1 つのチャンネルで話せます。

### qdmr（AnyTone、TYT、Retevis、Radioddity、OpenGD77 など） { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) は Linux、Windows、macOS 用の無料の書き込みソフトで、1 つのコードプラグ
形式を多くの無線機に書き込めます: AnyTone AT-D878UV、AT-D868UVE、AT-D578UV、AT-D168UV、TYT MD-UV380 /
MD-UV390、MD-390、MD-2017、Retevis RT3S / RT8 / RT82、Radioddity GD-77、GD-73、Baofeng RD-5R と DM-32UV、
BTECH DMR-6x2、そして OpenGD77 や OpenUV380 ファームウェアの無線機（完全な一覧は qdmr の README にあります）。

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. qdmr を開き、*File → Open* でファイルを選びます。
2. *Radio IDs* で、`1234567` / `N0CALL` をあなたの DMR ID とコールサインに変えます。
3. 6 つのチャンネルの周波数とカラーコードを確認します。
4. *Device → Write codeplug*: qdmr が無線機を検出し、ファイルにない無線機固有の設定を加えます。

このファイルは qdmr のマニュアル（コードプラグ形式、形式のバージョン 0.14.0）とその例のファイルで確認しました。
制限のある無線機（チャンネル名の長さ、ゾーンの数）は、書き込むときに qdmr が処理します。

### OpenGD77 CPS（CSV） { #opengd77 }

OpenGD77 CPS は、コードプラグを 4 つの CSV ファイルとして読み込み、書き出します。これらのファイルは CPS が読む列に
従っています（`Channels.csv`、`Contacts.csv`、`TG_Lists.csv`、`Zones.csv`）:

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
（4 つのファイルを 1 つの zip に）、または 1 つずつ:
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv)、
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv)、
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv)、
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv)。

1. OpenGD77 CPS で無線機からコードプラグを読み出して保存します（あなたのバックアップです）。
2. 4 つのファイルを空のフォルダーに展開します。
3. CPS の CSV メニューを使います。**Import** はすべてのチャンネル、コンタクト、TG リスト、ゾーンをフォルダーの
   ものに置き換えます。**Append** は今あるものに追加します。メニューの表記は CPS のバージョンによって違います:
   *CSV* を探してください。
4. あなたの DMR ID とコールサインは、CSV ファイルではなく CPS の全般設定にあります。
5. コードプラグを無線機に書き込みます。

### AnyTone CPS と TYT CPS

AnyTone と TYT の書き込みソフトの CSV の形式は、CPS のバージョンや無線機の機種によって変わり、どこでも読み込める
1 つの形式を確認できなかったため、ここにはそれらの CSV はありません。qdmr を使うか（AnyTone と TYT の無線機に直接
書き込めます）、上の表から 6 つのチャンネルを手で入力してください: 数分で終わります。各無線機の手順は
[DMR のページ](dmr.md#setting-up-the-radio)にあります。

## C4FM、D-Star、P25、NXDN、M17 { #other-modes }

これらの無線機は、ふつう無線機本体で設定するか、書き込みソフトに私たちが確認できる読み込み形式がありません。
次の値でチャンネルを 1 つ設定してください:

| モード | 周波数 | 無線機のモード | アクセスコード | ほかの項目 |
|---|---|---|---|---|
| C4FM | 434.000 MHz シンプレックス | DN（デジタルナロー） | DG-ID 00（TX と RX） | なし。Wires-X は使いません。[C4FM](c4fm.md#setting-up-the-radio) を参照 |
| D-STAR | 434.000 MHz シンプレックス（デュプレックスオフ） | DV、DR モード | なし | MY = あなたのコールサイン、RPT1 = `CALL   B`、RPT2 = `CALL   G`、UR = `CQCQCQ`。[D-Star](dstar.md#setting-up-the-radio) を参照 |
| P25 | 434.000 MHz シンプレックス | P25 コンベンショナル（フェーズ 1） | NAC 293 | トークグループ = P25 リフレクターの番号、ユニット ID = あなたの DMR ID。[P25](p25.md#setting-up-the-radio) を参照 |
| NXDN | 434.000 MHz シンプレックス | NXDN 4800（6.25 kHz）コンベンショナル | RAN 1 | NXDN リフレクターの番号へのグループ呼出、あなたの NXDN ID。[NXDN](nxdn.md#setting-up-the-radio) を参照 |
| M17 | 434.000 MHz シンプレックス | M17 | CAN 0 | 送信元 = あなたのコールサイン、宛先 `ALL`。[M17](m17.md#setting-up-the-radio) を参照 |

`CALL` はホットスポットのコールサインを表し、モジュール文字が 8 文字目になるようにスペースで埋めます。

## 間違いを見つけたら

ファイルがソフトウェアに読み込めなかったときや、無線機にほかの設定が必要だったときは、無線機の機種とソフトウェアの
バージョンを添えて[ヘルプ](../help.md)から教えてください。修正は歓迎です。
