# 画面

ポケットホットスポットには電源スイッチとノブが一つあります。ノブを**回す**と五つのページを移動でき、**押す**とメニューが開き、
**長押し**すると戻ります。下部のドットは、五つのうちどのページが表示されているかを示します。以下の画像はすべて、実機から `tools/screenshot.py` で
サンプルの局（`set privacy 1` と `demo`）を使って撮影したものです。

## コール中

![Call](../assets/screens/tft-call.png){ width="480" }

誰が話しているか（コールサイン、名前、市、国と国旗）、トークグループとタイムスロット、コールの経過時間、
そして自分のホットスポットからその局までを結ぶ世界地図上の線が表示されます。上部の **TX** は、
ホットスポットがあなたの無線機へ送信していることを意味します。

## アイドル

![Idle](../assets/screens/tft-idle.png){ width="480" }

最後に聞こえた局が、聞こえた時刻とともに画面に残ります。

## 最近のコール

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## ネットワーク

![Network](../assets/screens/tft-network.png){ width="480" }

接続状態とマスター、有効なモード、Wi-Fi ネットワーク、信号強度、アドレス。

## システム

![System](../assets/screens/tft-system.png){ width="480" }

## トークグループ

![Talkgroups メニュー](../assets/screens/tft-tg-menu.png){ width="480" }

| リスト | 選択 | 接続済み |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

ノブメニュー →「Talkgroups」で選択メニューが開きます：「お気に入り」、「BrandMeister 全TG」（公式の全リストを地域別に表示）、
「TG番号を入力」、「個別呼出」。リストでは回して移動し、**押して**接続します。緑の点が、接続中のトークグループを示します。
すべて切断するには、メニュー →「Disconnect TG (4000)」を選びます。各項目の画像付きの説明は[トークグループ](talkgroups.md)を参照してください。

## ノブメニュー

| メニュー | コール中・コール後 |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| 項目 | 動作 |
|---|---|
| Link TG *n* (*callsign*) | 接続していないトークグループで局が話している間（または話した直後）に表示されます。一度押すと接続します。コール中はメニューがこの項目で開きます |
| Talkgroups | お気に入り、地域別の BrandMeister 全トークグループ、番号の入力、個別呼出（[トークグループ](talkgroups.md)を参照） |
| 個別呼出を解除 *コールサイン* | 個別呼出モードが有効な間だけ表示されます。押すとモードを終了します |
| Disconnect TG (4000) | ダイナミックトークグループを切断します（接続中のものを表示します。例: *Disconnect TG 724*） |
| Wi-Fi networks | 保存済みのネットワークと信号強度。押すとそのネットワークに切り替えます。新しいネットワークを検索し、ノブでパスワードを入力することもできます |
| Web page (QR code) | QR コードを表示します。スマートフォンのカメラで読み取ると Web ダッシュボードが開きます |
| Today | 日付が変わってからのコール数、通話時間、よく使われたトークグループ |
| Radio setup | 無線機に設定する内容: 周波数、カラーコード、タイムスロット、ID |
| Brightness | 明るさ: 高、中、低（保存されます） |
| Screen off | バックライトを消します。ノブを回すか押すと復帰します |
| Screen timeout | なし、1、5、15、30 分間操作がないとき（保存されます） |
| Battery saver | バッテリー駆動時は、明るさ「高」が「中」になります（保存されます。デフォルトはオン） |
| Rotate screen | 画面を 180° 回転します（保存されます） |
| Language | 画面の言語: English、Español、Português、Italiano、Français、日本語。押すたびに次の言語に切り替わります（保存されます） |
| Send CW ID | ホットスポットの周波数でコールサインをモールスで送信します |
| Firmware update | 新しいリリースを確認してインストールします（[アップデート](update.md)を参照）。新しいものがあるときは *Firmware update: vX ready* と表示されます |
| Credits | バージョン、ファームウェアの作者、Gustavo（PU4BLA）への追悼（下の「クレジット」を参照） |
| Restart hotspot | 確認のため 2 回押します |
| Back | メニューを閉じます（ノブの長押しでも閉じられます） |

メニューはスクロールし、右側のバーで現在位置がわかります。最後に使った項目で開き、
15 秒間操作がないと自動的に閉じます（下のページは 60 秒後に閉じます）。

## 画面の言語

!!! tip "ユーザーのリクエストによる機能"
    画面は英語、スペイン語、ポルトガル語、イタリア語、フランス語、日本語に対応しています。メニューを開いて
    **Language** に移動し、表示したい言語になるまでノブを押します。すぐに切り替わり、再起動後も保持されます。
    この項目の末尾には常に英語で *(Language)* と表示されるので、読めない言語の画面でも見つけられます。
    シリアルコンソールからは `set lang ja`（`en`、`es`、`pt`、`it`、`fr`、`ja`）。

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

言語を選ぶまでは、画面は最初のセットアップに使ったブラウザの言語に従います（Web ページが一度だけホットスポットに伝えます）。ノブかコンソールで選んだ後は、設定したままになります。

## カスタム起動画面

!!! tip "ユーザーの要望"
    Web インターフェースから、起動画面に自分の画像やコールサインを表示できます：**設定 → ハードウェア設定**
    の **起動画面** カード（画面付きのボードのみ）。

| Web ページ | ホットスポット |
|---|---|
| ![起動画面カード](../assets/screens/web/bootlogo.png) | ![カスタム起動画面](../assets/screens/tft-bootlogo.png) |

- **画像**：PNG、JPG、GIF、WebP ファイルを選びます。背景色の上に画面に収まるように配置されます（背景色は
  画像の左上の色から取り、変更できます）。*切り抜いて埋める* にすると領域全体を覆います。
