---
title: オンラインインストーラー
hide:
  - toc
---

# オンラインインストーラーと設定ツール

すべてブラウザ上で完結します。インストールもコンパイルも不要です。パソコンの **Chrome または Edge** と、
USB の**データ**ケーブルを使ってください。

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. ファームウェアを選びます

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b>：全モード・全ネットワーク対応の完全版 (おすすめ)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>：BrandMeister の DMR だけの縮小版で、ほかのモードはありません。本当にそれだけが必要なときだけ選んでください</label>
<label><input type="radio" name="wi-fw" value="original"> <b>オリジナル</b> PD2EMC &amp; PD8JO 作の ESP32 MMDVM Hotspot を、最新のソースからビルドしたもの</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>工場出荷時ファームウェア</b>：市販の TFT 付きポケットホットスポットを出荷時そのままの状態に戻します（完全復元）</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> TFT 付きポケットホットスポット (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>バージョン <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="安定版" data-beta="ベータ" data-rec="おすすめ" data-older="旧版" data-dev="開発ビルド(main ブランチ)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. インストールします

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">接続してインストール</button></esp-web-install-button></p>

ポートを選び、初回インストール時（または復元時）は **Erase device** を選んで、1 分ほど待ちます。

Community Edition では、続いてインストーラーが **Wi-Fi**（Improv）を尋ねます。ネットワークを選んでパスワードを入力すると、ホットスポットがすぐに接続し、*Visit device* でその Web ページが開きます。省略して、手順 3 かホットスポット自身のセットアップ用ネットワークを使うこともできます。
手順 3 に進む前に、インストーラーのウィンドウを閉じてください。

!!! warning "市販のデバイスを上書きする前に"
    *工場出荷時ファームウェア* を選ぶと販売時のソフトウェアに戻りますが、消去を行うとご自身の設定は
    失われます。*お手持ちの* デバイスの完全なコピーを残したい場合は、一度
    `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` で保存してください（[インストール](install.md#3-keep-the-factory-firmware-dual-boot)を参照）。

## 3. 設定します（Community Edition）

設定したい項目だけ入力してください。空欄はそのまま残ります。パスワードはケーブル経由で
ホットスポットに直接送られ、保存されることも、ほかへ送信されることもありません。

<div class="wi-form">
<label>コールサイン <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>RX 周波数 (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>TX 周波数 (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>ネットワーク <select id="c-net"></select></label>
<label>サーバー <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>ポート <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>パスワード <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>オプション (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Wi-Fi 1 の名前 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Wi-Fi 1 のパスワード <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Wi-Fi 2 の名前 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Wi-Fi 2 のパスワード <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> 画面を 180° 回転する</label>
<label class="wi-check"><input id="c-single" type="checkbox"> 一度に 1 つのトークグループだけ使う</label>
</div>

<p>
<button id="wi-read" class="md-button">ホットスポットから読み込む</button>
<button id="wi-send" class="md-button md-button--primary">ホットスポットに送信して再起動</button>
<button id="wi-diag" class="md-button">diag を実行</button>
</p>

<pre id="wi-log" class="wi-log">未接続です。</pre>

</div>

オリジナルと工場出荷時のファームウェアには USB コンソールがありません。それぞれ専用の設定用
ネットワークと Web ページから設定してください。自分でコンパイルしたい場合は、[ソースからビルド](build.md)をご覧ください。
GitHub Codespaces を使えば、ブラウザだけでも可能です。
