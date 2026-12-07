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

| リスト | 選択 | 接続済み |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

ノブメニュー →「Talkgroups」: 回して移動し、**押して**接続します。緑の点が、接続中のトークグループを示します。
すべて切断するには、メニュー →「Disconnect TG (4000)」を選びます。[トークグループ](talkgroups.md)を参照してください。

## ノブメニュー

| メニュー | コール中・コール後 |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| 項目 | 動作 |
|---|---|
| Link TG *n* (*callsign*) | 接続していないトークグループで局が話している間（または話した直後）に表示されます。一度押すと接続します。コール中はメニューがこの項目で開きます |
| Talkgroups | お気に入りを選んで接続します |
| Disconnect TG (4000) | ダイナミックトークグループを切断します（接続中のものを表示します。例: *Disconnect TG 724*） |
| Wi-Fi networks | 保存済みのネットワークと信号強度。押すとそのネットワークに切り替えます |
| Web page (QR code) | QR コードを表示します。スマートフォンのカメラで読み取ると Web ダッシュボードが開きます |
| Today | 日付が変わってからのコール数、通話時間、よく使われたトークグループ |
| Radio setup | 無線機に設定する内容: 周波数、カラーコード、タイムスロット、ID |
| Brightness | 明るさ: 高、中、低（保存されます） |
| Screen off | バックライトを消します。ノブを回すか押すと復帰します |
| Screen timeout | なし、1、5、15、30 分間操作がないとき（保存されます） |
| Battery saver | バッテリー駆動時は、明るさ「高」が「中」になります（保存されます。デフォルトはオン） |
| Rotate screen | 画面を 180° 回転します（保存されます） |
| Send CW ID | ホットスポットの周波数でコールサインをモールスで送信します |
| Firmware update | 新しいリリースを確認してインストールします（[アップデート](update.md)を参照）。新しいものがあるときは *Firmware update: vX ready* と表示されます |
| Restart hotspot | 確認のため 2 回押します |
| Back | メニューを閉じます（ノブの長押しでも閉じられます） |

メニューはスクロールし、右側のバーで現在位置がわかります。最後に使った項目で開き、
15 秒間操作がないと自動的に閉じます（下のページは 60 秒後に閉じます）。

## Web ページの QR コード

![QR code](../assets/screens/tft-qr.png){ width="480" }

IP アドレスを入力する必要はありません。メニューを開いて「Web page (QR code)」を選び、スマートフォンのカメラで
画面を読み取ってください。ホットスポットが自身のアクセスポイントになっている場合（初期設定時）は、先にその Wi-Fi に接続します。

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

ホットスポットに保存されているネットワーク（最大 6 つ）が表示され、使用中のものは緑で示されます。受信できるネットワークには信号強度も表示されます（受信できないときは *not seen*）。回して選び、**押す**と切り替わります。ホットスポットがそのネットワークに接続し、結果を表示します。応答がない場合は、電源投入時と同じように、保存済みのすべてのネットワークを順に試す状態に戻ります。新しいネットワークは Web ページ、コンソール、または[インストーラー](web-installer.md)で追加します。

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

現地時間の 0 時からの、コール数（そのうち自分の無線機からの数）、通話時間、最長のコール、よく使われたトークグループが表示されます。コンソールでは `today` で同じデータを取得できます。

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

無線機のチャンネルに必要なものが大きな文字で表示されます: 周波数、カラーコード、タイムスロット、最初に使うトークグループ、そして自分の DMR ID。外出先で無線機を設定するときに便利です。

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

ページを開くと、GitHub で最新のリリースを確認します。新しいものがあるときは、一度押して準備し、もう一度押してインストールします。進行状況は画面に表示され、ホットスポットは自動的に再起動します。[アップデート](update.md)を参照してください。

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
