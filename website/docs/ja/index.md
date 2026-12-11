---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">アマチュア無線ホットスポットのためのコミュニティ製ファームウェア</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">小さな画面とノブを備えた ESP32-S3 で動く、DMR、YSF、D-Star、P25、NXDN ホットスポット。すべての Homebrew DMR ネットワークに対応し、ブラウザーからインストールできます。</p>

[:material-usb-flash-drive: ブラウザーでインストール](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: はじめの一歩](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>ほかの方法: [インストール](install.md) · [最初のセットアップ](setup.md) · [変更履歴](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="DMR 通話中のホットスポットの画面。コールサイン、名前、都市、トークグループ、地図" width="320" height="170"></div>
</div>

</div>

ポケットに入る DMR、YSF、D-Star、P25、NXDN ホットスポット。MMDVM_HS ハット（ADF7021）を載せた ESP32、Wi-Fi、バッテリー、
1.9 インチの画面を備えています。この**コミュニティエディション**は、**PD2EMC & PD8JO** による
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) をベースに、
すべての Homebrew DMR ネットワークへの対応、ホットスポット自身によるトークグループ操作、より良いネットワーク音声、
そしてはるかに詳しい診断機能を加えたものです。

## できること

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **すべての Homebrew DMR ネットワーク**

    ---

    BrandMeister、TGIF、FreeDMR、ADN Systems、DMR+（IPSC2）、SystemX、XLX。それぞれに正しいポート、パスワード、オプションを設定し、予備のマスターも使えます。

    [:octicons-arrow-right-24: ネットワーク](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF と FCS、D-Star、M17、P25、NXDN**

    ---

    DMR に加えて、音声モードを一度に一つ使えます。ノブ、Web ページ、コンソールから再起動なしで切り替え: YSF リフレクターと FCS ルーム、D-Star（DCS、XLX、XRF）、M17、P25、NXDN。

    [:octicons-arrow-right-24: 音声モード](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **C4FM 無線機で DMR のトークグループ**

    ---

    Pi-Star の YSF2DMR のような C4FM > DMR クロスモード。DN モードの Yaesu 無線機が、ホットスポットの DMR ログインを通じて DMR のトークグループで話せます。音声ビットはデコードせず、そのまま移し替えます。

    [:octicons-arrow-right-24: クロスモード](crossmode.md)

-   :material-knob:{ .lg .middle } **画面のメニューをノブで操作**

    ---

    トークグループ、聞こえた局へのリンク、Wi-Fi ネットワーク、今日、無線設定、Web ページの QR コード、明るさなど。

    [:octicons-arrow-right-24: 画面](screens.md)

-   :material-cloud-download:{ .lg .middle } **オンライン更新、安定版またはベータ版**

    ---

    ホットスポットがノブまたは Web ページから最新リリースを自分でインストールし、設定はそのまま残ります。安定版かベータ版のチャンネルを選べるほか、以前のバージョンにも戻せます。

    [:octicons-arrow-right-24: アップデート](update.md)

-   :material-translate:{ .lg .middle } **7 言語の Web ページ**

    ---

    Web インターフェースとドキュメントは英語、スペイン語、ポルトガル語、イタリア語、フランス語、日本語、オランダ語に対応。

    [:octicons-arrow-right-24: Web インターフェース](screens.md)

-   :material-console:{ .lg .middle } **シリアルコンソール**

    ---

    Web インターフェースを使わずに、USB 経由で Wi-Fi、コールサイン、周波数、ネットワークを設定できます。`diag` と `stats` で状態がわかります。

    [:octicons-arrow-right-24: コンソール](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket、オープンハードウェア**

    ---

    このコミュニティが作ったオープンなホットスポット基板。ESP32-S3、MMDVM_HS モデム、1.9 インチ画面、ノブ、バッテリー、USB-C を 84 x 40 mm の基板 1 枚に収めています。まだ試作段階です。

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "v2026.12.08.1 の新機能（ユーザーのリクエストによる）"
    FCS ルーム、DMR での XLX リフレクター、C4FM 無線機で DMR のトークグループ（C4FM > DMR）。新しいガイド: ゼロから最初の交信までの [はじめの一歩](quickstart.md) と、DMR、C4FM、D-Star、P25、NXDN の無線機設定をまとめた [音声モード](voice-modes.md)。詳しくは [変更履歴](changelog.md) をご覧ください。


## すでに運用中

机上の計画ではありません。完成品のポケットホットスポットは AliExpress で売り切れましたが、購入した多くのアマチュア無線家がこのファームウェアを毎日使っています。ブラジル、ヨーロッパ、アメリカ、インドなど各地で運用され、部品やこのプロジェクトのオープンな基板で自作する人もいます。

| | |
|---|---|
| ![BrandMeister で Community Edition を動かすポケットホットスポット](assets/uso/uso-mao.jpg) | ![印刷したスタンドに置いた同じホットスポット (送信中)](assets/uso/uso-mesa.jpg) |
| BrandMeister で Community Edition を動かすポケットホットスポット | 印刷したスタンドに置いた同じホットスポット (送信中) (相手局の情報はぼかしています) |

Bahia K9 さん (PY6MCD) は、このファームウェアのポケットホットスポットを毎日使っています。動画:

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">バイクで移動運用</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">自宅で世界中の交信を受信</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">メニューと無線機でのエコーテスト</figcaption></figure></div>

<small>Bahia K9 さんの動画。Instagram でもっと見る: [バイクで移動運用](https://www.instagram.com/reel/DgvMBGiK17c/), [自宅で世界中の交信を受信](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [メニューと無線機でのエコーテスト](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## 使い方の流れ

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**ブラウザーでインストール**

USB ケーブルでホットスポットをパソコンにつなぎ、Chrome か Edge で [オンラインインストーラー](web-installer.md) を開いてインストールを押します。1 分ほどで終わります。

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Wi-Fi につなぐ**

インストーラーが Wi-Fi をたずねます。または、スマートフォンで `MMDVM-Setup` ネットワークに接続し、そこで自分のネットワークを追加します。

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**コールサイン、ID、ネットワーク**

ホットスポットの Web ページでコールサイン、DMR ID、周波数を入力し、ネットワークを選びます。ポートとパスワードは自動で入ります。

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**無線機を設定して話す**

ホットスポットの周波数で 1 チャンネル、カラーコード 1、タイムスロット 2。Parrot（9990）を呼んで自分の声を確認します。

</div>

</div>

## ビデオチュートリアル

<video controls preload="none" poster="../assets/video/tutorial-poster-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-ja.mp4"></video>

日本語ナレーション、字幕付き。英語、スペイン語、ポルトガル語、イタリア語、フランス語版もあります。

新機能と、機能ごとの短い動画: [動画](videos.md)。

## そのほかの機能

<div class="grid cards" markdown>

-   :material-broadcast: **BM LIVE と BrandMeister マネージャー**

    いま BrandMeister でアクティブなトークグループを表示し、押すと接続。BrandMeister と TGIF の
    スタティックトークグループを、自分の API キーでホットスポットから操作（ユーザーの要望による機能）。

-   :material-swap-horizontal: **無線機を使わないトークグループ操作**

    ホットスポットからトークグループを接続・切断できます。画面ではお気に入りと BrandMeister 全リスト、
    ノブでの番号入力、個別呼出モード。Web ページでは国別のリスト、そして「一度に一つのトークグループ」。

-   :material-waveform: **クリアなネットワーク音声**

    音声フレームはモデム自身のペースで無線機へ送られ、ネットワークのストリームは一度に一つだけ。
    途切れたりロボットのようになったりする音声はもうありません。

-   :material-stethoscope: **診断**

    マスターまでの ping 時間、ログイン拒否の理由、音声のアンダーラン、Wi-Fi の品質、メモリ。
    シリアルコンソールの `diag` と `stats` で確認できます。
    わかりやすい判定付きのネットワークのジッターテストと、パスワードをすべて取り除いたサポートファイル
    （ユーザーの要望による機能）。

-   :material-battery-charging: **バッテリーにやさしい**

    何も起きていない間は CPU が低速になり、Wi-Fi がスリープします。

-   :material-image-edit: **自分だけの起動画面**

    起動時にコールサインや画像を表示。Web ページから設定します（ユーザーの要望による機能）。

-   :material-folder-account: **プロファイル**

    場所ごとのネットワークと無線の設定を最大 5 つ保存し、ノブから再起動なしで読み込み（ユーザーの要望による機能）。

-   :material-tune-vertical: **校正とリモート操作**

    無線機の BER を見ながらノブでモデムを校正。無線機からの個別呼出でホットスポットを操作（ユーザーの要望による機能）。

-   :material-account-voice: **ライブ通話と APRS-IS**

    話している局をタブレットやスマートフォンに全画面で表示。インターネット経由で APRS の地図に位置を表示
    （ユーザーの要望による機能）。

</div>

## 対応ハードウェア

| ボード | ディスプレイ | ビルド |
|---|---|---|
| 市販のポケットホットスポット（内蔵は LilyGO **T-Display-S3**、MMDVM_HS_Hat、バッテリー） | 1.9 インチ ST7789 TFT 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT（MMDVM_HS） | 0.96 インチ SSD1306 OLED | `eth-elite` |

!!! note "PU4BLA を偲んで"
    このエディションは Gustavo（PU4BLA、Silent Key, 2024）に捧げます。彼の動画は、ブラジルの無線家の一世代に MMDVM ホットスポットの作り方と DMR の使い方を教えてくれました。[追悼ページを読む](in-memory.md)。

!!! info "公式版ではありません"
    このエディションはコミュニティが保守しています（主なコントリビューター: PU2TQF）。
    元のソフトウェアに関するすべての功績は PD2EMC & PD8JO にあります。このエディションの問題は、元の作者ではなく
    [こちらの issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) へ報告してください。

<div class="ce-community" markdown>

<div class="ce-community__text" markdown>
<p class="ce-community__title">コミュニティと一緒に</p>

不具合の報告、ほかのネットワークでの試験、翻訳、ほかの基板の写真、どれも助けになります。新機能の多くはユーザーのリクエストから生まれました。

</div>

<div class="ce-community__links" markdown>

[:fontawesome-brands-github: 問題を報告](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: プルリクエスト](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: 貢献の方法](contributing.md){ .md-button }
[:material-map-marker-radius: コミュニティマップ](map.md){ .md-button }

</div>

</div>

## ライセンス

免許を持つアマチュア無線家が、非商用で使う場合は無料です。PD2EMC と PD8JO の書面による同意なしの
**商用利用は禁止**です（このファームウェアを搭載した機器の販売、インストールやサポートの有償提供など）。
[クレジットとライセンス](credits.md)を参照してください。
