# ソースからビルド

## PlatformIO を使う

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

成果物は `.pio/build/<env>/` に出力されます。`firmware.bin`（アプリケーション。`0x10000` へ書き込む更新用）と
`firmware.factory.bin`（完全なイメージ。`0x0` へ書き込む）です。

デバイスへの書き込み: `pio run -e tdisplay-s3 -t upload`（app0 を置き換えます）、または
`tools/flash-app1.sh`（工場出荷時のファームウェアを残します。[インストール](install.md#3-keep-the-factory-firmware-dual-boot)を参照）。

## ブラウザで（GitHub Codespaces）

GitHub でリポジトリを開き、**Code → Codespaces → Create codespace** を選び、
`pip install platformio && pio run -e tdisplay-s3` を実行します。
`.pio/build/tdisplay-s3/firmware.factory.bin` をダウンロードし、
[ESP Web Tools](https://web.esphome.io) のページまたは `esptool` で書き込みます。

## 独自のデフォルト値

すべてのデフォルト値（コールサイン、Wi-Fi、周波数、ネットワーク、お気に入り）は
`include/config.h` の `#define` で、`#ifndef` で保護されているため、ファイルを編集せずに設定できます。

```ini
; platformio_override.ini (not committed)
[env:tdisplay-s3]
build_flags =
    ${env.build_flags}
    -DBOARD_TDISPLAY_S3
    -DDMR_CALLSIGN=\"N0CALL\"
    -DDMR_ID=1234567
    -DDMR_FAVORITES=\"91=World-wide;3100=USA\"
```

`include/config.h` の便利なスイッチ: `DMR_TX_FLOW_CONTROL`（モデムのペースに合わせた音声送出。デフォルトはオン）、
`HEAP_DEBUG`、`DEBUG_DMR_LOOKUP`。

## テスト

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

GitHub Actions は両方のボードをビルドし、テストを実行し、変更のたびにファームウェアと一緒にこのサイトを公開します。
`v*` タグはリリースになります。

## 構成

| パス | 内容 |
|---|---|
| `esp32_mmdvm_hotspot.ino` | セットアップ、設定（NVS）、メインループ |
| `src/mmdvm/` | モデム、DMR（ネットワーク、RF、トークグループ）、POCSAG などのモード |
| `src/system/` | Wi-Fi、コンソール、電源、ロガー、Web サーバー、OTA |
| `src/display/` | TFT と OLED の画面 |
| `src/web/` | Web ページと API ハンドラー |
| `src/boards/` | ボードプロファイル（ピン、ディスプレイ） |
| `tools/` | コンソール、スクリーンショット、書き込み、ブートスロット |
| `test/` | ホスト上のテスト |
| `website/` | このサイト（MkDocs） |
