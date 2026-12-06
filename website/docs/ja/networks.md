# ネットワーク

以下のネットワークはすべて同じ **Homebrew（MMDVM）** プロトコルを使うため、ホットスポットはどれにも同じ方法で接続します。
変わるのはホスト、ポート、パスワード、オプションだけです。Web ページ
（*DMR Mode → DMR Network*）でリストからマスターを選ぶと、ポートと公開パスワードが自動で入力されます。

| ネットワーク | ポート | パスワード | オプション（RPTO） | 備考 |
|---|---|---|---|---|
| **BrandMeister** | 62031 | 個人用: *SelfCare → Hotspot Security* | 使用しません。静的トークグループは SelfCare で設定 | お住まいの国のマスターを選びます（`7242.master.brandmeister.network`、`2001.…`、`3102.…`）。 |
| **TGIF** | 62031 | 個人用: *tgif.network → User Security* | 使用しません | ホストは `tgif.network`。 |
| **FreeDMR** | 62031 | `passw0rd`（イタリア: `PASSWORD`） | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | オプションを完全にサポートしています。 |
| **ADN Systems** | 62031 | `passw0rd` | FreeDMR と同じ構文 | ホストは `NNNN.adn.systems`。 |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | マスターは IP アドレスで指定します。 |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | ホストは `dmr.freestar.network`、`europe.…`、`usa.…`。 |
| **XLX リフレクター** | **62030** | `passw0rd` | 使用しません | リフレクターの IP をカスタムサーバーとして入力します。 |

出典: [Pi-Star の DMR ホストリスト](https://www.pistar.uk/downloads/DMR_Hosts.txt)、各ネットワークの
Web サイト、[DMRGateway](https://github.com/g4klx/DMRGateway) のソース。ホストは変更されることがあります。マスターが
応答しなくなったら、そのネットワークの公式ページを確認してください。

## フォールバックマスター

*Fallback server* には、**同じネットワークの**二つ目のマスターを指定します。最初のマスターへのログインが再試行の末に
失敗すると、ホットスポットは二つ目へ切り替え、ログに記録します。空のままにすると、一つのマスターだけを使います。

## オプション（RPTO） { #options-rpto }

*Options* フィールドは、ログイン後に入力したとおりに送信されます（最大 255 文字）。FreeDMR、ADN、DMR+、SystemX で
静的トークグループ、デフォルトのリフレクター、音声アナウンスの言語などを設定する手段です。BrandMeister と TGIF では無視されます。

FreeDMR の例。スロット 2 に静的 TG 91、一度に一つのトークグループだけ、タイマー 10 分:

```text
TS2=91;SINGLE=1;TIMER=10
```

## ログインの問題 { #login-problems }

マスターがホットスポットを拒否すると *NAK* を返します。コンソール（`diag`）とログに、どのステップで拒否されたか、
通常の原因が表示されます。

| 拒否された箇所 | 通常の原因 |
|---|---|
| Login | DMR ID（または ID + ESSID）がこのネットワークで未登録、または許可されていない |
| Password | ホットスポットのパスワードが違う。BrandMeister と TGIF では、アカウントのパスワードではなく、セルフケアページの個人用パスワードを使います |
| Configuration | この ID がすでに別のホットスポットから接続されている。ホットスポットごとに別の ESSID を付けてください |
| Running | マスターがセッションを切断した。多くは、同じ ID が別の場所でログインしたことが原因です |
| No answer | ホストが間違っている、停止している、またはインターネット側でブロックされている。パスワードの問題ではありません |
