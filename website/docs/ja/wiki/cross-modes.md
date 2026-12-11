---
description: "ESP32 MMDVM Hotspot CE のクロスモード: DN の Yaesu C4FM 無線機で DMR のトークグループ（C4FM > DMR）、その仕組み、できないこと、そして設定手順。"
---

# クロスモード

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-ja.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">クイック設定</p>
<div class="ce-quick__item"><span>周波数</span><strong>434.000 MHz</strong><small>シンプレックス、ホットスポットの初期値</small></div>
<div class="ce-quick__item"><span>無線のアクセス</span><strong>DN · DG-ID 00</strong><small>DN モードのみ (VW は不可)</small></div>
<div class="ce-quick__item"><span>あなたの ID</span><strong>DMR ID</strong><small>ホットスポットの DMR Mode の ID</small></div>
<div class="ce-quick__item"><span>話す先</span><strong>DMR TG</strong><small>DMR トークグループを 1 つ (例: TG 91)</small></div>
</div>

クロスモードを使うと、あるモードの無線機で別のモードのネットワークで話せます。このホットスポットにあるのは 1 つです:
**C4FM > DMR**、Yaesu System Fusion 無線機で DMR のトークグループに出るものです。トラブルシューティングと
カウンターを含む完全なガイドは [C4FM 無線機で DMR のトークグループ](../crossmode.md)にあります。このページは概要です。

## クロスモードとは { #what-it-is }

Pi-Star では、同じことを Jonathan Naylor G4KLX と Andy Uribe CA6JAU のプログラム YSF2DMR（MMDVM_CM コレクション）が
行います。これが動くのは、**DN** モード（V/D モード 2）の C4FM と DMR が、誤り訂正とフレーム構成は違っても、同じ
音声コーデック AMBE+2 を運ぶからです。ホットスポットは音声のビットを一方の形式からもう一方へ移します: 音声は
デコードされないので、音質は落ちず、ボコーダーチップも不要です。このファームウェアのコードは新しく書いたもので、
MMDVM_CM はビット配置の確認とテストベクターの作成に使いました。

コーデックが違うモードは、この方法ではつなげません。C4FM の **VW**（フルレート、IMBE）を DMR にするにはボコーダー
チップが必要なので、ホットスポットは変換しません。D-STAR（AMBE）、P25（IMBE）、M17（Codec 2）も DMR とは
つなぎません。

| クロスモード | このホットスポットで | 備考 |
|---|---|---|
| C4FM（DN）> DMR トークグループ | **はい** | 一度に 1 つのトークグループ、TS2、グループ呼出、ホットスポットの DMR ログイン |
| C4FM（VW）> DMR | いいえ | コーデックが違います: 画面に無線機を DN にするよう表示されます |
| DMR 無線機 > YSF リフレクター（DMR2YSF） | いいえ | このファームウェアにはありません |
| DMR > NXDN、YSF > NXDN、DMR > P25 など | いいえ | このファームウェアにはありません |
| XLX リフレクターで D-STAR または DMR | クロスモードではありません | 各無線機は自分のモードを使います。D-STAR、DMR、YSF のユーザーをリフレクター側でつなぐ XLX リフレクターもあります。それはリフレクターの仕事で、ホットスポットの仕事ではありません |

## 互換性 { #compatibility }

* **無線機:** **DN** で送信できる Yaesu System Fusion 無線機ならどれでも。無線機の一覧は
  [C4FM のページ](c4fm.md#compatibility)を参照してください。
* **ネットワーク:** ホットスポットがすでにログインしている DMR ネットワーク: BrandMeister、TGIF、FreeDMR、ADN、
  SystemX、DMR+（[ネットワーク](../networks.md)を参照）。対応していないもの: *ESP-NOW リレー*（自分のログインを
  持たない 2 台目のホットスポット）。
* **無線機に届くもの:** 選んだトークグループの通話。ほかのトークグループの通話と個別呼出は無線機に渡されません。
  無線機には DMR 局のコールサイン（RadioID の検索結果）が表示され、名前がまだわからない間は DMR ID が表示されます。
* **識別:** あなたの通話はホットスポットの DMR ID（*DMRモード* にあるもの）で送られます。

!!! warning "実際の電波での試験は半分だけ"
    DMR から C4FM は実際の電波で試験しました（BrandMeister の TG 91 から C4FM 無線機へ）。実際の Yaesu 無線機からの
    C4FM から DMR は、まだ実際の電波で試験していません。試した方は、[ヘルプ](../help.md)から教えてください。

## ホットスポットで使う { #using-it-on-the-hotspot }

まず DMR を動かしてください: クロスモードは *DMRモード* の DMR ID、ネットワーク、パスワード、カラーコードを使います。
先へ進む前に、DMR で画面に *接続済み* と表示されている必要があります。

**画面で**

1. ノブを押す → *モード: ...* → *C4FM > DMR*。
2. ノブを押す → *C4FM > DMR トークグループ*: DMR のお気に入りから 1 つ選ぶか、*番号を入力* を選びます。
   ページに *トークグループ 91 - 無線機はDN*（あなたの番号で）と表示され、ホットスポットはすぐにその
   トークグループに接続します。

**Web ページで**

1. *モード → C4FM→DMR* → *C4FM→DMRを有効なモードにする*。
2. *DMRトークグループ*: 番号を入力して *このトークグループを使う* を押すか、お気に入りの横の *使用* を押します。
3. *クロスモードの状態* のカードに、トークグループ、DMR ネットワーク、カウンターが表示されます。

**シリアルコンソールで**

```text
xmode tg 91        talkgroup 91 (saved, linked at once when the mode is active)
mode ysf2dmr       switch to C4FM > DMR (or: xmode on)
xmode              talkgroup, DMR network state and counters
mode dmr           back to DMR, the DMR login stays up
```

このモードではモデムが C4FM で動くため、TX レベル、ハングタイム、低デビエーションは *YSFモード → YSF設定* のものを
使います。

## 無線機の設定 { #setting-up-the-radio }

Yaesu の C4FM 無線機ならどれでも。ホットスポットの初期値での設定例:

| 設定 | 設定値 |
|---|---|
| 周波数 | 434.000 MHz、シンプレックス（シフトなし） |
| モード | **DN**（表示が DN になるまで D/X または MODE キーを押します。VW でも FM でもなく） |
| DG-ID | TX と RX とも 00（または DG-ID オフ） |
| 出力 | いちばん低いレベル |
| Wires-X | 使いません |

それから送信します: 画面にあなたのコールサイン、*TG 91*、RX が表示されます。PTT を離すと、DMR の通話も同時に
終わります。FT5D、FT3D、FTM-300D の詳しい手順は [C4FM のページ](c4fm.md#setting-up-the-radio)にあります。

## さらに詳しく { #go-deeper }

* [C4FM 無線機で DMR のトークグループ](../crossmode.md): 完全なガイド、トラブルシューティング、カウンター。
* CA6JAU と G4KLX の [MMDVM_CM（YSF2DMR とほかのクロスモードプログラム）](https://github.com/juribeparada/MMDVM_CM)。
* このサイトの[音声モード](../voice-modes.md)と[ネットワーク](../networks.md)。
