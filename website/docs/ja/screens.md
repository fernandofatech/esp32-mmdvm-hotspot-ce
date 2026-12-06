# 画面

TFT ポケットホットスポットには五つのページがあります。**ボタン 2**（またはノブを回す）で次のページへ移動し、
**ボタン 1** で明るさを変えます。以下の画像はすべて、実機から `tools/screenshot.py` で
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

**押して**選択、回して移動、もう一度**押して**接続します。緑の点が、接続中のトークグループを示します。
どの画面でも **ボタン 2 を長押し**すると切断（4000）します。[トークグループ](talkgroups.md)を参照してください。

## Web インターフェース

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: ネットワーク、ポート、パスワード（保存後は二度と表示されません）、フォールバックマスター、オプション、
そして、お気に入り、BrandMeister カタログ、切断ボタン、「一度に一つのトークグループ」を備えた **Talkgroups** カードがあります。

## 自分のスクリーンショット

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
