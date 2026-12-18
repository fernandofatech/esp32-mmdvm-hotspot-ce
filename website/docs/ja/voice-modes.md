# 音声モード

ホットスポットは **DMR、C4FM（YSF と FCS）、D-Star、M17、P25、NXDN** に対応し、C4FM 無線機を DMR のトークグループに
つなぐこともできます。同時に有効なモードは 1 つで、切り替えは 1 秒ほど、再起動は不要です。このページは
モードごとの要点だけをまとめたもので、無線機に何を設定するか、どこで話すかをどう選ぶかを説明します。
詳しくは[ネットワーク](networks.md)を参照してください。

!!! info "モード Wiki"
    各モードの歴史、そのモードを話す無線機、無線機の設定例、すぐに使えるコードプラグは、
    [モード Wiki](wiki/index.md)を参照してください。

| 無線機 | ホットスポットのモード | 話す場所 | 必要なもの |
|---|---|---|---|
| DMR | DMR | BrandMeister、TGIF、FreeDMR、ADN、DMR+、SystemX のトークグループ | DMR ID |
| DMR | DMR と XLX リフレクター | XLX のモジュール（A〜Z） | DMR ID |
| Yaesu C4FM | YSF | YSF リフレクターまたは FCS ルーム | コールサイン |
| Yaesu C4FM（DN） | C4FM > DMR | DMR のトークグループ 1 つ | DMR ID |
| D-Star | D-STAR | XLX、DCS、XRF リフレクター | コールサイン |
| M17 | M17 | M17 リフレクター（mrefd）、モジュール A〜Z | コールサイン |
| P25 | P25 | P25 リフレクター（番号がトークグループ） | DMR ID |
| NXDN | NXDN | NXDN リフレクター（番号がトークグループ） | NXDN ID |

どのモードでも、無線機は RX と TX の両方に **ホットスポットの周波数** を使います（シンプレックス）。

## モードの切り替え

* **画面:** ノブを押す → *モード*、目的のモードまで回して押します。
* **Web ページ:** ダッシュボードの *アクティブモード* の選択。
* **コンソール:** `mode dmr`、`mode ysf`、`mode dstar`、`mode m17`、`mode p25`、`mode nxdn`、`mode ysf2dmr`、`mode off`。

モードは再起動後も保持されます。*オフ(音声モードなし)* では、モデムは静かなまま Wi-Fi と Web ページは動き続けます。

