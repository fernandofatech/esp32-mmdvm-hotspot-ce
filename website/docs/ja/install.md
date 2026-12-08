# インストール

インストール方法は三つあります。最初の方法がいちばん簡単で、三つ目は市販のホットスポットに入っている
工場出荷時のファームウェアを残す方法です。

## 1. ブラウザから（推奨）

[オンラインインストーラー](web-installer.md)なら、これに加えてコールサイン、ネットワーク、Wi-Fi の設定も行え、オリジナルや工場出荷時のファームウェアに戻すこともできます。クイックボタンは次のとおりです。

パソコンの **Chrome または Edge** を使ってください（Web Serial は Firefox や Safari、スマートフォンでは使えません）。
ホットスポットを USB の**データ**ケーブルで接続し、お使いのボード用のボタンを押します。

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| ボード | |
|---|---|
| 市販の TFT ポケットホットスポット（T-Display-S3） | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite（OLED） | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

これらのボタンは最新の**安定版**をインストールします。**ベータ版**や**旧バージョン**は[オンラインインストーラー](web-installer.md)の「バージョン」で選んでください。[アップデート](update.md#channels)も参照。

1. シリアルポートを選びます（macOS では `usbmodem…`、Windows では `COM…`）。
2. 初めてのインストールでは **Erase device** を選びます。工場出荷時のファームウェアとその設定を含め、
   ホットスポット上のすべてが消去されます。
3. 約 1 分待ちます。ホットスポットがこのファームウェアで再起動します。
4. [最初のセットアップ](setup.md)に進みます。

!!! tip "ポートが表示されない"
    データ通信ができるケーブルを使ってください（充電専用のケーブルが多くあります）。それでも表示されない場合は、
    ケーブルを挿すときに **BOOT** ボタンを押したままにします。Windows 10 では、一部のボードで
    [CP210x/CH34x ドライバー](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)が必要なことがあります。
    T-Display-S3 は ESP32-S3 のネイティブ USB を使うため、ドライバーは不要です。

## 2. コマンドラインから

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

`*-factory.bin` ファイルは[リリースページ](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)にあります。
ブートローダー、パーティションテーブル、ファームウェアが含まれています。アドレス `0x0` へ書き込んでください。
**設定を残したまま**更新するには、アプリケーションだけを書き込みます: `write_flash 0x10000 tdisplay-s3-app.bin`。

## 3. 工場出荷時のファームウェアを残す（デュアルブート） { #3-keep-the-factory-firmware-dual-boot }

市販の TFT ホットスポットには、3 MB のアプリケーションスロットが二つあります。販売元のファームウェアは **app0** に入っています。
このファームウェアを **app1** に入れて、いつでも切り替えることができます。

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

どちらのファームウェアも同じ設定領域（NVS）を読むため、Wi-Fi とコールサインは引き継がれます。

!!! warning "先にバックアップを取ってください"
    市販の機器へ何かを書き込む前に、フラッシュ全体を一度保存してください:
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`。このファイルがあれば、
    購入したときの状態にいつでも戻せます。

## アップデート

インストール後は、ホットスポット自身でアップデートできます: ノブメニューの *Firmware update*、Web の *Firmware* ページ、またはコンソールの `update install`。[アップデート](update.md)を参照してください。
