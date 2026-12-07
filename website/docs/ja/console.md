# シリアルコンソール

ホットスポットを USB で接続し、任意のシリアルターミナルを **115200 ボー** で開きます。`help` と入力してください。
コンソールにパスワードはありません。USB ポートへ物理的にアクセスできること自体が認可です。秘密情報は決して表示されません。

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## コマンド

| コマンド | 内容 |
|---|---|
| `help` | コマンド一覧 |
| `version` | このファームウェアの Community Edition のバージョン（不具合の報告時に記載してください） |
| `status` | JSON 1 行: ファームウェア、メモリ、Wi-Fi、ネットワーク、周波数、バッテリー |
| `stats` | ネットワークと音声のカウンターを JSON で表示（[診断](diagnostics.md)を参照） |
| `diag` | 読みやすいチェック: Wi-Fi、DNS、マスター、レイテンシー、音声、モデム、メモリ |
| `log on` / `log off` | このポートでライブログを表示または非表示 |
| `logs [n]` | 直近の *n* 行のログ（デフォルトは 40） |
| `wifi list` | 保存済みネットワーク（パスワードは表示されません）。`*` は使用中のもの |
| `wifi use <slot>` | そのスロットに保存されたネットワークにすぐ接続 |
| `wifi scan` | 受信できるネットワークを、信号強度とチャンネルとともに表示 |
| `wifi add <ssid> [password]` | 最初の空きスロットにネットワークを保存。空白を含む名前は引用符で囲みます |
| `wifi del <slot>` | スロット 0〜5 を消去 |
| `get <key>` / `set <key> <value>` | 設定の読み取りまたは変更（すぐに保存されます） |
| `reconnect` | DMR ネットワークへ再ログイン |
| `tg <number>` | トークグループを接続 |
| `private <call>` · `private <id>` · `private off` | 個別呼出モード：無線機の送信をその局へ（[トークグループ](talkgroups.md)） |
| `unlink` | ダイナミックトークグループを切断（4000） |
| `fav [list\|add <tg> [name]\|del <tg>]` | お気に入りのトークグループ |
| `power [performance\|balanced\|saver]` | 電源プロファイル |
| `today` | 今日のコール数、通話時間、よく使われたトークグループを JSON で表示 |
| `update [check\|install]` | オンラインアップデート: 状態、GitHub への確認、最新リリースのインストール（[アップデート](update.md)） |
| `txtest` | 2 秒間のテスト送信（あなたの ID で TG 9、TS2） |
| `screen next\|prev\|push\|hold` | ノブと同じ操作: 右に回す、左に回す、押す、長押し |
| `screenshot` | 画面を base64 の RGB565 で出力（`tools/screenshot.py` で PNG にできます） |
| `demo [0-3]` | サンプルのコールを画面に表示（架空の局）。写真撮影用 |
| `bootlogo reset` | 自分の起動画面を削除し、デフォルトに戻す（[画面](screens.md)） |
| `reboot` | 再起動 |
| `about` | プロジェクト、作者、ライセンス |

### `get` と `set` のキー

`callsign`、`id`、`essid`、`rx`、`tx`、`cc`、`power`（RF 出力 0〜255）、`server`、`server2`、`port`、
`password`（書き込み専用）、`options`、`single`（0/1）、`flip`（0/1）、`lang`（en、es、pt、it、fr、ja）、`lat`、`lon`、`location`、
`description`、`url`、そして `privacy`（0/1: 次の再起動まで、画面にはサンプルのコールサイン、Wi-Fi 名、
アドレスだけが表示され、コールは `demo` のものだけになります）。空白を含む値は引用符で囲みます:
`set location "My Town"`。

無線設定（`rx`、`tx`、`cc`、`power`）は `reboot` の後に、ネットワーク設定は `reconnect` の後に反映されます。

## 機械可読の行

`@` で始まる行は JSON（`@status {...}`、`@stats {...}`）で、スクリプトから簡単に解析できます。
`tools/console.py --json stats` はそれらの行だけを出力します。

## スクリーンショット

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
