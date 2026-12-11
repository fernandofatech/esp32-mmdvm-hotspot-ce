---
description: "ESP32 MMDVM Hotspot CE の DMR: モードの歴史、対応する無線機とネットワーク、ホットスポットが対応すること、そしてホットスポットと AnyTone、TYT、Retevis、OpenGD77 無線機の設定手順。"
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-ja.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">クイック設定</p>
<div class="ce-quick__item"><span>周波数</span><strong>434.000 MHz</strong><small>シンプレックス、ホットスポットの初期値</small></div>
<div class="ce-quick__item"><span>無線のアクセス</span><strong>CC 1 · TS2</strong><small>カラーコード 1、タイムスロット 2</small></div>
<div class="ce-quick__item"><span>あなたの ID</span><strong>DMR ID</strong><small>RadioID で取得</small></div>
<div class="ce-quick__item"><span>話す先</span><strong>TG 91</strong><small>ワールドワイド。テストは Parrot 9990</small></div>
</div>

## DMR とは { #what-it-is }

DMR（Digital Mobile Radio）は、ETSI（欧州電気通信標準化機構）のオープンなデジタル無線規格です。12.5 kHz の
チャンネルを **2 つのタイムスロット** に分けるので、1 台のレピーターで 2 つの通話を同時に運べます。音声コーデックは
DVSI の **AMBE+2** を使います。

**歴史。** ETSI は最初の DMR 規格 TS 102 361 を 2005 年 4 月に、業務用無線向けに公開しました。アマチュア無線家は
2010 年ごろから、DMR-MARC ネットワークを中心に、業務用に作られたレピーターで使い始めました。その後安価なハンディ機が
登場し、2015 年 11 月には **BrandMeister** が始まりました: アマチュア無線家のために作られた、世界中のマスターの
ネットワークです。このホットスポットのようなホットスポットは、Jonathan Naylor G4KLX の MMDVM プロトコルとソフトウェアを
使っており、このファームウェアもそれに従っています。

## 互換性 { #compatibility }

**無線機。** ほとんどの DMR 無線機がシンプレックスのホットスポットで使えます: 同じ周波数で、カラーコードと
タイムスロット 2 を使って送受信できれば十分です。

