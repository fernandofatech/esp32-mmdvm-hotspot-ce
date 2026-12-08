# 診断

## `diag`: クイックチェック

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` は確認する価値のある項目を示します。各行の見方:

| 行 | 確認すること |
|---|---|
| Wi-Fi | 信号強度: −60 dBm より良ければ良好、−72 dBm を下回ると音声が途切れる可能性があります |
| DNS | マスターの名前が解決できるか。ここでの失敗は、ネットワークではなくインターネットまたは DNS の問題です |
| Network | ログイン状態と、直近の拒否のステップおよび経過時間（[ネットワーク](networks.md#login-problems)を参照） |
| Latency | マスターまでの ping 時間。250 ms を超える場合は、ネットワークが遠いか、インターネットが混雑しています |
| Audio | *Underruns*: コールの途中でモデムの音声フレームが足りなくなった（音声が途切れる）。*Dropped*: こちらのキューがあふれた。*Overlapping*: 再生中に二つ目のストリームが届き、無視された |
| Modem | MMDVM_HS ファームウェアのバージョン。「no answer」はハットが ESP32 と通信していないことを意味します |
| Memory | 起動後の内部 RAM の最小空き容量。20 KB を下回ると不具合が出始めます |
| Security | マスター以外のアドレスからのパケットが無視された |

## `stats`: カウンター

`stats` は起動後のすべてを JSON で出力します。

| フィールド | 意味 |
|---|---|
| `server`, `master_ip`, `connected_s` | どこへ、どのアドレスへ、どれだけの間接続しているか |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | ログインの履歴 |
| `dns_failures` | 失敗したマスターの名前解決 |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | キープアライブと往復時間 |
| `rx_packets`, `tx_packets`, `tx_errors` | マスターとの間のパケット |
| `foreign_packets` | 他のアドレスからのパケット（無視） |
| `net_calls`, `net_frames` | ネットワークから受信したコールと音声フレーム |
| `net_queue_drops`, `net_contention` | キューがいっぱいで失われたフレーム、無視された重複ストリーム |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | 無線側の音声の途切れ、返ってこなかったモデムのステータス応答、モデムのキューサイズ |

## ログ

- コンソール: ライブログは `log on`、直近の行は `logs 100`。
- Web ページ: *Serial Monitor*。
- MQTT: MQTT を設定している場合、すべてのコールとイベントが送信されます。

## ネットワークのジッターテスト

!!! tip "ユーザーの要望"
    インターネット回線は DMR に足りているでしょうか。ホットスポットが DMR マスターへ 1 秒ごとに
    30 秒間 ping を送り、わかりやすい言葉で答えます。

Web ページ（**情報 → システムステータス**、**診断** カード、*ジッターテストを実行*）か、シリアル
コンソールの `jitter` で始めます。結果は約 30 秒後に表示され、あとから `jitter result` で再表示
できます。

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| 判定 | 条件 |
|---|---|
| 音声に良好 | 損失 2 % 未満、平均 200 ms 未満、ジッター 40 ms 未満 |
| ロボット声になるかも | 損失 10 % まで、平均 400 ms まで、またはジッター 100 ms まで |
| 不良 | それより悪い、またはまったく応答がない |

*ジッター* は、往復時間が ping ごとにどれだけ変わるかです。ホットスポットは音声を少しだけ
バッファするので、速さよりも安定していることが大切です。誰も話していないときに実行してください。
Homebrew マスターへの接続が必要です（ESP-NOW 中継では使えません）。

## サポートファイル

!!! tip "ユーザーの要望"
    サポートに必要な情報を 1 つのファイルにまとめます。共有しても安全です。

**情報 → システムステータス → 診断 → サポートファイルをダウンロード** で
`support-<コールサイン>-<バージョン>-<日付>.txt` をダウンロードします。中身はバージョン、ボード、
稼働時間と前回の再起動理由、`status`・`diag`・`stats` の出力、最後のジッターテスト、APRS の状態、
すべての設定、最近のログです。パスワード、キー、トークン（Wi-Fi、Web、DMR、MQTT、Telegram、DAPNET、
WireGuard、OTA）はすべて *(set, redacted)* に置き換えられます。名前のパターンと固定リストの両方で
判定するので、あとから増えた設定も対象になります。コールサイン、DMR ID、Wi-Fi ネットワーク名、
位置、IP アドレスは残るので、公開する前に読んで、必要なら消してください。コンソールの `support`
でも同じ内容が表示されます。

## 問題の報告

問題が起きた前後の `status`、`diag`、`stats` と `logs 100` の出力を
[issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) に添付してください。
パスワードは含まれません。必要なら IP アドレスは伏せてください。
いちばん簡単なのは、上で説明した[サポートファイル](diagnostics.md)を添付することです。これらがすべて入っています。
