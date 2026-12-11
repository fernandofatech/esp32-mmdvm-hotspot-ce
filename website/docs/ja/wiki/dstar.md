---
description: "ESP32 MMDVM Hotspot CE の D-STAR: 歴史、対応する Icom と Kenwood の無線機、XLX、DCS、XRF リフレクター、UR コマンド、そしてホットスポットと DR モードの Icom 無線機の設定手順。"
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-ja.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">クイック設定</p>
<div class="ce-quick__item"><span>周波数</span><strong>434.000 MHz</strong><small>シンプレックス、ホットスポットの初期値</small></div>
<div class="ce-quick__item"><span>無線のアクセス</span><strong>RPT1 · RPT2</strong><small>自局コール + B、自局コール + G</small></div>
<div class="ce-quick__item"><span>あなたの ID</span><strong>コールサイン</strong><small>Hotspot Config の設定</small></div>
<div class="ce-quick__item"><span>話す先</span><strong>XLX · DCS · XRF</strong><small>話すときは UR = CQCQCQ</small></div>
</div>

## D-STAR とは { #what-it-is }

D-STAR（Digital Smart Technologies for Amateur Radio）は、アマチュア無線のために作られたデジタル音声とデータの規格です。
音声はデジタル（DV モード、4800 bit/s の GMSK）で、DVSI の **AMBE** コーデックを使います。

**歴史。** 日本アマチュア無線連盟（JARL）が 1998 年に、当時の郵政省の資金で研究を始め、2001 年に規格を公開しました。
オープンなプロトコルで、誰でも対応無線機を作れます。Icom が 2004 年に最初の D-STAR 無線機 IC-2200H を出し、今も
ほとんどの D-STAR 無線機を作っています。レピーターはリフレクター（REF、DPlus プロトコル）で互いにつながり、後に
DCS、XRF（DExtra）、そして **XLX** が加わりました。XLX は LX3JL と LX1IQ によるリフレクターで、DMR、YSF などの
モードも運びます。Kenwood も D-STAR のハンディ機を作っています: TH-D74 と TH-D75 です。

## 互換性 { #compatibility }

**無線機。**

| 無線機のシリーズ | 例 | 備考 |
|---|---|---|
| Icom のハンディ機 | ID-52A / ID-52A PLUS、ID-50A | レピーターリストを使う DR モード、またはコールサイン欄を手で入力 |
| Icom のモービル機と固定機 | ID-5100A、ID-4100A、IC-705、IC-9700、IC-7100、IC-905 | ハンディ機と同じ DR モード |
| Kenwood | TH-D75（と以前の TH-D74） | DR モードのある D-STAR ハンディ機。メニューは Icom と違います |
| その他 | 以前の Icom 機種 | 70 cm で D-STAR の DV 音声を送れるものなら使えます |

**ネットワーク。**

| リフレクターの種類 | プロトコル | このホットスポットで |
|---|---|---|
| XLX | DCS（UDP 30051） | はい、たとえば `XLX123 B` |
| DCS | DCS（UDP 30051） | はい、たとえば `DCS001 C` |
| XRF | DExtra（UDP 30001） | はい、たとえば `XRF012 A` |
| REF | DPlus | **いいえ**: REF は D-STAR ネットワークに登録されたゲートウェイしか受け付けません。多くの REF リフレクターには XLX や DCS リフレクター経由でも届きます |

**このホットスポットが D-STAR でできること**

| 機能 | 対応 |
|---|---|
| XLX、DCS、XRF リフレクターとの音声の送受信、モジュール A〜Z | はい |
| 無線機から UR コマンドで接続と切断 | はい（下記） |
| 無線機からのエコーテストと「どのリフレクター?」 | はい（`       E`、`       I`） |
| コマンドの後に無線機へ短い返答 | はい（オフにできます） |
| 無線機からのスローデータのテキストを画面に表示 | はい |
| REF（DPlus）リフレクター | いいえ |
| ircDDB によるコールサインルーティング（UR = コールサイン） | いいえ |
| GPS / DPRS と高速データ | いいえ |

!!! warning "実際の電波ではまだ試験していません"
    ネットワーク側は試験しました（DCS と XRF の接続、リフレクターからの通話）。D-STAR 無線機からの通話、UR コマンド、
    エコーテストは、まだ実際の電波で試験していません。試した方は、[ヘルプ](../help.md)から結果を教えてください。

## ホットスポットで使う { #using-it-on-the-hotspot }

D-STAR での識別は、あなたの **コールサイン** です（ID 番号はありません）。*ホットスポット設定* にあるものです。

**モードを選ぶ**

* 画面: ノブを押す → *モード: ...* → *D-STAR*。
* Web ページ: *モード → D-Starモード* → *D-Starを有効なモードにする*、または *アクティブモード* の選択。
* コンソール: `mode dstar`。

**リフレクターに接続する**

* 画面: ノブを押す → *D-Starリフレクター*: *お気に入り*、*XLX / DCS*、*XRF* または *XLX番号を入力*、次に
  モジュールの文字まで回して押します。*お気に入りに追加* で保存、*切断* で解除します。
* Web ページ: *D-Starモード → リフレクター*: 上でモジュールを選び、検索して *リンク* を押します。
* コンソール: `dstar link XLX123 B`、`dstar unlink`、`dstar find <text>`、`dstar fav XLX123 B`。