| 無線機のシリーズ | 例 | 備考 |
|---|---|---|
| AnyTone | AT-D878UV、AT-D878UVII、AT-D578UV、AT-D168UV、AT-D868UVE | メーカー純正 CPS または [qdmr](https://dm3mat.de/software/qdmr) |
| TYT と Retevis | MD-380、MD-390、MD-UV380、MD-UV390、MD-2017、Retevis RT3S、RT8、RT82 | メーカー純正 CPS または qdmr。MD-UV380 シリーズは OpenGD77 も動かせます |
| Radioddity と Baofeng | GD-77、GD-73、RD-5R、DM-1801、DM-32UV | メーカー純正 CPS または qdmr |
| オープンファームウェア | OpenGD77 と、その RD-5R、DM-1801、MD-UV380、DM-1701 向けの版 | 専用の CPS を持つフリーのファームウェア（[OpenGD77](https://www.opengd77.com/)）。qdmr でも書き込めます |
| 業務用 DMR 無線機 | Motorola、Hytera など | ホットスポットの周波数、カラーコード、TS2 のチャンネルが必要。メーカーのソフトウェアで書き込みます |

**ネットワーク。** ホットスポットは Homebrew（MMDVM）プロトコルを話すので、BrandMeister、TGIF、FreeDMR、
ADN Systems、DMR+（IPSC2）、SystemX などの Homebrew マスターにログインでき、**XLX リフレクター** を DMR
ネットワークとして使うこともできます。サーバー、ポート、パスワード: [ネットワーク](../networks.md)。

**このホットスポットが DMR でできること**

| 機能 | 対応 |
|---|---|
| トークグループへのグループ呼出（双方向） | はい |
| 個別呼出（たとえば 9990 Parrot、4000 で切断） | はい |
| ホットスポットからトークグループを接続（ノブ、Web、コンソール）、無線機の書き込み不要 | はい（[トークグループ](../talkgroups.md)） |
| 個別呼出モード（無線機からの通話を 1 局へ送る） | はい |
| XLX リフレクターをネットワークとして使う、モジュール A〜Z | はい（[下記](#xlx)） |
| BrandMeister と TGIF のスタティックトークグループ（API キー） | はい（[BrandMeister マネージャー](../talkgroups.md#bm-manager)） |
| 無線機からの個別呼出によるリモート操作 | はい、初期値はオフ（[リモート操作](../talkgroups.md#remote-commands)） |
| 画面に Talker Alias を表示 | はい、ネットワークから受信したもの |
| タイムスロット | シンプレックスのホットスポットでは **TS2**（*無線機の設定* ページに使うスロットが表示されます） |
| DMR SMS、GPS / 位置情報など無線機からのデータ | **はい**（双方向）: BrandMeister の SMS と APRS への GPS（[方法](../talkgroups.md#sms-gps)） |
| レイトエントリー（通話の途中から受信した無線機） | 画面には表示しますが、ネットワークには送りません: 通話は正常な音声ヘッダーの後にだけ送られます |

## ホットスポットで使う { #using-it-on-the-hotspot }

最初のセットアップ（コールサイン、DMR ID、ネットワーク、パスワード、周波数、カラーコード）は
[最初のセットアップ](../setup.md)にあります。その後:

**モードを選ぶ**

* 画面: ノブを押す → *モード: ...* → *DMR*。
* Web ページ: ダッシュボードの *アクティブモード* の選択。
* コンソール: `mode dmr`。

**無線機に必要な値を確認する。** ノブを押す → *無線機の設定*。このページに周波数、カラーコード、タイムスロット（2）、
トークグループ、あなたの ID が表示されます: 無線機にはこの値をそのまま書き込んでください。

**トークグループを選ぶ**

* 無線機から: トークグループで送信します。ネットワークがそれを接続します（ダイナミックトークグループ）。
* 画面: ノブを押す → *トークグループ* → *お気に入り*、*BrandMeister 全TG*、*TG番号を入力* または *個別呼出*。
  回して押すと接続します。
* Web ページ: *モード → DMRモード → トークグループ*: お気に入りの横の *リンク*、または番号を入力します。
* コンソール: `tg 91`。`unlink` でダイナミックトークグループを解除、`fav add 724 Brazil` でお気に入りに保存します。

すべてを解除するには: ノブを押す → *TGを切断 (4000)*、Web のボタン *トークグループを切断(4000)*、または無線機から
4000 への個別呼出。

### マスターの代わりに XLX リフレクター { #xlx }

Web ページ: *DMRモード → DMRネットワーク → サーバー → XLXリフレクター*、番号とモジュールを選び、*今すぐ接続（再起動なし）*。
画面: ノブを押す → *トークグループ* → *XLXリフレクター*、*XLX番号を入力*、*モジュール*、*切断*。コンソール:
`xlx link 950 D`、`xlx module E`、`xlx off`。無線機では **TG 6**、TS2 で話します。
詳しくは: [XLX リフレクター](../networks.md#xlx)。

## 無線機の設定 { #setting-up-the-radio }

ホットスポットの初期値での **設定例**（周波数とカラーコードを変えた場合は置き換えてください）:

| 項目 | 設定値 |
|---|---|
| チャンネルの種類 | デジタル（DMR） |
| RX 周波数 | 434.000 MHz |
| TX 周波数 | 434.000 MHz（シンプレックス、オフセットなし） |
| カラーコード | 1 |
| タイムスロット | 2 |
| TX コンタクト | TG 91、グループ呼出 |
| 受信グループリスト | TG 9、TG 91、TG 724（あなたの国）、XLX を使うなら TG 6 |
| 無線機 ID | [RadioID](https://www.radioid.net/) で取得したあなたの DMR ID とコールサイン |
| 出力 | いちばん低いレベル |
| 追加のコンタクト | 9990 個別呼出（Parrot）、4000 個別呼出（切断） |

ESSID を設定すると、ホットスポットはあなたの DMR ID に 2 桁を足したもの（たとえば `123456701`）でログインします。
無線機はそのままの 7 桁の ID を使います。

### AnyTone AT-D878UV、AT-D578UV、AT-D168UV

AnyTone CPS で:

1. *Digital Contact List*（*Talk Groups*）: TG 91、9、724 をグループ呼出として、9990 と 4000 を個別呼出として
   追加します。
2. *Receive Group List*: TG 9、91、724 を入れたリストを作ります。
3. *Channel*: 新しいチャンネルを作り、*Channel Type* = D-Digital、*Receive Frequency* と *Transmit
   Frequency* = 434.00000、*Color Code* = 1、*Slot* = 2、*Contact* = TG 91、*Receive Group List* = 上の
   リスト、*Radio ID* = あなたの ID、*Transmit Power* = Low にします。
4. *Zone*: チャンネルをゾーンに入れ、コードプラグを書き込みます。

メニューと項目の名前は CPS のバージョンや機種によって少し違います。qdmr でも、私たちの
[すぐに使えるコードプラグ](codeplugs.md#qdmr)から同じチャンネルを書き込めます。

### TYT MD-380 / MD-UV380 と Retevis RT3S

TYT CPS で: *Digital Contacts* にコンタクトを追加し、*Digital RX Group List* を作り、次に *Channel Mode* =
Digital、RX と TX は同じ周波数、*Color Code* = 1、*Repeater Slot* = 2、*Contact Name* = TG 91、そして
グループリストを設定したチャンネルを作ります。表記は CPS のバージョンによって違います。*slot*、*color code*、
*group list* を探してください。qdmr もこれらの無線機に対応しています。

### OpenGD77 を入れた Radioddity GD-77（または任意の無線機）

[すぐに使えるコードプラグ](codeplugs.md#opengd77)の CSV ファイルを OpenGD77 CPS で読み込むか、無線機本体で:
434.000 MHz に新しいチャンネルを作り、*Colour Code* 1、*Timeslot* 2、TG 91 のコンタクトを設定します。OpenGD77
では無線機自身のメニューからトークグループを変えることもできます。このホットスポットなら、無線機は 1 つの
チャンネルのままにして、ノブからトークグループを接続することもできます。

### 試してみる

1. チャンネルを選び、TG 91 で 2 秒間送信します。ホットスポットの画面にあなたのコールサイン、*TG 91*、RX が
   表示され、ネットワークが TG 91 を接続します。
2. *HS Parrot 9990* を選んで少し話します: BrandMeister がそれを再生して返します。
3. 応答がない場合は? まずカラーコードとタイムスロットを確認し、画面のビットエラー率が高ければノブメニューの
   *周波数校正*（[画面](../screens.md#calibrate)）を行ってください。

## すぐに使えるコードプラグ { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml): qdmr 用。AnyTone、TYT、
  Retevis、Radioddity、Baofeng DMR、OpenGD77 の無線機向け。
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip): OpenGD77 CPS の
  CSV インポート用。

中身と読み込み方: [すぐに使えるコードプラグ](codeplugs.md#dmr)。これらは例です: 無線機に書き込む前に確認してください。

## さらに詳しく { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/): DMR の無線インターフェース
  規格（無料でダウンロードできます）。
* [BrandMeister](https://brandmeister.network/) と [BrandMeister Wiki](https://wiki.brandmeister.network/)
  （Wiki は開く前にボット確認が表示されることがあります）。
* [TGIF](https://tgif.network/) と [FreeDMR](https://www.freedmr.uk/): ほかの DMR ネットワーク。
* [RadioID](https://www.radioid.net/): DMR ID を取得します。
* [qdmr](https://dm3mat.de/software/qdmr) とその[マニュアル](https://static.dm3mat.de/qdmr/manual/)。
* [OpenGD77](https://www.opengd77.com/): 多くの DMR 無線機向けのオープンファームウェア。
* [DVSI](https://www.dvsinc.com/): AMBE+2 コーデックの会社。
* G4KLX の [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) と [DMRGateway](https://github.com/g4klx/DMRGateway)、
  そして XLX リフレクターの [xlxd](https://github.com/LX3JL/xlxd)。
* [Pi-Star](https://www.pistar.uk/) と [WPSD マニュアル](https://manual.wpsd.radio/): 多くの解説が前提にしている、
  Raspberry Pi 用のホットスポットソフトウェア。
* このサイトでは: [トークグループ](../talkgroups.md)、[ネットワーク](../networks.md)、
  [音声モード](../voice-modes.md)。
