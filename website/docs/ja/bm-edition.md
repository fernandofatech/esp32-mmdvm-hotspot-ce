---
description: "このプロジェクトでいちばんシンプルな版：BrandMeister の DMR だけ。"
title: BrandMeister Edition
---

# BrandMeister Edition

**BrandMeister の DMR だけ**を使う人のための、いちばんシンプルで軽い版です。中身は同じファーム
ウェアで、選択肢を減らしています。メニューで迷うことがありません。

| | Community Edition | BrandMeister Edition |
|---|---|---|
| BrandMeister の DMR | あり | あり |
| ほかの DMR ネットワーク (TGIF、FreeDMR、ADN、DMR+、SystemX) と XLX | あり | なし |
| D-Star、M17、C4FM/YSF、P25、NXDN、C4FM→DMR | あり | なし |
| Wi-Fi、Web ページ、オンライン更新、トークグループ、BrandMeister ライブ、地図、MQTT、Telegram、APRS、POCSAG、バッテリー | あり | あり |
| ファームウェアのサイズ (TFT 付きポケットホットスポット) | 3.09 MB | 2.96 MB |

## 記念オープニング

起動すると、BrandMeister Edition はネットワークへの小さなトリビュートを流します。2014 年に BrandMeister が始まってからの年数 (ビルド日から数えるので、リリースごとに自動で増えます)、マスターサーバーと世界中で稼働中のレピーター・ホットスポット、そして BrandMeister の豆知識です。ボタン 3 回でリカバリーに入れるのは、いつもの起動と同じです。コミュニティによる非公式のトリビュートです。

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## 同じコード、すべての更新

BrandMeister Edition は毎回のリリースで Community Edition と同じコードからビルドされます。修正も新機能も同じ日に両方に入り、BrandMeister 以外の部分だけが外れます。

## インストール

[オンラインインストーラー](web-installer.md)で **BrandMeister Edition** を選びます。今のところ
TFT 付きポケットホットスポット (T-Display-S3) 用だけです。

Community Edition で動いているホットスポットなら、**ファームウェア更新 › エディション: BrandMeister** でバージョンを選び、2 回押すだけです。ケーブルは不要です。

## 更新

オンライン更新でも同じ版のままです。BrandMeister Edition のホットスポットは各リリースから
`tdisplay-s3-bm-app.bin` をダウンロードします。画面のバージョンの横に **BM** と出て、コンソールの
`status` には `"edition":"BrandMeister Edition"` と出ます。

## 全機能のエディションに戻す

ホットスポットで **ファームウェア更新 › エディション: Community** を選び、バージョンを選んで 2 回押します。Web インストーラーで *Community Edition* を入れても戻せます。本体を消去しない限り設定は残ります。

ホットスポットの Web ページからも: **System › Firmware**。BrandMeister Edition では **Install the Community Edition (complete)** ボタン付きのお知らせが出て、押すと最新の完全版を一度でインストールします。