リフレクター一覧（DCS と XRF、Pi-Star から）は最初にダウンロードされ、1 週間保存されます。保存したリフレクターは
起動のたびに再接続されます。

**設定**（*D-Starモード → D-Star設定*）: ホットスポットのモジュール（初期値 B）、返答のサフィックス（初期値
`INFO`）、返答のオンとオフ、TX レベル（0 = 全体の設定）、*起動時に保存したリフレクターへ接続*。コンソール:
`dstar module C`。

## 無線機の設定 { #setting-up-the-radio }

**設定例。** コールサイン `PA1ABC`（ここにあなたのコールサインを入れます）、ホットスポットのモジュール B（初期値）、
ホットスポットの周波数 434.000 MHz:

| 項目 | 設定値 |
|---|---|
| 周波数 | 434.000 MHz |
| デュプレックス | オフ（シンプレックス） |
| モード | DV |
| MY | `PA1ABC`（あなたのコールサイン） |
| RPT1 | `PA1ABC B`（ホットスポットのコールサイン、8 文字目にモジュール文字） |
| RPT2 | `PA1ABC G`（8 文字目に `G`: ゲートウェイ） |
| UR | 接続中のリフレクターで話すには `CQCQCQ` |
| 出力 | いちばん低いレベル |

コールサインはスペースで 7 文字まで埋め、モジュール文字が 8 文字目に来るようにします（`PA1ABC B` はスペース 1 つ、
`PU2ABC B` も同じ、`K1AB   B` は 3 つ）。ホットスポットはどんな RPT1 と RPT2 でも受け付けますが、この値にしておくと
無線機は Pi-Star のときと同じように動きます。

### Icom ID-52、ID-50、IC-705、IC-9700（DR モード）

Icom の無線機は **レピーターリスト** を使う **DR モード** を使います: DR はリストにある項目でしか動きません。

1. ホットスポットをレピーターリストに追加します。ID-52 では、無線機の *MENU → MEMORY → Repeater List* に
   あります。Icom の CS ソフトウェアでは *Repeater List* のページです。メニュー名は機種によって違います。
   *Repeater List* を探してください。
2. 項目を埋めます: 名前（たとえば *Hotspot*）、**コールサイン** `PA1ABC B`（あなたのコールサイン、8 文字目に
   モジュール）、**ゲートウェイのコールサイン** `PA1ABC G`、周波数 **434.000 MHz**、デュプレックス **OFF**。
   最初に種類を聞く無線機もあります: DV レピーターの種類を選ぶと、ゲートウェイの欄が表示されます。
3. **DR** を押します。**FROM**（アクセスレピーター）を *Hotspot* にします。
4. **TO** をローカル CQ / *Use Reflector* の項目（UR = `CQCQCQ`）にすると、ホットスポットが接続しているリフレクターで
   話せます。
5. 送信します。ホットスポットの画面にあなたのコールサイン、リフレクター、RX が表示されます。

Kenwood TH-D74 / TH-D75 でも考え方は同じです（レピーターリスト、FROM、TO）。名前は Kenwood のものです。

### DR モードを使わない場合

ほとんどの D-STAR 無線機では、DV チャンネルの 4 つのコールサイン欄（MY、UR、RPT1、RPT2）を手で入力することも
できます。上の表を使ってください。メニュー名は機種によって違います。*Call Sign* を探してください。

### 無線機からのコマンド（UR 欄）

UR にコマンドを入れ、1 秒ほど送信して離します。ホットスポットがそれを実行し、リフレクターには決して送らず、
結果をテキストで示す短い送信で返答します:

| UR | 動作 |
|---|---|
| `XLX123BL` | XLX123 のモジュール B に接続（リフレクター、モジュール、`L`）。`DCS001CL`、`XRF012AL` も可 |
| `       U` | 切断（スペース 7 個の後に `U`） |
| `       I` | 接続中のリフレクターを知らせる |
| `       E` | エコーテスト: 離すと、話した内容が再生されます |

話すときは UR を `CQCQCQ` に戻してください。Icom の無線機では、TO リストにこれらを *Reflector* コマンドとして
入れられます（*Link to Reflector*、*Unlink Reflector*、*Echo Test*、*Repeater Information*）。メニュー名は機種に
よって違います。

## すぐに使えるコードプラグ { #ready-codeplug }

Icom の無線機はレピーターリストを CSV で読み込めますが、列の並びが機種によって変わり、1 つの形式を確認できなかった
ため、ここにはまだファイルがありません。上の表を見て、ホットスポットの項目を 1 つ手で追加してください
（[すぐに使えるコードプラグ](codeplugs.md#other-modes)も参照してください）。

## さらに詳しく { #go-deeper }

* [JARL D-STAR 規格](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf)（PDF、英語）。
* [Icom: D-STAR](https://icomamerica.com/explore/d-star/): 無線機と D-STAR の仕組み。
* [xlxd](https://github.com/LX3JL/xlxd): XLX リフレクター。
* G4KLX の [DStarGateway](https://github.com/g4klx/DStarGateway) と [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)。
  このファームウェアが従うリファレンスです。
* [Pi-Star](https://www.pistar.uk/): ホットスポットが使う DCS と XRF のリフレクター一覧の提供元。
* このサイトでは: [ネットワーク: D-Star](../networks.md#d-star)、[音声モード](../voice-modes.md)。