![ノブメニュー](../assets/screens/tft-mode-menu.png){ width="320" }
![モード](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**無線機:** ホットスポットのカラーコード（1）、**タイムスロット 2**、トークグループ（たとえば TG 91）への
グループ呼出のコンタクト、受信グループリストにトークグループ。個別呼出 4000 で切断、個別呼出 9990 は
BrandMeister の Parrot です。

**トークグループの選び方:** 無線機からそのトークグループで送信するか、ノブを押す → *トークグループ* で
ホットスポットから接続します（無線機側の設定は不要）。[トークグループ](talkgroups.md)を参照してください。

## DMR で XLX リフレクター { #xlx }

!!! tip "新機能、ユーザーの要望による"
    XLX リフレクターの一覧がホットスポットに入っています。番号とモジュールを選ぶだけで、アドレスを調べる必要はありません。

**無線機:** 上の DMR チャンネルに、タイムスロット 2 でコンタクト **TG 6**（グループ呼出）。必要なら、
個別呼出 4001〜4026 でモジュール（A〜Z）を変更、4000 で切断できます。

**リフレクターの選び方:** Web ページの *DMR Mode → DMR Network → Server → XLX reflector*。次に画面で、
ノブを押す → *トークグループ*: *XLXリフレクター*（約 900 の一覧）、*XLX番号を入力*、*モジュール*、*切断*。
コンソール: `xlx link 950 D`、`xlx module E`、マスターに戻るときは `xlx off`。

![XLX ホーム](../assets/screens/tft-xlx-home.png){ width="320" }
![XLX メニュー](../assets/screens/tft-xlx-chooser.png){ width="320" }
![XLX 一覧](../assets/screens/tft-xlx-list.png){ width="320" }
![XLX モジュール](../assets/screens/tft-xlx-module.png){ width="320" }

詳しくは: [XLX リフレクター](networks.md#xlx)。

## C4FM: YSF リフレクター

**無線機（Yaesu）:** ホットスポットの周波数のチャンネル、デジタルモードは **DN** または **VW**、DG-ID は
**00**（またはオフ）。Wires-X は使いません。

**リフレクターの選び方:** ノブを押す → *YSFリフレクター*: お気に入り、国別、名前順の全一覧、または番号を入力。
コンソール: `ysf link 21080`、`ysf unlink`。

![YSF ホーム](../assets/screens/tft-ysf-home.png){ width="320" }
![YSF リフレクター](../assets/screens/tft-ysf-chooser.png){ width="320" }
![国別](../assets/screens/tft-ysf-groups.png){ width="320" }
![リフレクター一覧](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM: FCS ルーム { #fcs }

!!! tip "新機能、ユーザーの要望による"
    FCS はもう一つの C4FM ネットワークです。YSF モードでは、ホットスポットは YSF リフレクター **または** FCS ルームに接続します。

**無線機:** YSF と同じ C4FM チャンネル。

**ルームの選び方:** ノブを押す → *YSFリフレクター* → *FCS ルーム*: お気に入りルーム、*ルーム番号を入力*
（たとえば FCS004-50 なら `00450`）、またはサーバーを選んでからルーム。コンソール: `ysf fcs 00450`、
`ysf fcs list 4`。

![FCS ルームの項目](../assets/screens/tft-ysf-fcs.png){ width="320" }
![FCS サーバー](../assets/screens/tft-fcs-servers.png){ width="320" }
![FCS ルーム](../assets/screens/tft-fcs-rooms.png){ width="320" }

詳しくは: [FCS ルーム](networks.md#fcs-rooms)。

## C4FM 無線機で DMR のトークグループ { #c4fm-dmr }

!!! tip "新機能、ユーザーの要望による"
    Pi-Star の YSF2DMR と同じように、Yaesu の無線機で、すでに設定済みの DMR ログインを使って DMR のトークグループで話せます。

**無線機:** C4FM チャンネル。ただし **DN のみ** です（VW は変換できず、画面にそう表示されます）。

**トークグループの選び方:** まず DMR を設定します（同じログインを使います）。次にノブを押す → *モード* →
*C4FM > DMR*、メニューの *C4FM > DMR トークグループ* で DMR のお気に入りから選ぶか番号を入力します。
コンソール: `xmode tg 91`、`mode ysf2dmr`。

![通話中の C4FM > DMR](../assets/screens/tft-x2d-home.png){ width="320" }
![メニュー](../assets/screens/tft-x2d-menu.png){ width="320" }
![トークグループ](../assets/screens/tft-x2d-tg.png){ width="320" }

詳しくは: [C4FM 無線機で DMR のトークグループ](crossmode.md)。

## D-Star

**無線機:** ホットスポットの周波数で DR モードのチャンネル:

| 項目 | 設定値 |
|---|---|
| MY | 自分のコールサイン |
| RPT1 | ホットスポットのコールサイン、8 文字目にモジュール文字（`PA1ABC B`） |
| RPT2 | ホットスポットのコールサイン、8 文字目に `G`（`PA1ABC G`） |
| UR | `CQCQCQ` |

**リフレクターの選び方:** ノブを押す → *D-Starリフレクター*: お気に入り、XLX / DCS、XRF、または XLX 番号を
入力し、次にモジュールを選びます。無線機からは UR `XLX123BL` で接続、`       U` で切断。コンソール:
`dstar link XLX123 B`。REF（DPlus）リフレクターには対応していません。

![D-Star ホーム](../assets/screens/tft-ds-home.png){ width="320" }
![D-Star リフレクター](../assets/screens/tft-ds-chooser.png){ width="320" }
![リフレクター一覧](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**無線機:** ホットスポットの周波数に M17 チャンネル、送信元 = あなたのコールサイン、CAN 0。宛先は何でもかまいません。
通話は接続中のリフレクターへ送られます。

**リフレクターの選び方:** ノブを押す → *M17リフレクター* → *リフレクター一覧*、次にモジュールを選びます。無線機からは
宛先 `M17-XOR C` で接続、`UNLINK` で切断、`ECHO` でエコーテスト。コンソール: `m17 link M17-XOR C`。

詳しくは [M17](m17.md)。

## P25

**無線機:** ホットスポットの周波数で P25 コンベンショナルチャンネル、**NAC 293**、リフレクターの
トークグループ（たとえば 10200）。無線機の ID は DMR ID です。

**トークグループの選び方:** ノブを押す → *P25 トークグループ*、または無線機から一覧にある別のトークグループを
呼びます（TG 9999 で切断）。コンソール: `p25 link 10200`。

![P25 ホーム](../assets/screens/tft-p25-home.png){ width="320" }
![P25 トークグループ](../assets/screens/tft-p25-chooser.png){ width="320" }
![P25 一覧](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**無線機:** ホットスポットの周波数で NXDN コンベンショナルチャンネル、**NXDN 4800（6.25 kHz）**、**RAN 1**、
リフレクターのトークグループ（たとえば 65000）へのグループ呼出。

**トークグループの選び方:** ノブを押す → *NXDN トークグループ*、または無線機から呼びます（TG 9999 で切断）。
コンソール: `nxdn link 65000`。

![NXDN ホーム](../assets/screens/tft-nxdn-home.png){ width="320" }
![NXDN トークグループ](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## ブラウザで聴く { #player }

Web ページ上部バーの 🔊 ボタンで**プレーヤー**が開きます。ホットスポットを通っている通話を、ブラウザで約0.5秒遅れで
再生する小さなウィンドウです。リフレクターと自分の無線機からの7つの音声モードすべて、**DMR**、**M17**、**P25**、**D-Star**、**NXDN**、
**YSF**（ワイド VW とノーマル DN）を再生します。暗号化された通話は無音のままです。BrandMeister のトークグループなら、
Live ページの **Hoseline で聴く** リンクも使えます。

初回はブラウザが GitHub から音声デコーダー（約200 KB）を読み込み、そのコピーをホットスポットに渡して LittleFS に
保存します。プレーヤーとデコーダーはオリジナル ファームウェアの PD2EMC によるもので、デコーダーは Codec 2 と
RadioFoundry の IMBE / D-Star デコーダー、そしてアマチュア無線向けの許可を得て使う VA3BPF の
dmr-vocoder（AMBE+2）です（クレジットは License ページ）。

### プレーヤーから送信する (M17) { #talk }

**M17** モードでリフレクターに接続しているとき、プレーヤーに **押して話す** ボタンが表示されます。
押したまま（またはスペースキー）話し、離すと終わります。**タップで開始、タップで停止** にチェックを入れると、
1回目のタップで開始、2回目で停止します。プレーヤー再生中はヘッドセットやイヤホンの再生/一時停止ボタンでも同じ操作ができます。
ブラウザがマイクを録音して Codec 2 に自分でエンコードし、ホットスポットがそれをあなたのコールサインの通話として
リフレクターへ送ります（ネットワークのみで、RF には送信しません）。ほかの通話が入っているときは「使用中」と表示され、
3 分で止まります。

- **マイクには HTTPS が必要です。** ブラウザは安全なページでしかマイクを開かず、ホットスポットは HTTP です。
  ネットワーク内の HTTPS リバースプロキシ（Traefik、Caddy、nginx）の後ろに置くか、Chrome / Edge（Android も）で
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure` にホットスポットのアドレスを追加してください。
  iPhone / iPad では HTTPS のみ使えます。
- **Bluetooth ヘッドセット:** スマートフォンやパソコンとペアリングしてください。ESP32-S3 は Bluetooth LE のみで、
  ヘッドセットが使う Classic のプロファイル（A2DP、HFP）がないため、ホットスポット自体はペアリングできません。
- 今のところ M17 のみです。ほかのモードにはブラウザ内の音声エンコーダーが必要で、DMR は作者の許可を待っています。

## 実際の電波で試験したこと

すべてのモードのネットワーク側は、実際に動いているリフレクターとトークグループで試験しました。実際の無線機からの
送信は DMR で試験済みです。ほかのモードの無線機側は、リファレンスソフトウェア（MMDVMHost と G4KLX のゲートウェイ）と
テストベクターに沿って作られていますが、まだ実際の無線機では試していません。使ってみた方は、[ヘルプ](help.md)から
結果を教えてください。みんなの役に立ちます。
