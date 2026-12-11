---
description: "ESP32 MMDVM Hotspot CE の Yaesu System Fusion（C4FM）: 歴史、対応する Yaesu 無線機、YSF リフレクターと FCS ルーム、対応していないこと（Wires-X）、そしてホットスポットと FT5D、FT-70D、FTM 無線機の設定手順。"
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-ja.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">クイック設定</p>
<div class="ce-quick__item"><span>周波数</span><strong>434.000 MHz</strong><small>シンプレックス、ホットスポットの初期値</small></div>
<div class="ce-quick__item"><span>無線のアクセス</span><strong>DG-ID 00</strong><small>DN モード (YSF なら VW も可)</small></div>
<div class="ce-quick__item"><span>あなたの ID</span><strong>コールサイン</strong><small>無線機に設定</small></div>
<div class="ce-quick__item"><span>話す先</span><strong>YSF · FCS</strong><small>リフレクターとルーム</small></div>
</div>

## C4FM とは { #what-it-is }

System Fusion は Yaesu のデジタルモードです。12.5 kHz のチャンネルで **C4FM** 変調を使い、いくつかの伝送モードが
あります: **V/D**（無線機では **DN** と表示。チャンネルの半分で AMBE+2 コーデックの音声、残り半分でデータ）、
**Voice FR**（**VW** と表示。チャンネル全体を音声に使う、IMBE コーデック）、**Data FR**（高速データ）、そして通常の
アナログ FM です。ホットスポットでは、「YSF」はネットワークのプロトコルとリフレクターの名前です。

**歴史。** Yaesu は 2013 年 9 月に、FT1D ハンディ機、FTM-400D モービル機、DR-1 レピーターとともに System Fusion を
発表しました。Yaesu 自身のインターネット接続は **WIRES-X** で、Yaesu のノード機器を通ります。ホットスポットは別の
道を使います: **YSF リフレクター**（2016 年に Jonathan Naylor G4KLX が MMDVM ソフトウェアの一部として最初に書いたもの）と、
2 つ目のリフレクターネットワークである **FCS** ルーム（サーバーは `xreflector.net`）です。Yaesu 自身の FAQ にも、
ホットスポットは YSF または FCS リフレクターに接続し、それらは WIRES-X ネットワークの一部ではないと書かれています。

## 互換性 { #compatibility }

**無線機。** Yaesu の System Fusion 無線機ならどれでも:

| 無線機のシリーズ | 例 | 備考 |
|---|---|---|
| ハンディ機 | FT5D、FT-70D。以前の FT1D、FT3D | YSF リフレクターでは DN も VW も使えます。C4FM > DMR では DN のみ |
| モービル機 | FTM-310D シリーズ、FTM-510D。以前の FTM-400D、FTM-300D | 同じ |
| レピーター | DR-1、DR-2X、DR-3X | ホットスポットでは使いません |

**ネットワーク。** YSF リフレクター（Pi-Star の YSF ホスト一覧。番号、名前、国で選べます）と FCS ルーム
（`FCSsss-rr`）。C4FM 無線機は [C4FM > DMR クロスモード](cross-modes.md)で **DMR のトークグループ** でも話せます。

**このホットスポットが C4FM でできること**

| 機能 | 対応 |
|---|---|
| YSF リフレクターと FCS ルームとの音声の送受信 | はい、DN も VW もそのまま通します |
| 発信者のコールサインと名前を画面に表示 | はい（名前はコールサインで RadioID から） |
| 画面、Web ページ、コンソールでリフレクターやルームを選ぶ | はい |
| 無線機からの **Wires-X** コマンド（Wires-X キー、ルーム検索、無線機からのルーム変更） | **いいえ**: リフレクターはホットスポットで選んでください |
| DG-ID ルーティング（DGIdGateway: DG-ID ごとに別のリフレクター） | いいえ: リフレクターは一度に 1 つ |
| C4FM 無線機で DMR のトークグループ | はい、[C4FM > DMR](cross-modes.md)、DN のみ |

!!! warning "実際の電波ではまだ試験していません"
    ネットワーク側は試験しました（リフレクター一覧、接続、リフレクターから無線機への通話）。ただし C4FM 無線機からの
    通話は、まだ実際の電波で試験していません。FCS の接続は実際に動いているルームで試験しましたが、音声はまだ確認中
    です。試した方は、[ヘルプ](../help.md)から結果を教えてください。

## ホットスポットで使う { #using-it-on-the-hotspot }

C4FM での識別は、あなたの **コールサイン** です。

**モードを選ぶ**