- **テキスト**：コールサイン（16 文字まで）と、任意の小さな 2 行目。文字色と背景色を選べます。文字は
  収まる最大の大きさになります。

プレビューは画面に表示される内容そのままで、下の帯も含みます。バージョンと作者のクレジットは常にそこに
残ります。**ホットスポットに保存** で保存すると、すぐに 3 秒間表示し、以後は起動のたびに表示します。
**デフォルトに戻す** で削除します（シリアルコンソールの `bootlogo reset` も同じ）。

## Web ページの QR コード

![QR code](../assets/screens/tft-qr.png){ width="480" }

IP アドレスを入力する必要はありません。メニューを開いて「Web page (QR code)」を選び、スマートフォンのカメラで
画面を読み取ってください。ホットスポットが自身のアクセスポイントになっている場合（初期設定時）は、先にその Wi-Fi に接続します。

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

ホットスポットに保存されているネットワーク（最大 6 つ）が表示され、使用中のものは緑で示されます。受信できるネットワークには信号強度も表示されます（受信できないときは *not seen*）。回して選び、**押す**と切り替わります。ホットスポットがそのネットワークに接続し、結果を表示します。応答がない場合は、電源投入時と同じように、保存済みのすべてのネットワークを順に試す状態に戻ります。
### ノブで新しいネットワークに接続する

!!! tip "ユーザーのリクエストによる機能"
    ユーザーのリクエストに応えて v2026.12.07.1 で追加しました。スマートフォンやパソコンを使わず、ノブだけで
    新しい Wi-Fi ネットワークに接続できます。

一覧の最後の行 *Search for networks...* で、電波の届くネットワークを検索します。

| 見つかったネットワーク | パスワード入力キーボード |
|---|---|
| ![見つかったネットワーク](../assets/screens/tft-wifi-scan.png) | ![パスワード入力キーボード](../assets/screens/tft-wifi-keyboard.png) |
| **接続中** | **パスワードの誤り** |
| ![接続中](../assets/screens/tft-wifi-joining.png) | ![パスワードの誤り](../assets/screens/tft-wifi-wrong.png) |

1. *Search for networks...* を押します。数秒で、電波の届くネットワークが強い順に表示されます。使用中
   (*in use*)、保存済み (*saved*)、オープン (*open*)、パスワードが必要なものには鍵、信号の強さ (dBm)
   が表示されます。最後の *Search again* でもう一度検索します。
2. ネットワークを押します。保存済みのものはすぐに接続し、オープンなものはパスワードなしで接続し、
   それ以外はキーボードが開きます。
3. キーボードでは、**回す**とキーを移動し (最後のキーの次は最初に戻ります)、**押す**とその文字を
   入力します。最下段: `ABC`/`abc` 大文字・小文字、`#+=` 記号、`space` スペース、`del` 最後の文字を
   削除、`hide`/`show` パスワードを隠す、`OK` 接続。Wi-Fi のパスワードは 8 文字以上です。
4. 接続中は *Connecting to ...* と表示されます。成功するとネットワークが空きスロットに**保存**され
   (同じ名前がすでに保存されていればそのスロット、6 つとも使用中なら、デフォルトでも使用中でもない
   最後のスロットを置き換えます)、DMR ネットワークも含めてそのまま動作を続けます。失敗すると
   *Did not connect: check the password* と表示され、入力した文字が残ったキーボードに戻るので、
   そのまま直せます。

**長押し**で一つ前に戻ります: キーボード、ネットワーク一覧、保存済みネットワーク、メニュー。
これまでどおり、Web ページ、コンソール、[インストーラー](web-installer.md) からも追加できます。

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

現地時間の 0 時からの、コール数（そのうち自分の無線機からの数）、通話時間、最長のコール、よく使われたトークグループが表示されます。コンソールでは `today` で同じデータを取得できます。

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

無線機のチャンネルに必要なものが大きな文字で表示されます: 周波数、カラーコード、タイムスロット、最初に使うトークグループ、そして自分の DMR ID。外出先で無線機を設定するときに便利です。

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

ページを開くと、GitHub で最新のリリースを確認します。新しいものがあるときは、一度押して準備し、もう一度押してインストールします。進行状況は画面に表示され、ホットスポットは自動的に再起動します。[アップデート](update.md)を参照してください。

## クレジット

![クレジット](../assets/screens/tft-credits.png){ width="480" }

メニュー →「クレジット」：バージョン、オリジナルファームウェアの PD2EMC & PD8JO、モデムファームウェアの CA6JAU、
Community Edition の PU2TQF、そして Gustavo（PU4BLA、Silent Key 2024）への追悼。
[PU4BLA を偲んで](in-memory.md)を参照してください。

### バージョンの確認場所

バージョン（例：*v2026.12.07.3*）は、起動画面に大きく、メニューやリストの左下、「クレジット」、
Web ページのフッター、シリアルコンソールの `version` で確認できます。不具合を報告するときは記載してください。

## Web インターフェース

![Dashboard](../assets/screens/web/dashboard.png)

*ダッシュボード*: ホットスポットの画面をそのまま表示し、ノブと同じ操作ができます。最近の通話と、各モード・サービスの状態も表示します。

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: ネットワーク、ポート、パスワード（保存後は二度と表示されません）、フォールバックマスター、オプション、
そして、お気に入り、BrandMeister カタログ、切断ボタン、「一度に一つのトークグループ」を備えた **Talkgroups** カードがあります。

### 言語

![Firmware page in Japanese](../assets/screens/web/firmware-ja.png)

Web インターフェースは英語、スペイン語、ポルトガル語、イタリア語、フランス語、日本語に対応しています。ブラウザの言語に従い、右上のセレクター（EN、ES、PT、IT、FR、JA）で切り替えられます。選択はそのブラウザに保存されます。

## 自分のスクリーンショット

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
