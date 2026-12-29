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
| `telemetry` · `telemetry send` | 匿名の統計で送る内容と最後の結果をそのまま表示。`send` で今すぐ送信。`set telemetry 0` でオフ、`set map 1` で地図にコールサインを表示（[テレメトリーとプライバシー](privacy.md)） |
| `diag` | 読みやすいチェック: Wi-Fi、DNS、マスター、レイテンシー、音声、モデム、メモリ |
| `jitter` · `jitter result` | DMR マスターへの 30 秒の ping テスト：遅延、ジッター、失われた ping と判定（[診断](diagnostics.md)） |
| `support` | 不具合報告用のサポートファイル。秘密情報はすべて除外（[診断](diagnostics.md)） |
| `aprs` · `aprs now` | APRS-IS 位置レポート：状態と前回の結果、または今すぐ送信（[ネットワーク](networks.md)） |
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
| `bm static` | BrandMeister または TGIF 上のスタティック（とダイナミック）トークグループ（[BrandMeister マネージャー](talkgroups.md#bm-manager)） |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | スタティックトークグループを追加または削除（slot を省略すると 2） |
| `bm drop` | BrandMeister API でダイナミックトークグループを解除 |
| `unlink` | ダイナミックトークグループを切断（4000） |
| `fav [list\|add <tg> [name]\|del <tg>]` | お気に入りのトークグループ |
| `profile [list]` | 保存したプロファイル (ネットワーク、サーバー、周波数、トークグループ)。`*` が使用中。パスワードは *set* / *not set* のみ表示 ([ネットワーク](networks.md#profiles)) |
| `profile save <n> [名前]` | 現在のネットワーク/無線の設定をプロファイル 1–5 に保存 |
| `profile load <n>` | プロファイル *n* を適用し、現在の設定として保存して再接続 (再起動なし) |
| `profile rename <n> <名前>` · `profile del <n>` | プロファイルの名前を変更または削除 |
| `hose [all\|country]` | いま BrandMeister で使われているトークグループ（BMライブ ページ）、通話中を先に表示。`all` / `country` で絞込を変更。フィードに約 15 秒接続します（[画面](screens.md#bm-live)） |
| `power [performance\|balanced\|saver]` | 電源プロファイル |
| `today` | 今日のコール数、通話時間、よく使われたトークグループを JSON で表示 |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|off]` | 有効な音声モードを表示・切り替え(再起動不要)。モデムのカウンタも表示 |
| `ysf [link <n\|名前\|ホスト:ポート>\|unlink\|find <文字>\|fav [<n>]]` | YSF: リフレクター、接続状態、最近の発信者、送受信パケット数。接続、切断、一覧検索、お気に入り([ネットワーク](networks.md#ysf-system-fusion)) |
| `dstar [link <リフレクター> <モジュール>\|unlink\|find <文字>\|fav [<リフレクター> <モジュール>]\|module <A-Z>]` | D-Star: リフレクター、接続状態、カウンター、最近の発信者。接続(`dstar link XLX123 B`)、切断、一覧検索、お気に入り、このホットスポットのモジュール([ネットワーク](networks.md#d-star)) |
| `m17 [link <リフレクター> <モジュール>\|host <リフレクター> <ホスト> [ポート] <モジュール>\|unlink\|parrot\|find <文字>\|suffix <文字>\|txl <n>]` | M17: リフレクター、接続状態、カウンター、最近の発信者。接続(`m17 link M17-XOR C`)、一覧にないリフレクターへの接続、切断、パロットテスト、一覧検索、ホットスポットのサフィックス、TXレベル([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [ホスト:ポート]\|unlink\|find <文字>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN: トークグループ、接続状態、最近の発信者、送受信パケット数。接続、切断、一覧検索、お気に入り、無線機への追従。`p25 nac <hex>` と `nxdn ran <n>` で無線機のアクセスコードを設定([ネットワーク](networks.md#p25)) |
| `update [check\|install]` | オンラインアップデート: 状態、GitHub への確認、最新リリースのインストール（[アップデート](update.md)） |
| `txtest` | 2 秒間のテスト送信（あなたの ID で TG 9、TS2） |
| `screen next\|prev\|push\|hold` | ノブと同じ操作: 右に回す、左に回す、押す、長押し |
| `screenshot` | 画面を base64 の RGB565 で出力（`tools/screenshot.py` で PNG にできます） |
| `demo [0-3]` | サンプルのコールを画面に表示（架空の局）。写真撮影用 |
| `bootlogo reset` | 自分の起動画面を削除し、デフォルトに戻す（[画面](screens.md)） |
| `calib` | RX と TX の補正値と、無線機からの最後のコールの BER（[Calibrate](screens.md#calibrate)） |
| `reboot` | 再起動 |
| `about` | プロジェクト、作者、ライセンス |

### `get` と `set` のキー

`callsign`、`id`、`essid`、`rx`、`tx`、`cc`、`power`（RF 出力 0〜255）、`server`、`server2`、`port`、
`password`（書き込み専用）、`options`、`single`（0/1）、`flip`（0/1）、`batcal` ([バッテリーのキャリブレーション](power.md))、`lang`（en、es、pt、it、fr、ja、nl、zh）、`lat`、`lon`、`location`、
`description`、`url`、そして `privacy`（0/1: 次の再起動まで、画面にはサンプルのコールサイン、Wi-Fi 名、
アドレスだけが表示され、コールは `demo` のものだけになります）。空白を含む値は引用符で囲みます:
`set location "My Town"`。

`bmkey` と `tgifkey` は [BrandMeister / TGIF マネージャー](talkgroups.md#bm-manager)の APIキーです。
`set bmkey <キー>` の応答は *saved* だけ、`get bmkey` は *set* か *not set* を返し、`set bmkey -` で削除します。

無線設定（`rx`、`tx`、`cc`、`power`）は `reboot` の後に、ネットワーク設定は `reconnect` の後に反映されます。

`rxoffset` と `txoffset`（周波数補正、Hz、-100000 から 100000）は、送信の合間にすぐモデムへ送られ、
再起動は不要です。`caltx`（0/1、既定 1）: *周波数校正* 画面で TX 補正を RX 補正に連動させます。
`rfcmd`（0/1、既定 0）: [無線機からのリモート操作](talkgroups.md#remote-commands)。
`tot`（秒、0〜3600、既定 180、0 = 無効）: 無線機からの通話の[送信時間制限](talkgroups.md#tot)。全モード共通で、すぐに反映されます。

## 機械可読の行

`@` で始まる行は JSON（`@status {...}`、`@stats {...}`）で、スクリプトから簡単に解析できます。
`tools/console.py --json stats` はそれらの行だけを出力します。

## スクリーンショット

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
