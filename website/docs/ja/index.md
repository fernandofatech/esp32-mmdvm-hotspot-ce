---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot: Community Edition

ポケットに入る DMR ホットスポット。MMDVM_HS ハット（ADF7021）を載せた ESP32、Wi-Fi、バッテリー、
1.9 インチの画面を備えています。この**コミュニティエディション**は、**PD2EMC & PD8JO** による
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) をベースに、
すべての Homebrew DMR ネットワークへの対応、ホットスポット自身によるトークグループ操作、より良いネットワーク音声、
そしてはるかに詳しい診断機能を加えたものです。

!!! note "PU4BLA を偲んで"
    このエディションは Gustavo（PU4BLA、Silent Key, 2024）に捧げます。彼の動画は、ブラジルの無線家の一世代に MMDVM ホットスポットの作り方と DMR の使い方を教えてくれました。[追悼ページを読む](in-memory.md)。

!!! info "公式版ではありません"
    このエディションはコミュニティが保守しています（主なコントリビューター: PU2TQF）。
    元のソフトウェアに関するすべての功績は PD2EMC & PD8JO にあります。このエディションの問題は、元の作者ではなく
    [こちらの issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) へ報告してください。

!!! tip "最初の正式リリース v2026.12.07.3 の新機能（ユーザーのリクエストによる）"
    BrandMeister の全トークグループを画面に表示、ノブでトークグループ番号を入力、そして個別呼出モード（まだ実際の電波で試験していません）。詳しくは [トークグループ](talkgroups.md) をご覧ください。Web ページから自分の起動画面を設定することもできます。詳しくは [画面](screens.md) をご覧ください。

[オンラインインストーラー](web-installer.md){ .md-button .md-button--primary }
[インストール](install.md){ .md-button }
[最初のセットアップ](setup.md){ .md-button }


## ビデオチュートリアル

<video controls preload="none" poster="../assets/video/tutorial-poster-ja.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-ja.mp4"></video>

日本語ナレーション、字幕付き。英語、スペイン語、ポルトガル語、イタリア語、フランス語版もあります。

新機能と、機能ごとの短い動画: [動画](videos.md)。

## できること

<div class="grid cards" markdown>

-   :material-access-point-network: **すべての Homebrew ネットワーク**

    BrandMeister、TGIF、FreeDMR、ADN Systems、DMR+（IPSC2）、SystemX、XLX に対応し、それぞれに合ったポート、
    パスワード、オプションを設定でき、フォールバックマスターも使えます。

-   :material-swap-horizontal: **無線機を使わないトークグループ操作**

    ホットスポットからトークグループを接続・切断できます。画面ではお気に入りと BrandMeister 全リスト、
    ノブでの番号入力、個別呼出モード。Web ページでは国別のリスト、そして「一度に一つのトークグループ」。

-   :material-waveform: **クリアなネットワーク音声**

    音声フレームはモデム自身のペースで無線機へ送られ、ネットワークのストリームは一度に一つだけ。
    途切れたりロボットのようになったりする音声はもうありません。

-   :material-stethoscope: **診断**

    マスターまでの ping 時間、ログイン拒否の理由、音声のアンダーラン、Wi-Fi の品質、メモリ。
    シリアルコンソールの `diag` と `stats` で確認できます。

-   :material-console: **シリアルコンソール**

    Web インターフェースなしで、USB 経由で Wi-Fi、コールサイン、周波数、ネットワークを設定できます。

-   :material-battery-charging: **バッテリーにやさしい**

    何も起きていない間は CPU が低速になり、Wi-Fi がスリープします。

-   :material-knob: **すべてノブで操作**

    トークグループ、聞こえた局へのリンク、Wi-Fiネットワーク、今日、無線機の設定、WebページのQRコード、明るさなど。

-   :material-image-edit: **自分だけの起動画面**

    起動時にコールサインや画像を表示。Web ページから設定します（ユーザーの要望による機能）。

-   :material-cloud-download: **オンライン更新**

    ノブやWebページから、ホットスポットが最新リリースを自分でインストールします。設定はそのままです。

-   :material-translate: **6つの言語**

    Webインターフェースとドキュメントは英語、スペイン語、ポルトガル語、イタリア語、フランス語、日本語に対応。

</div>

## 対応ハードウェア

| ボード | ディスプレイ | ビルド |
|---|---|---|
| 市販のポケットホットスポット（内蔵は LilyGO **T-Display-S3**、MMDVM_HS_Hat、バッテリー） | 1.9 インチ ST7789 TFT 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT（MMDVM_HS） | 0.96 インチ SSD1306 OLED | `eth-elite` |

## ライセンス

免許を持つアマチュア無線家が、非商用で使う場合は無料です。PD2EMC と PD8JO の書面による同意なしの
**商用利用は禁止**です（このファームウェアを搭載した機器の販売、インストールやサポートの有償提供など）。
[クレジットとライセンス](credits.md)を参照してください。
