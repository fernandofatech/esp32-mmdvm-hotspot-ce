---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-home" markdown>

<section class="ce-hero2" aria-labelledby="ce-title" markdown>
<canvas class="ce-hero2__bg" aria-hidden="true"></canvas>
<div class="ce-hero2__grid" markdown>
<div class="ce-hero2__text" markdown>
<p class="ce-kicker"><span class="ce-live"></span>アマチュア無線ホットスポットのためのコミュニティ製ファームウェア</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">ポケットに入るホットスポットで、あなたの無線機をすべてのデジタル音声ネットワークへ。</p>
<p class="ce-hero2__pitch">小さなカラー画面とノブを備えた ESP32-S3 で動く、DMR、YSF、D-Star、P25、NXDN、M17 ホットスポット。すべての Homebrew DMR ネットワークに対応し、ブラウザーから 1 分ほどでインストールできます。</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: ブラウザーでインストール](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: はじめの一歩](quickstart.md){ .md-button }
[:material-play-circle: 動画を見る](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>免許を持つ無線家は無料</li><li>Raspberry Pi 不要</li><li>7 言語</li><li>コミュニティプロジェクト</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="ファームウェアの実際の画面を順に表示するホットスポットの画面">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="TG 91 での DMR 通話" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-ja.png" data-cap="画面は 7 言語" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="BrandMeister に接続中" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu.png" data-cap="再起動なしでモード切り替え" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="DMR で XLX リフレクター" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="無線機の設定: チャンネルを登録" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="オンライン更新、安定版またはベータ版" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="起動時に自分のコールサイン" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>TG 91 での DMR 通話</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">つの音声モードを 1 台で</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">つの DMR ネットワークから選べる</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">言語の画面とウェブ</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">でインストール、ブラウザーから</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">概要</p>
<h2>できることをすべて見る</h2>
<p>PU2TQF のナレーション、字幕付き。チュートリアルと新機能紹介は日本語版があります。11 分の完全版は今のところ英語とポルトガル語のみです。</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="できることをすべて見る">
<button type="button" aria-selected="true" data-src="../assets/video/tutorial-ja.mp4" data-poster="../assets/video/tutorial-poster-ja.jpg" data-cap="日本語: インストール、設定、ネットワーク、トークグループ、画面、診断。">チュートリアル <small>4 分</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/novidades-ja.mp4" data-poster="../assets/video/novidades-poster-ja.jpg" data-cap="日本語: ノブのメニュー、オンライン更新、多言語のウェブ画面、バッテリー、インストーラーでの Wi-Fi 設定。">新機能 <small>3 分</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/completo-en.mp4" data-poster="../assets/video/completo-poster-en.jpg" data-cap="英語のナレーション、字幕付き: 音声モード、FCS ルーム、DMR での XLX、C4FM &gt; DMR を含むすべての機能。">完全版 (英語) <small>11 分</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/tutorial-poster-ja.jpg" src="../assets/video/tutorial-ja.mp4"></video>
<p class="ce-player__cap">日本語: インストール、設定、ネットワーク、トークグループ、画面、診断。</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[すべての動画と、機能ごとの短い動画 :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">使い方の流れ</p>
<h2>箱から最初の交信まで 3 ステップ</h2>
<p>Raspberry Pi も、SD カードへの書き込みも、コマンドラインもいりません。</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>ブラウザーからインストール</h3>

USB ケーブルでホットスポットをパソコンにつなぎ、Chrome か Edge で [オンラインインストーラー](web-installer.md) を開いてインストールを押します。1 分ほどで終わります。

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi とコールサイン</h3>

インストーラーが Wi-Fi をたずねます (スマートフォンで `MMDVM-Setup` につないでも設定できます)。ホットスポットのウェブページでコールサイン、DMR ID、周波数を入れてネットワークを選ぶと、ポートとパスワードは自動で入ります。[最初のセットアップ](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>無線機を設定して話す</h3>

ホットスポットの周波数に 1 チャンネル、カラーコード 1、タイムスロット 2。Parrot (9990) を呼ぶと自分の声が返ってきます。[はじめの一歩](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">音声モード</p>
<h2>どの無線機でも、ここに合うモードがあります</h2>
<p>ホットスポットは一度に 1 つのモードで動き、ノブ、ウェブページ、コンソールから約 1 秒で切り替わります。再起動は不要です。各モードには Wiki ページがあり、歴史、無線機、ネットワーク、手順ごとの設定を説明しています。</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>トークグループと XLX</strong><span class="ce-mode__d">どの DMR 無線機でも。BrandMeister、TGIF、FreeDMR などすべての Homebrew ネットワークと XLX モジュール。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>YSF リフレクターと FCS ルーム</strong><span class="ce-mode__d">Yaesu System Fusion の無線機: FT5D、FT3D、FTM-300D、FT-70D など。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX、DCS、XRF</strong><span class="ce-mode__d">Icom の D-STAR 無線機: ID-52、ID-50、IC-705、IC-9700 など。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>P25 リフレクター</strong><span class="ce-mode__d">フェーズ 1 の無線機。中古の公共安全用無線機が多いです。リフレクター番号がトークグループです。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>NXDN リフレクター</strong><span class="ce-mode__d">Kenwood NXDN と Icom IDAS の無線機 (NXDN 4800)。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>オープンなモード</strong><span class="ce-mode__d">Codec 2 と M17 リフレクター、モジュール A から Z、エコーテストと Parrot テスト付き。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>クロスモード</strong><span class="ce-mode__d">DN モードの Yaesu 無線機で DMR トークグループに参加。Pi-Star の YSF2DMR と同じ考え方です。</span><span class="ce-mode__go">Wiki を読む</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>どのモード、どの無線機?</strong><span class="ce-mode__d">手元の無線機から選べます。Wiki にはすぐ使えるコードプラグもあります。</span><span class="ce-mode__go">Wiki を開く</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">ネットワーク</p>
<h2>すべてのネットワークを、入力済みで</h2>
<p>すべての Homebrew DMR ネットワークは同じプロトコルを使うので、ホットスポットはどれにも同じ方法で接続します。一覧からマスターを選べば、ポートと公開パスワードは自動で入ります。</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">DMR ネットワーク</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

予備マスターも設定できます。API キーがあれば BrandMeister と TGIF のスタティックトークグループをホットスポットから管理でき、BM LIVE では今アクティブなトークグループを押すだけで参加できます。[ネットワーク](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">ほかのモードのリフレクター</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

内蔵の一覧から選ぶ、お気に入りに登録する、ノブで番号を入力する、のどれでも。[音声モード](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">そのほかの機能</p>
<h2>毎日使うために</h2>
<p>多くはユーザーのリクエストから生まれました。</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>無線機を使わずにトークグループ操作</h3>
<p>お気に入り、BrandMeister の全一覧、ノブでのトークグループ入力、個別呼び出し、聞こえている局へのリンク。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>今 BrandMeister でアクティブなトークグループを画面に表示。押すと接続します。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>オンライン更新</h3>
<p>安定版かベータ版を、ノブまたはウェブページから。設定はそのまま残り、以前のバージョンにも戻せます。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>きれいなネットワーク音声</h3>
<p>音声フレームはモデム自身のペースで無線機に届き、ネットワークの流れは一度に 1 つだけ。途切れたロボット声はもうありません。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>DMR で SMS と GPS <span class="ce-new">new</span></h3>
<p>データ通話がホットスポットを通ります。Pi-Star と同じように、BrandMeister の SMS と GPS 位置を APRS へ。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>診断</h3>
<p>マスターまでの ping、ログイン拒否の理由、音声のアンダーラン、Wi-Fi の品質、ジッターテスト、パスワードを含まないサポートファイル。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>プロファイル</h3>
<p>場所ごとのネットワークと無線の設定を最大 5 つ保存し、ノブから再起動なしで読み込めます。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>バッテリーにやさしい</h3>
<p>何も起きていないあいだは CPU が速度を落とし、Wi-Fi も休みます。電池が空になるときれいに電源が切れます。</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">ハードウェア</p>
<h2>完成品、部品から、またはオープンな基板で</h2>
<p>ホットスポットは、カラー画面付きの ESP32-S3 と MMDVM_HS モデム (Pi-Star ホットスポットと同じモデム) の組み合わせです。合う方法を選んでください。</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">売り切れ</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>完成品のポケットホットスポット</strong><span>1.9 インチ画面、ノブ、バッテリー付き。AliExpress では売り切れですが、多くの機体がこのファームウェアで毎日動いています。</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">自作</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>部品から組み立てる</strong><span>LilyGO T-Display-S3、MMDVM_HS シンプレックスモデム、そして 8 本の線。ノブとバッテリーは任意です。</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">試作</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>このコミュニティが作ったオープンな基板。84 x 40 mm の 1 枚に全部載せ、工場ではんだ付け。まだ誰も組み立てていません。</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">設計</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>いちばん安い構成: 完成モジュール 3 つをシンプルなスルーホール基板に。約 24〜45 米ドル。</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">設計</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>机に置く 4 インチのタッチ画面。完成モジュールとジャンパー線だけで、基板の注文は不要です。</span></span></a>
</div>
<div class="ce-more" markdown>

ETH-Elite ESP32-S3 と JumboSPOT、0.96 インチ OLED の組み合わせでも動きます。部品リストと配線: [自分で作る](hardware.md)。

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">すでに運用中</p>
<h2>机上の計画ではありません</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="BrandMeister で Community Edition を動かすポケットホットスポット" width="937" height="1000" loading="lazy" decoding="async"><figcaption>BrandMeister で Community Edition を動かすポケットホットスポット</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="印刷したスタンドに置いた同じホットスポット (送信中)" loading="lazy" decoding="async"><figcaption>印刷したスタンドに置いた同じホットスポット (送信中)。相手局の情報はぼかしています</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

完成品のポケットホットスポットは AliExpress で売り切れましたが、購入した多くの無線家がブラジル、ヨーロッパ、アメリカ、インドなどで毎日このファームウェアを使っています。部品から、またはこのプロジェクトのオープンな基板で自作する人もいます。

Bahia K9 さん (PY6MCD) は、このファームウェアのポケットホットスポットを毎日使っています。動画:

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>バイクで移動運用</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>自宅で世界中の交信を受信</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>メニューと無線機でのエコーテスト</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>M0FXB のポケットホットスポット (オリジナルファームウェア)</figcaption></figure>
</div>

Bahia K9 さんの動画。Instagram でもっと見る: [バイクで移動運用](https://www.instagram.com/reel/DgvMBGiK17c/), [自宅で世界中の交信を受信](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [メニューと無線機でのエコーテスト](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

M0FXB (HamTech) の動画、[YouTube](https://youtube.com/shorts/y2wPYk4XM8g) より: 同じポケットホットスポットで PD2EMC & PD8JO のオリジナル ESP32 MMDVM Hotspot ファームウェアを動かしています。
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">新機能</p>
<h2>最新リリース</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>厳格な無線機でもネットワーク音声</strong><span>MMDVMHost と同じく移動局 (MS) 同期で送るようになり、TYT MD380 などの無線機にもネットワークの通話が届きます。</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>DMR で SMS と GPS</strong><span>BrandMeister の SMS と APRS への GPS がホットスポットを通ります。送信時間の上限も追加。</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>オープンなデジタル音声モード。M17 リフレクター経由で、エコーテストと Parrot テスト付き。</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>オランダ語と BrandMeister Edition</strong><span>画面は 7 言語に。もっとも軽いビルド: BrandMeister の DMR のみ。</span></li>
</ol>
<div class="ce-more" markdown>

[すべての変更履歴 :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">クレジット</p>
<h2>先人の仕事の上に、コミュニティと一緒に</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

クレジット
{: .ce-credits__title }

元のソフトウェア [ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) は **PD2EMC (Einstein) & PD8JO** によるものです。このエディションは彼らの仕事なしには存在せず、彼らのクレジットはコード、ウェブページ、起動画面に残っています。

Community Edition の主な貢献者は **PU2TQF**。元の作者である PD2EMC (Einstein) も、アイデアとテストでこのエディションを手伝っています。CA6JAU (MMDVM_HS ファームウェア)、G4KLX (MMDVMHost と DMRGateway)、各ネットワークのチームにも感謝します。

公式版ではありません。このエディションの問題は、元の作者ではなく [私たちの issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) に報告してください。[クレジットとライセンス](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

PU4BLA を偲んで
{: .ce-credits__title }

このエディションは Gustavo (PU4BLA、Silent Key, 2024) に捧げます。彼の動画は、ブラジルの無線家の一世代に MMDVM ホットスポットの作り方と DMR の使い方を教えてくれました。[追悼ページを読む](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">コミュニティと一緒に</p>

不具合の報告、ほかのネットワークでのテスト、翻訳、ほかの基板の写真、どれも助けになります。新機能の多くはユーザーのリクエストから生まれました。

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: 問題を報告](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: 貢献する方法](contributing.md){ .md-button }
[:material-map-marker-radius: コミュニティマップ](map.md){ .md-button }

</div>
</div>

免許を持つアマチュア無線家が、非商用で使う場合は無料です。PD2EMC と PD8JO の書面による同意なしの **商用利用は禁止** です (このファームウェアを入れた機器の販売、有料のインストールやサポートなど)。[クレジットとライセンス](credits.md) を参照してください。
{: .ce-license }

</section>

</div>
