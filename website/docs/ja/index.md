---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot: Community Edition

ポケットに入る DMR、YSF、D-Star、P25、NXDN ホットスポット。MMDVM_HS ハット（ADF7021）を載せた ESP32、Wi-Fi、バッテリー、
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

!!! tip "v2026.12.07.4 の新機能（ユーザーのリクエストによる）"
    DMR に加えて YSF、D-Star、P25、NXDN に対応（同時に 1 モード）。詳しくは [ネットワーク](networks.md#ysf-system-fusion) をご覧ください。BM LIVE と BrandMeister / TGIF マネージャーは [画面](screens.md#bm-live) と [トークグループ](talkgroups.md#bm-manager) を、プロファイル、BER による校正、無線機からのリモート操作、ジッターテスト、サポートファイル、ライブ通話ページ、APRS-IS は [変更履歴](changelog.md) をご覧ください。新しいモードの無線機側、BER による校正、リモート操作、BrandMeister / TGIF マネージャーはまだ実際の電波で試験していません。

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

-   :material-radio-handheld: **DMR、YSF、D-Star、P25、NXDN**

    同時に有効な音声モードは 1 つで、ノブ、Web ページ、コンソールから再起動なしで切り替え。DMR に加えて
    YSF、D-Star（DCS、XLX、XRF）、P25、NXDN のリフレクターに対応（ユーザーの要望による機能）。

-   :material-broadcast: **BM LIVE と BrandMeister マネージャー**

    いま BrandMeister でアクティブなトークグループを表示し、押すと接続。BrandMeister と TGIF の
    スタティックトークグループを、自分の API キーでホットスポットから操作（ユーザーの要望による機能）。

-   :material-swap-horizontal: **無線機を使わないトークグループ操作**

    ホットスポットからトークグループを接続・切断できます。画面ではお気に入りと BrandMeister 全リスト、
    ノブでの番号入力、個別呼出モード。Web ページでは国別のリスト、そして「一度に一つのトークグループ」。

-   :material-waveform: **クリアなネットワーク音声**

    音声フレームはモデム自身のペースで無線機へ送られ、ネットワークのストリームは一度に一つだけ。
    途切れたりロボットのようになったりする音声はもうありません。

-   :material-stethoscope: **診断**

    マスターまでの ping 時間、ログイン拒否の理由、音声のアンダーラン、Wi-Fi の品質、メモリ。
    シリアルコンソールの `diag` と `stats` で確認できます。
    わかりやすい判定付きのネットワークのジッターテストと、パスワードをすべて取り除いたサポートファイル
    （ユーザーの要望による機能）。

-   :material-console: **シリアルコンソール**

    Web インターフェースなしで、USB 経由で Wi-Fi、コールサイン、周波数、ネットワークを設定できます。

-   :material-battery-charging: **バッテリーにやさしい**

    何も起きていない間は CPU が低速になり、Wi-Fi がスリープします。

-   :material-knob: **すべてノブで操作**

    トークグループ、聞こえた局へのリンク、Wi-Fiネットワーク、今日、無線機の設定、WebページのQRコード、明るさなど。

-   :material-image-edit: **自分だけの起動画面**

    起動時にコールサインや画像を表示。Web ページから設定します（ユーザーの要望による機能）。

-   :material-folder-account: **プロファイル**

    場所ごとのネットワークと無線の設定を最大 5 つ保存し、ノブから再起動なしで読み込み（ユーザーの要望による機能）。

-   :material-tune-vertical: **校正とリモート操作**

    無線機の BER を見ながらノブでモデムを校正。無線機からの個別呼出でホットスポットを操作（ユーザーの要望による機能）。

-   :material-account-voice: **ライブ通話と APRS-IS**

    話している局をタブレットやスマートフォンに全画面で表示。インターネット経由で APRS の地図に位置を表示
    （ユーザーの要望による機能）。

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
