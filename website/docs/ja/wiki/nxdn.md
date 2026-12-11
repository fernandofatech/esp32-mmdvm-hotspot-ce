---
description: "ESP32 MMDVM Hotspot CE の NXDN: 歴史、Kenwood NEXEDGE と Icom IDAS の無線機、NXDN リフレクター、RAN 1、ホットスポットが対応すること、そしてホットスポットと無線機の設定手順。"
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-ja.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">クイック設定</p>
<div class="ce-quick__item"><span>周波数</span><strong>434.000 MHz</strong><small>シンプレックス、ホットスポットの初期値</small></div>
<div class="ce-quick__item"><span>無線のアクセス</span><strong>RAN 1</strong><small>NXDN 4800、6.25 kHz</small></div>
<div class="ce-quick__item"><span>あなたの ID</span><strong>NXDN ID</strong><small>RadioID で取得</small></div>
<div class="ce-quick__item"><span>話す先</span><strong>TG 65000</strong><small>リフレクター番号 = トークグループ</small></div>
</div>

## NXDN とは { #what-it-is }

NXDN は、業務用無線のための狭帯域デジタル無線プロトコルです。**6.25 kHz** のチャンネル（4800 bit/s、
「NXDN 4800」）または 12.5 kHz のチャンネルで、4 値 FSK の FDMA を使い、音声コーデックは **AMBE+2** です。
Kenwood は **NEXEDGE**、Icom は **IDAS** という名前で販売しています。**RAN**（Radio Access Number）は、DMR の
カラーコードのように、同じ周波数の無線機どうしを分けます。

**歴史。** Icom と Kenwood は 2003 年に NXDN の共同開発を始め、2005 年に発表し、2006 年に最初の製品を出しました。
アマチュア無線では業務用無線機で使われる少数派のモードです。アマチュア無線家は、トークグループのように番号の付いた
**NXDN リフレクター** で話します。これは Jonathan Naylor G4KLX が NXDNClients の一部として書いたもので、その
ゲートウェイは無線機が呼ぶトークグループからリフレクターを選びます。

## 互換性 { #compatibility }

**無線機。** ホットスポットの周波数（70 cm）で **コンベンショナル NXDN 4800（6.25 kHz）** のチャンネルを書き込める
Kenwood NEXEDGE、Icom IDAS、そのほかの NXDN 無線機。機種の周波数範囲と、書き込みソフトが手に入るかを確認して
ください。

**ネットワーク。** Pi-Star の NXDN ホスト一覧にある NXDN リフレクター。リフレクター番号がそのままトークグループ
**です**: TG 65000 はリフレクター 65000 です。

**このホットスポットが NXDN でできること**

| 機能 | 対応 |
|---|---|
| NXDN リフレクターとの NXDN 4800（6.25 kHz）音声の送受信 | はい |
| 無線機から接続: 一覧にある別のトークグループを呼ぶと接続 | はい（*無線機のトークグループに追従*、初期値はオン） |
| 無線機から切断 | はい、TG 9999 へのグループ呼出 |
| RAN の確認 | はい: 初期値は RAN 1（0〜63） |
| 発信者のコールサインを画面に表示 | はい、RadioID の NXDN データベースから |
| NXDN 9600（12.5 kHz）、トランキング、データ通話 | いいえ |

!!! warning "実際の電波ではまだ試験していません"
    ネットワークから無線機への通話は試験しました。NXDN 無線機からの通話は、まだ実際の電波で試験していません。
    試した方は、[ヘルプ](../help.md)から結果を教えてください。

## ホットスポットで使う { #using-it-on-the-hotspot }

**モードを選ぶ**

* 画面: ノブを押す → *モード: ...* → *NXDN*。
* Web ページ: *モード → NXDNモード* → *NXDN を有効なモードにする*。
* コンソール: `mode nxdn`。

**トークグループに接続する**

* 画面: ノブを押す → *NXDN トークグループ*: *お気に入り*、*すべてのトークグループ*、*番号を入力*。
  *お気に入りに追加* で接続中のものを保存、*切断* で解除します。
* Web ページ: *NXDNモード → トークグループ*。
* コンソール: `nxdn link 65000`、`nxdn unlink`、`nxdn find <text>`、`nxdn fav`。
* 無線機: 一覧にある別のトークグループを呼ぶと接続します。TG 9999 で切断します。

保存したトークグループは起動のたびに再接続されます。

**設定**（*NXDNモード → NXDN の設定*）: RAN（0〜63）、ハングタイム、TX レベル（0 = 全体の設定）、起動時の接続、
無線機への追従。コンソール: `nxdn ran 1`、`nxdn follow off`。

## 無線機の設定 { #setting-up-the-radio }

ホットスポットの初期値での **設定例**:

| 項目 | 設定値 |
|---|---|
| チャンネルの種類 | コンベンショナル、デジタル NXDN |
| 帯域幅 / レート | 6.25 kHz、NXDN 4800（9600 ではない） |
| RX と TX の周波数 | 434.000 MHz（シンプレックス、オフセットなし） |
| RAN | 1（RX と TX） |
| 呼出 | トークグループ 65000（または使いたいリフレクター）へのグループ呼出 |
| ユニット ID | [RadioID](https://www.radioid.net/) で取得したあなたの NXDN ID |
| 出力 | いちばん低いレベル |
| 任意 | 無線機から切断するための 2 つ目のグループ 9999 |

Kenwood と Icom の書き込みソフトでは、これらの項目の呼び方が違います。名前もさまざまです。*conventional
channel*、*NXDN*、*6.25 kHz* または *narrow*、*RAN*、*talk group*、*unit ID* を探してください。

65000 で送信すると、ホットスポットの画面にあなたのコールサイン、*TG 65000*、RX が表示されます。何も表示されなければ
RAN を確認してください: 一致しないとログに *Ignored a frame with another RAN* と出ます。

## すぐに使えるコードプラグ { #ready-codeplug }

NXDN 無線機に共通のファイル形式はありません: 上の表を使ってください。
[すぐに使えるコードプラグ](codeplugs.md#other-modes)を参照してください。

## さらに詳しく { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/): NXDN を進める業界団体。NXDN のオープン規格をダウンロードできます。
* G4KLX の [NXDNClients](https://github.com/g4klx/NXDNClients): このモードのリファレンスである NXDNGateway。
* [RadioID](https://www.radioid.net/): NXDN ID。
* [DVSI](https://www.dvsinc.com/): AMBE+2 コーデック。
* このサイトでは: [ネットワーク: NXDN](../networks.md#nxdn)、[音声モード](../voice-modes.md)。