* 画面: ノブを押す → *モード: ...* → *YSF*。
* Web ページ: *モード → YSFモード* → *YSFをアクティブにする*、または *アクティブモード* の選択。
* コンソール: `mode ysf`。

**YSF リフレクターに接続する**

* 画面: ノブを押す → *YSFリフレクター*: *お気に入り*、*国別*、*すべて(名前順)*、*番号を入力*。
  *お気に入りに追加* で接続中のものを保存、*切断* で解除します。
* Web ページ: *YSFモード → リフレクター*: 名前、説明、番号で検索し、国で絞り込み、*リンク* を押します。
  一覧にないリフレクターは、ホストとポートを入力できます。
* コンソール: `ysf link 21080`、`ysf link <name>`、`ysf link host:port`、`ysf unlink`、`ysf find <text>`。

**または FCS ルーム**

* 画面: ノブを押す → *YSFリフレクター* → *FCS ルーム*: お気に入りのルーム、ルーム番号を入力（`00450` は
  FCS004-50）、またはサーバーを選んでからルーム。
* Web ページ: *YSFモード → FCS ルーム*。
* コンソール: `ysf fcs 00450`（`FCS004-50` も可）、`ysf fcs list 4`、`ysf fcs find <text>`。

ルームに接続すると YSF リフレクターは切断され、その逆も同じです。保存されたものは起動のたびに再接続されます。
詳しくは: [ネットワーク: YSF](../networks.md#ysf-system-fusion) と [FCS ルーム](../networks.md#fcs-rooms)。

**設定**（*YSFモード → YSF設定*）: コールサインのサフィックス（リフレクターに求められない限り空のまま）、ハングタイム、
TX レベル（0 = 全体の設定）、低デビエーション、*起動時に保存したリフレクターへ接続*。

## 無線機の設定 { #setting-up-the-radio }

ホットスポットの初期値での **設定例**:

| 設定 | 設定値 |
|---|---|
| 周波数 | 434.000 MHz |
| シフト | なし（シンプレックス） |
| モード | **DN**（YSF リフレクターでは VW も使えます。C4FM > DMR には DN が必要です） |
| DG-ID | TX と RX とも **00**（または DG-ID オフ） |
| 出力 | いちばん低いレベル |
| コールサイン | 無線機に設定したあなたのコールサイン |

### Yaesu FT5D、FT3D、FT-70D（ハンディ機）

1. VFO（またはメモリー）を **434.000 MHz**、シンプレックスに合わせます: この周波数で無線機がレピーターシフトを
   付けていないか確認してください。
2. **D/X** キー（機種によっては MODE）を、表示が **DN** になるまで押します。
3. **DG-ID** を送信、受信とも 00 にします。メニュー名は機種によって違います。*DG-ID* を探してください。
4. 出力をいちばん低いレベルにし、周波数をメモリーに保存します。
5. 送信します: ホットスポットの画面にあなたのコールサインとリフレクターが表示されます。

### Yaesu FTM-310D、FTM-510D、FTM-300D、FTM-400D（モービル機）

使うバンドで同じ手順です: 周波数 434.000 MHz でシフトなし、**D/X** で **DN**、DG-ID 00、低出力。

### Wires-X について

無線機の **Wires-X** キーは Yaesu の WIRES-X ノードと通信します。ホットスポットはこれに応答しないので、ここでは
無線機のルーム一覧やルーム検索は何もしません。リフレクターやルームはホットスポット側で変えてください: ノブ、
Web ページ、またはコンソール。

## すぐに使えるコードプラグ { #ready-codeplug }

Yaesu の無線機は無線機本体で設定します。無線機に必要なのは上の表だけです。
[すぐに使えるコードプラグ](codeplugs.md#other-modes)を参照してください。

## さらに詳しく { #go-deeper }

* [Yaesu](https://www.yaesu.com/): System Fusion 無線機とマニュアル。
* [Yaesu FT-70DR のページ](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds)。
  その FAQ で DG-ID と、WIRES-X と YSF / FCS リフレクターの違いが説明されています。
* G4KLX の [YSFClients](https://github.com/g4klx/YSFClients): このモードのリファレンスである YSFGateway。
* [xreflector.net](http://xreflector.net/): FCS サーバー（http のみ）。
* [Pi-Star](https://www.pistar.uk/): ホットスポットが使う YSF と FCS の一覧の提供元。
* このサイトでは: [ネットワーク: YSF](../networks.md#ysf-system-fusion)、[クロスモード](cross-modes.md)、
  [音声モード](../voice-modes.md)。
