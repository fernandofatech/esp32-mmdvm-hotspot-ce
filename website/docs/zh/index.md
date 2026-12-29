---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-home" markdown>

<section class="ce-hero2" aria-labelledby="ce-title" markdown>
<canvas class="ce-hero2__bg" aria-hidden="true"></canvas>
<div class="ce-hero2__grid" markdown>
<div class="ce-hero2__text" markdown>
<p class="ce-kicker"><span class="ce-live"></span>面向业余无线电热点的社区固件</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">一台装得进口袋的热点，让你的电台接入各种数字语音网络。</p>
<p class="ce-hero2__pitch">基于 ESP32-S3 的 DMR、YSF、D-Star、P25、NXDN 和 M17 热点，配有小彩屏和旋钮。它支持所有 Homebrew DMR 网络，用浏览器安装，大约一分钟即可完成。</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: 在浏览器中安装](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: 快速入门](quickstart.md){ .md-button }
[:material-play-circle: 观看概览视频](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>持照业余无线电爱好者免费使用</li><li>无需树莓派</li><li>八种语言</li><li>社区项目</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="热点的屏幕，轮流显示固件的真实截图">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="TG 91 上的 DMR 通话" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-en.png" data-cap="屏幕支持八种语言" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="已连接到 BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu.png" data-cap="切换模式无需重启" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="DMR 模式下的 XLX 反射器" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="电台设置：照着写入信道" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="在线更新，稳定版或 beta 版" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="开机显示你的呼号" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>TG 91 上的 DMR 通话</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">种语音模式，一台热点</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">个 DMR 网络，直接选用</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">种语言，屏幕和网页都支持</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>分钟</small></span><span class="ce-counter__l">在浏览器中完成安装</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">概览</p>
<h2>看看它的全部功能</h2>
<p>由 PU2TQF 解说，配有字幕：安装、设置、网络、通话组、各个屏幕、在线更新、电池、诊断和各种语音模式。</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="看看它的全部功能">
<button type="button" aria-selected="true" data-src="../assets/video/completo-en.mp4" data-poster="../assets/video/completo-poster-en.jpg" data-cap="一个视频看完所有功能，已更新，涵盖语音模式、FCS 房间、DMR 上的 XLX、C4FM &gt; DMR、BM LIVE、配置档案和校准。">完整概览 <small>11 分钟</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/guia-en.mp4" data-poster="../assets/video/guia-poster-en.jpg" data-cap="设备的外观和内部、所有 DMR 网络、五种语音模式，以及 TG 91 上的一次真实通话。">完整指南 <small>11 分钟</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/pocket-en.mp4" data-poster="../assets/video/pocket-poster-en.jpg" data-cap="为什么要做这块开源板、它内部如何工作，并配有由真实设计文件生成的 3D 渲染图。">CE Pocket 开发板 <small>5 分钟</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/completo-poster-en.jpg" src="../assets/video/completo-en.mp4"></video>
<p class="ce-player__cap">一个视频看完所有功能，已更新，涵盖语音模式、FCS 房间、DMR 上的 XLX、C4FM &gt; DMR、BM LIVE、配置档案和校准。</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[全部视频，以及每项功能的短视频 :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">使用流程</p>
<h2>从开箱到第一次通话，只要三步</h2>
<p>不需要树莓派，不需要 SD 卡镜像，也不需要命令行。</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>在浏览器中安装</h3>

用 USB 线把热点接到电脑，在 Chrome 或 Edge 中打开[网页安装器](web-installer.md)，点击安装。大约需要一分钟。

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi 和呼号</h3>

安装器会询问你的 Wi-Fi（也可以用手机连接 `MMDVM-Setup`）。在热点的网页上填写呼号、DMR ID 和频率，再选择一个网络：端口和密码会自动填好。[首次设置](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>给电台写频，开始通话</h3>

写入一个信道：热点的频率、色码 1、时隙 2。呼叫回声测试 Parrot（9990），就能听到自己的声音。[快速入门](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">语音模式</p>
<h2>不管你用什么电台，这里都有适合它的模式</h2>
<p>热点同一时间运行一种模式，可通过旋钮、网页或控制台切换，大约一秒完成，无需重启。每种模式都有一个 wiki 页面，介绍它的历史、电台、网络和分步设置方法。</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>通话组和 XLX</strong><span class="ce-mode__d">任何 DMR 电台。BrandMeister、TGIF、FreeDMR 和所有 Homebrew 网络，还有 XLX 模块。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>YSF 反射器和 FCS 房间</strong><span class="ce-mode__d">Yaesu System Fusion 电台：FT5D、FT3D、FTM-300D、FT-70D 等。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX、DCS 和 XRF</strong><span class="ce-mode__d">Icom D-STAR 电台：ID-52、ID-50、IC-705、IC-9700 等。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>P25 反射器</strong><span class="ce-mode__d">Phase 1 电台，多为二手公共安全用机。反射器编号就是通话组。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>NXDN 反射器</strong><span class="ce-mode__d">Kenwood NXDN 和 Icom IDAS 电台，使用 NXDN 4800。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>开放的模式</strong><span class="ce-mode__d">Codec 2 和 M17 反射器，模块 A 到 Z，带有回声和 Parrot 测试。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>跨模式</strong><span class="ce-mode__d">处于 DN 模式的 Yaesu 电台可以在 DMR 通话组上通话，就像 Pi-Star 上的 YSF2DMR。</span><span class="ce-mode__go">阅读 wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>选哪种模式、哪种电台？</strong><span class="ce-mode__d">从你手上的电台开始看。wiki 里还有现成的写频文件 (codeplug)。</span><span class="ce-mode__go">打开 wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">网络</p>
<h2>各个网络的参数都已填好</h2>
<p>所有 Homebrew DMR 网络使用同一种协议，所以热点连接它们的方式都一样。从列表中选择一个主服务器，端口和公共密码会自动填好。</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">DMR 网络</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

还支持备用主服务器。用你的 API 密钥即可在热点上管理 BrandMeister 和 TGIF 的静态通话组；BM LIVE 显示此刻活跃的通话组，按下即可加入。[网络](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">其他模式的反射器</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

从内置列表中选择、保存收藏，或用旋钮输入编号。[语音模式](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">还有</p>
<h2>为日常使用而做</h2>
<p>其中大部分功能来自用户的建议。</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>不用电台也能切换通话组</h3>
<p>收藏、完整的 BrandMeister 列表、用旋钮输入通话组、私人呼叫，还可以连接到你正在听的电台所在的通话组。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>在屏幕上显示 BrandMeister 此刻活跃的通话组。按下即可连接。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>在线更新</h3>
<p>稳定版或 beta 通道，用旋钮或网页操作。设置会保留，也可以退回到较早的版本。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>清晰的网络音频</h3>
<p>语音帧按调制解调器自身的节奏送到电台，每次只处理一路网络语音流。声音不再断续，也没有机器人音。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>通过 DMR 收发 SMS 和 GPS <span class="ce-new">新</span></h3>
<p>和 Pi-Star 一样，数据呼叫可以直接通过：BrandMeister 短信，以及发往 APRS 的 GPS 位置。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>诊断</h3>
<p>到主服务器的 ping、登录被拒的原因、音频欠载、Wi-Fi 质量、抖动测试，以及不含密码的支持文件。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>配置档案</h3>
<p>最多五个配置档案，保存每个地点的网络和电台设置，用旋钮加载，无需重启。</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>省电</h3>
<p>空闲时 CPU 降频，Wi-Fi 休眠。电池耗尽时，热点会正常关机。</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">硬件</p>
<h2>成品、自己组装，或者开源板</h2>
<p>热点由一块带彩屏的 ESP32-S3 和一个 MMDVM_HS 调制解调器组成，后者与 Pi-Star 热点使用的调制解调器相同。选择适合你的方式。</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">已售罄</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>成品口袋热点</strong><span>1.9&quot; 屏幕、旋钮和电池。AliExpress 上已售罄，但有很多台每天都在运行这个固件。</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">DIY</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>用零件自己组装</strong><span>一块 LilyGO T-Display-S3、一个 MMDVM_HS 单工调制解调器和八根线。旋钮和电池可选。</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">原型</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>由本社区设计的开源板：所有元件都在一块 84 x 40 mm 的板上，由工厂焊接。尚未制作实物。</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">设计</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>成本最低的方案：在一块简单的通孔板上装三个现成模块。约 24 到 45 美元。</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">设计</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>放在桌面上的 4&quot; 触摸屏热点，用现成模块和跳线搭建。不需要订制电路板。</span></span></a>
</div>
<div class="ce-more" markdown>

它也能在配有 JumboSPOT 和 0.96" OLED 的 ETH-Elite ESP32-S3 上运行。购物清单和接线：[自己组装](hardware.md)。

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">树莓派</p>
<h2>已经有 Pi-Star 或 WPSD 热点了？</h2>
<p>QRV 是面向树莓派加 MMDVM 扩展板的姊妹项目：电台风格的网页面板，支持包括 M17 在内的所有模式、C4FM 到 DMR 的跨模式，还能在浏览器中更新调制解调器固件。它与 Pi-Star / WPSD 并存安装，一条命令即可切换回去。</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="qrv/"><span class="ce-hwcard__img"><span class="ce-badge">QRV</span><img src="../assets/qrv/panel.jpg" alt="" width="1600" height="900" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>面向树莓派的 QRV Hotspot</strong><span>同一个社区，同样的语言，用你已有的硬件。自由软件 (GPL)。</span></span></a>
</div>
<div class="ce-more" markdown>

[了解 QRV](qrv.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">已在空中运行</p>
<h2>不是停留在纸面上的项目</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="运行社区版并连接 BrandMeister 的口袋热点" width="937" height="1000" loading="lazy" decoding="async"><figcaption>运行社区版并连接 BrandMeister 的口袋热点</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="同一台热点放在 3D 打印的支架上，正在发射一次通话" loading="lazy" decoding="async"><figcaption>同一台热点放在 3D 打印的支架上，正在发射一次通话（呼叫方的信息已模糊处理）</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

这款成品口袋热点在 AliExpress 上已经售罄，但许多买到它的爱好者如今每天都在运行这个固件，他们分布在巴西、欧洲、美国、印度等地；还有人用零件或本项目的开源板自己组装。

Bahia K9 (PY6MCD) 每天都在用装有这个固件的口袋热点。他的视频：

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>骑着摩托车，在路上</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>在家里，来自世界各地的通话</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>菜单，以及用电台做回声测试</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>M0FXB 手中的口袋热点，运行原版固件</figcaption></figure>
</div>

视频由 Bahia K9 拍摄。更多内容见他的 Instagram：[骑着摩托车，在路上](https://www.instagram.com/reel/DgvMBGiK17c/)、[在家里，来自世界各地的通话](https://www.instagram.com/reel/Dgu53ZMKkiJ/)、[菜单，以及用电台做回声测试](https://www.instagram.com/reel/Dgq2TM8OKRO/)。
{: .ce-use__credit }

视频由 M0FXB (HamTech) 拍摄，发布于 [YouTube](https://youtube.com/shorts/y2wPYk4XM8g)：同一款口袋热点，运行 PD2EMC 和 PD8JO 的原版 ESP32 MMDVM Hotspot 固件。
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">新内容</p>
<h2>最新版本</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>要求严格的电台也能收到网络音频</strong><span>网络通话现在可以到达 TYT MD380 等电台，像 MMDVMHost 那样使用移动台同步。</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>通过 DMR 收发 SMS 和 GPS</strong><span>BrandMeister 短信和发往 APRS 的 GPS 可以通过热点，另外新增了发射时间限制。</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>开放的数字语音模式，通过 M17 反射器使用，带有回声和 Parrot 测试。</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>荷兰语和 BrandMeister Edition</strong><span>屏幕支持七种语言，并推出最轻量的版本：仅支持 BrandMeister 上的 DMR。</span></li>
</ol>
<div class="ce-more" markdown>

[完整更新日志 :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">致谢</p>
<h2>建立在前人的工作之上，与社区共同完成</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

致谢
{: .ce-credits__title }

原版软件 [ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) 由 **PD2EMC (Einstein) 和 PD8JO** 开发。没有他们的工作就没有这个版本，他们的署名保留在代码、网页和开机画面中。

社区版：主要贡献者 **PU2TQF**。原作者 PD2EMC (Einstein) 也为这个版本提供想法和测试。同时感谢 CA6JAU（MMDVM_HS 固件）、G4KLX（MMDVMHost 和 DMRGateway）以及各网络的团队。

这不是官方版本：这个版本的问题请提交到[我们的 issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)，不要找原作者。[致谢与许可证](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

纪念 PU4BLA
{: .ce-credits__title }

谨以此版本献给 Gustavo，PU4BLA（Silent Key，2024）。他的视频教会了一代巴西爱好者组装 MMDVM 热点和使用 DMR。[阅读纪念文章](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">与社区共同完成</p>

问题报告、在其他网络上的测试、翻译、其他开发板的照片，都很有帮助。大部分新功能来自用户的建议。

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: 报告问题](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: 如何参与贡献](contributing.md){ .md-button }
[:material-map-marker-radius: 社区地图](map.md){ .md-button }

</div>
</div>

持照业余无线电爱好者可免费用于非商业用途。未经 PD2EMC 和 PD8JO 书面同意，**不得用于商业用途**（销售装有此固件的设备，或对安装、技术支持收费）。参见[致谢与许可证](credits.md)。
{: .ce-license }

</section>

</div>
