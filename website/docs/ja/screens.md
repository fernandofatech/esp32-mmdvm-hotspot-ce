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

![Menu](../assets/screens/tft-menu.png){ width="480" }

| 項目 | 動作 |
|---|---|
| Talkgroups | お気に入りを選んで接続します |
| Disconnect TG (4000) | ダイナミックトークグループを切断します（接続中のものを表示します。例: *Disconnect TG 724*） |
| Web page (QR code) | QR コードを表示します。スマートフォンのカメラで読み取ると Web ダッシュボードが開きます |
| Brightness | 明るさ: 高、中、低（もう一度押すと切り替わります） |
| Screen off | バックライトを消します。ノブを回すか押すと復帰します |
| Screen timeout | なし、1、5、15、30 分間操作がないとき（保存されます） |
| Rotate screen | 画面を 180° 回転します（保存されます） |
| Send CW ID | ホットスポットの周波数でコールサインをモールスで送信します |
| Restart hotspot | 確認のため 2 回押します |
| Back | メニューを閉じます（ノブの長押しでも閉じられます） |

メニューはスクロールし、右側のバーで現在位置がわかります。最後に使った項目で開き、
15 秒間操作がないと自動的に閉じます。

## Web ページの QR コード

![QR code](../assets/screens/tft-qr.png){ width="480" }

IP アドレスを入力する必要はありません。メニューを開いて「Web page (QR code)」を選び、スマートフォンのカメラで
画面を読み取ってください。ホットスポットが自身のアクセスポイントになっている場合（初期設定時）は、先にその Wi-Fi に接続します。

## Web インターフェース

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: ネットワーク、ポート、パスワード（保存後は二度と表示されません）、フォールバックマスター、オプション、
そして、お気に入り、BrandMeister カタログ、切断ボタン、「一度に一つのトークグループ」を備えた **Talkgroups** カードがあります。

## 自分のスクリーンショット

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
