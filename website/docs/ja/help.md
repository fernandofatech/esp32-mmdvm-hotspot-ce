# ヘルプとFAQ

## 質問できる場所

| やりたいこと | 行き先 |
|---|---|
| 質問する、ヒントを共有する | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| 不具合を報告する | [新しいissue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| 機能を提案する | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| 作ったものを紹介する | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| セキュリティ上の問題を報告する | [非公開アドバイザリ](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

どの言語でも歓迎します。`diag` の出力(USBコンソール、または[オンラインインストーラー](web-installer.md)の **Run diag**)を添付していただくと、ほとんどの質問が一度で解決します。

不具合を報告するときは、サポートファイルを添付してください：**情報 → システムステータス → 診断 → サポートファイルをダウンロード**（またはコンソールの `support`）。バージョン、`diag`、`stats`、設定、最近のログが入っていて、パスワードはすべて除かれています（[診断](diagnostics.md)）。

## よくある質問

??? question "対応しているDMRネットワークは何ですか?"
    BrandMeister、TGIF、FreeDMR、ADN Systems、DMR+(IPSC2)、SystemX(FreeSTAR)、XLXリフレクターに対応しています。
    いずれも同じHomebrewプロトコルを使います。これまでに実際の運用で最も多くテストされているのはBrandMeisterです。
    ほかのネットワークからの報告もお待ちしています。[ネットワーク](networks.md)をご覧ください。

??? question "これは公式のファームウェアですか?"
    いいえ。PD2EMCとPD8JOの成果をもとにしたコミュニティ版であり、二人はこの版に責任を負いません。
    この版の問題は、二人ではなく当プロジェクトのissueにお寄せください。

??? question "IPアドレスを知らなくてもダッシュボードを開けますか?"
    ノブを押して「Web page (QR code)」を選び、スマートフォンのカメラで画面を読み取ってください。
    アドレスは Status ページ（ノブを回して表示）と `http://<hostname>.local/` にも表示されます。

??? question "電源を入れても画面が暗いままです"
    ノブを回すか押してください。画面が消えている（メニュー →「Screen off」）か、スリープ中（「Screen timeout」）の可能性があります。
    ノブのアップデート前のバージョンでは、コールドスタート後に次に電源を入れ直すまで画面が暗いままになることもありました。
    ファームウェアを更新してください。ホットスポットが動いているのに画面が真っ暗になる場合は、
    [トラブルシューティング](troubleshooting.md)を参照してください（v2026.12.07.3 で修正）。

??? question "ファームウェアを更新するには?"
    ホットスポット自身で更新できます。パソコンは不要です。ノブを押して *Firmware update*、または Web の *Firmware* ページ、
    またはコンソールの `update install` を使います。[アップデート](update.md)をご覧ください。

??? question "Webページを自分の言語で表示できますか?"
    はい。英語、スペイン語、ポルトガル語、イタリア語、フランス語、日本語、オランダ語、簡体字中国語に対応しています。すべてのページの右上にあるセレクターを使ってください。
    デフォルトではブラウザの言語に従います。

??? question "自宅のWi-Fiとスマートフォンのテザリングを切り替えるには?"
    両方を保存してください(Web の *WiFi Config*、コンソールの `wifi add`、またはインストーラー)。外出先では、ホットスポットが受信できるほうを自動で見つけます。
    どちらかに固定したいときは、ノブを押して *Wi-Fi networks* を選び、そのネットワークを押してください。

??? question "手持ちの無線機で使えますか?"
    DMR(Tier II)の無線機であれば使えます。ホットスポットの周波数、同じカラーコード、**タイムスロット2**でシンプレックスのチャンネルを設定してください。

??? question "シンプレックスですか、デュプレックスですか?どのタイムスロットですか?"
    対応しているハットはシンプレックス(ADF7021を1つ搭載したMMDVM_HS)のため、ホットスポットはタイムスロット2で動作します。

??? question "D-Star、YSF、P25、NXDNはどうですか?"
    YSF (System Fusion)、D-Star、P25、NXDNは使えます。画面、Webページ、コンソールでアクティブモードに選び、
    リフレクターまたはトークグループを選んでください([YSF](networks.md#ysf-system-fusion)、
    [D-Star](networks.md#d-star)、[P25](networks.md#p25)、[NXDN](networks.md#nxdn)参照)。
    同時に有効なモードは1つで、切り替えに再起動は不要です。
    4 つのモードのネットワーク側は試験済みですが、YSF、D-Star、P25、NXDN 無線機からの送信はまだ実際の電波で試験していません。結果の報告を歓迎します。

??? question "無線機を使わずにトークグループを切り替えるには?"
    画面(TALKGROUPSページ)、Webページ、またはコンソールで `tg 91` を実行してください。すべて解除するには、ノブを押して「Disconnect TG (4000)」を選びます。
    [Talkgroups](talkgroups.md)をご覧ください。

??? question "トークグループをリンクしたのに、しばらくすると無音になりました"
    ダイナミックトークグループは、そのトークグループで送信しない状態がしばらく続くと失効します(時間はネットワークが決めます)。
    もう一度リンクするか、ネットワークのセルフケアページでスタティックに設定してください。

??? question "工場出荷時のファームウェアに戻せますか?"
    はい。[オンラインインストーラー](web-installer.md)の *Factory firmware* を使います。
    または両方をインストールしたままにして、`tools/slot.py` で切り替えることもできます([インストール](install.md#3-keep-the-factory-firmware-dual-boot))。

??? question "アップデートすると設定は消えますか?"
    *Erase device* を選ばない限り、消えません。Webアップデート(*Firmware*)と
    `write_flash 0x10000 <board>-app.bin` では設定が保持されます。

??? question "スマートフォンのテザリングは使えますか?"
    はい。6つのWi-Fiネットワークのひとつとして保存してください。iPhoneでは *Maximise Compatibility*(2.4 GHz)をオンにします。
    ホットスポットは保存済みのネットワークを順番に試します。

??? question "同じDMR IDで2台のホットスポットを使っています"
    それぞれに異なるESSIDを設定してください(`set essid 1`、`set essid 2`)。そうしないと、ネットワークがどちらか一方を切断します。

??? question "どの周波数を使えばよいですか?"
    お住まいの国のバンドプランでホットスポットに許可されていて、リピーターの入力周波数や衛星のセグメントから離れた周波数を使ってください。
    不明な場合は、各国の協会にお問い合わせください。

??? question "バッテリーはどのくらい持ちますか?"
    バッテリーと使い方によります。`balanced` プロファイル(デフォルト)と画面の明るさを下げることが役立ちます。
    [電源とバッテリー](power.md)をご覧ください。

??? question "このファームウェアを使ったホットスポットを販売できますか?"
    PD2EMCとPD8JOの書面による同意がない限りできません。ライセンスは非商用です。
    [クレジットとライセンス](credits.md)をご覧ください。

まだ解決しませんか?[トラブルシューティング](troubleshooting.md)と[診断](diagnostics.md)をご覧のうえ、
[Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a)でご質問ください。
