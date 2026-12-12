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
<p class="ce-kicker"><span class="ce-live"></span>Firmware da comunidade para hotspots de radioamador</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">O seu rádio em todas as redes de voz digital, num hotspot que cabe no bolso.</p>
<p class="ce-hero2__pitch">Um hotspot DMR, YSF, D-Star, P25, NXDN e M17 num ESP32-S3 com uma tela colorida pequena e um knob. Funciona com todas as redes DMR Homebrew e se instala pelo navegador em mais ou menos um minuto.</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: Instalar pelo navegador](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Primeiros passos](quickstart.md){ .md-button }
[:material-play-circle: Ver o vídeo completo](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>Grátis para radioamadores</li><li>Sem Raspberry Pi</li><li>Sete línguas</li><li>Projeto da comunidade</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="A tela do hotspot, passando por capturas reais do firmware">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="Uma chamada DMR no TG 91" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-pt.png" data-cap="Sete línguas na tela" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="Conectado na BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu-pt.png" data-cap="Troca de modo sem reiniciar" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="Um refletor XLX no DMR" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="Ajuste do rádio: programe o seu canal" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="Atualização online, estável ou beta" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="O seu indicativo ao ligar" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>Uma chamada DMR no TG 91</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">modos de voz num hotspot só</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">redes DMR prontas para escolher</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">línguas na tela e na web</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">para instalar, pelo navegador</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">Visão geral</p>
<h2>Veja tudo o que ele faz</h2>
<p>Narrado por mim, PU2TQF, com legendas: instalação, configuração, redes, talkgroups, as telas, atualização online, bateria, diagnóstico e os modos de voz.</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="Veja tudo o que ele faz">
<button type="button" aria-selected="true" data-src="../assets/video/completo-pt.mp4" data-poster="../assets/video/completo-poster-pt.jpg" data-cap="Todas as funções num vídeo só, atualizado com os modos de voz, as salas FCS, XLX no DMR, C4FM &gt; DMR, BM LIVE, perfis e calibração.">Vídeo completo <small>11 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/guia-pt.mp4" data-poster="../assets/video/guia-poster-pt.jpg" data-cap="O aparelho por fora e por dentro, todas as redes DMR, os cinco modos de voz e uma chamada real no TG 91.">Guia completo <small>11 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/pocket-pt.mp4" data-poster="../assets/video/pocket-poster-pt.jpg" data-cap="Por que a placa aberta existe e como ela funciona por dentro, com renders 3D dos arquivos reais do projeto.">A placa CE Pocket <small>5 min</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/completo-poster-pt.jpg" src="../assets/video/completo-pt.mp4"></video>
<p class="ce-player__cap">Todas as funções num vídeo só, atualizado com os modos de voz, as salas FCS, XLX no DMR, C4FM &gt; DMR, BM LIVE, perfis e calibração.</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[Todos os vídeos, e um vídeo curto por função :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Como funciona</p>
<h2>Da caixa até o primeiro QSO em três passos</h2>
<p>Sem Raspberry Pi, sem gravar cartão SD, sem linha de comando.</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Instale pelo navegador</h3>

Ligue o hotspot no computador com um cabo USB, abra o [instalador online](web-installer.md) no Chrome ou no Edge e clique em Instalar. Leva cerca de um minuto.

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi e indicativo</h3>

O instalador pede o seu Wi-Fi (ou entre na rede `MMDVM-Setup` pelo celular). Na página web do hotspot, coloque seu indicativo, seu ID DMR e a frequência, e escolha uma rede: porta e senha vêm preenchidas. [Primeira configuração](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Programe o rádio e fale</h3>

Um canal na frequência do hotspot, color code 1, time slot 2. Chame o Parrot (9990) para ouvir a própria voz. [Primeiros passos](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Modos de voz</p>
<h2>Qualquer que seja o seu rádio, tem modo para ele aqui</h2>
<p>O hotspot roda um modo por vez e troca em cerca de um segundo, pelo knob, pela página web ou pelo console, sem reiniciar. Cada modo tem uma página na wiki: a história, os rádios, as redes e a configuração passo a passo.</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>Talkgroups e XLX</strong><span class="ce-mode__d">Qualquer rádio DMR. BrandMeister, TGIF, FreeDMR e todas as redes Homebrew, além dos módulos XLX.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>Refletores YSF e salas FCS</strong><span class="ce-mode__d">Rádios Yaesu System Fusion: FT5D, FT3D, FTM-300D, FT-70D e outros.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX, DCS e XRF</strong><span class="ce-mode__d">Rádios Icom D-STAR: ID-52, ID-50, IC-705, IC-9700 e outros.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>Refletores P25</strong><span class="ce-mode__d">Rádios fase 1, muitas vezes rádios usados de segurança pública. O número do refletor é o talkgroup.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>Refletores NXDN</strong><span class="ce-mode__d">Rádios Kenwood NXDN e Icom IDAS, em NXDN 4800.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>O modo aberto</strong><span class="ce-mode__d">Codec 2 e os refletores M17, módulos de A a Z, com teste de eco e Parrot.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>Modo cruzado</strong><span class="ce-mode__d">Um rádio Yaesu em DN fala num talkgroup DMR, como o YSF2DMR de um Pi-Star.</span><span class="ce-mode__go">Ler na wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>Qual modo, qual rádio?</strong><span class="ce-mode__d">Comece pelo rádio que você tem. A wiki também tem codeplugs prontos.</span><span class="ce-mode__go">Abrir a wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Redes</p>
<h2>Todas as redes, já preenchidas</h2>
<p>Todas as redes DMR Homebrew falam o mesmo protocolo, então o hotspot se conecta a todas do mesmo jeito. Escolha um master na lista: a porta e a senha pública vêm preenchidas.</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">Redes DMR</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

E um master reserva. Talkgroups estáticos na BrandMeister e no TGIF pelo próprio hotspot, com a sua chave de API, e o BM LIVE: os talkgroups ativos agora, aperte para entrar. [Redes](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">Refletores dos outros modos</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

Escolha nas listas que já vêm no hotspot, guarde favoritos ou digite um número com o knob. [Modos de voz](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">E também</p>
<h2>Feito para o dia a dia</h2>
<p>A maior parte disto veio de pedidos dos usuários.</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>Talkgroups sem usar o rádio</h3>
<p>Favoritos, a lista completa da BrandMeister, digitar um talkgroup com o knob, chamada privada e ligar a estação que você está ouvindo.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>Os talkgroups ativos agora na BrandMeister, na tela. Aperte para conectar.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>Atualização online</h3>
<p>Canal estável ou beta, pelo knob ou pela página web. Suas configurações ficam, e dá para voltar a uma versão anterior.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>Áudio de rede limpo</h3>
<p>Os quadros de voz chegam no rádio no ritmo do próprio modem, um fluxo de rede de cada vez. Chega de voz picotada e robótica.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>SMS e GPS pelo DMR <span class="ce-new">novo</span></h3>
<p>Chamadas de dados passam pelo hotspot, como num Pi-Star: SMS da BrandMeister e posição GPS no APRS.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>Diagnóstico</h3>
<p>Ping até o master, o motivo de um login recusado, underruns de áudio, qualidade do Wi-Fi, teste de jitter e um arquivo de suporte sem nenhuma senha.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>Perfis</h3>
<p>Até cinco perfis com as configurações de rede e rádio de cada lugar, carregados pelo knob sem reiniciar.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>Economiza bateria</h3>
<p>A CPU desacelera e o Wi-Fi descansa enquanto nada acontece. Com a bateria no fim, o hotspot desliga direitinho.</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Hardware</p>
<h2>Pronto, montado com peças ou numa placa aberta</h2>
<p>O hotspot é um ESP32-S3 com tela colorida mais um modem MMDVM_HS, o mesmo modem dos hotspots com Pi-Star. Escolha o caminho que combina com você.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">Esgotado</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Hotspot de bolso pronto</strong><span>Tela de 1,9&quot;, knob e bateria. Esgotou no AliExpress, mas muitas unidades rodam este firmware todo dia.</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">Faça você</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Monte com peças avulsas</strong><span>Uma LilyGO T-Display-S3, um modem MMDVM_HS simplex e oito fios. Knob e bateria são opcionais.</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">Protótipo</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>Uma placa aberta feita por esta comunidade: tudo numa placa só de 84 x 40 mm, soldada pela fábrica. Ainda não foi montada.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">Projeto</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>A montagem mais barata: três módulos prontos numa placa simples de furo passante. Mais ou menos US$ 24 a 45.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">Projeto</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>Uma tela touch de 4&quot; para a mesa, com módulos prontos e jumpers. Nenhuma placa para encomendar.</span></span></a>
</div>
<div class="ce-more" markdown>

Também roda na ETH-Elite ESP32-S3 com JumboSPOT e OLED de 0,96". Lista de compras e ligações: [Monte o seu](hardware.md).

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Raspberry Pi</p>
<h2>Já tem um hotspot com Pi-Star ou WPSD?</h2>
<p>O QRV é o projeto irmão para o Raspberry Pi com hat MMDVM: painel web com cara de rádio, todos os modos inclusive M17, cross-mode C4FM para DMR e atualização do firmware do modem pelo navegador. Instala ao lado do Pi-Star / WPSD e volta com um comando.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="qrv/"><span class="ce-hwcard__img"><span class="ce-badge">QRV</span><img src="assets/qrv/panel.jpg" alt="" width="1600" height="900" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>QRV Hotspot para o Raspberry Pi</strong><span>Mesma comunidade, mesmos idiomas, no hardware que você já tem. Software livre (GPL).</span></span></a>
</div>
<div class="ce-more" markdown>

[Conheça o QRV](qrv.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Já no ar</p>
<h2>Não é projeto no papel</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="Um hotspot de bolso com a Community Edition na BrandMeister" width="937" height="1000" loading="lazy" decoding="async"><figcaption>Um hotspot de bolso com a Community Edition na BrandMeister</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="O mesmo hotspot no suporte impresso, transmitindo uma chamada" loading="lazy" decoding="async"><figcaption>O mesmo hotspot no suporte impresso, transmitindo uma chamada (os dados de quem chamou estão desfocados)</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

O hotspot de bolso pronto esgotou no AliExpress, mas muitos radioamadores que compraram usam este firmware todo dia, no Brasil, na Europa, nos Estados Unidos, na Índia e em outros lugares, e outros montam o seu com peças avulsas ou com as placas abertas deste projeto.

O Bahia K9 (PY6MCD) usa o hotspot de bolso com este firmware no dia a dia. Os vídeos dele:

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>Na moto, na estrada</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>Em casa, chamadas do mundo todo</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>Menu e teste de eco com o rádio</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>O hotspot de bolso do M0FXB, com o firmware original</figcaption></figure>
</div>

Vídeos do Bahia K9. Mais no Instagram dele: [na moto, na estrada](https://www.instagram.com/reel/DgvMBGiK17c/), [em casa, chamadas do mundo todo](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu e teste de eco com o rádio](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

Vídeo do M0FXB (HamTech), no [YouTube](https://youtube.com/shorts/y2wPYk4XM8g): o mesmo hotspot de bolso com o firmware original ESP32 MMDVM Hotspot, de PD2EMC & PD8JO.
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Novidades</p>
<h2>Versões mais recentes</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>Áudio de rede em rádios exigentes</strong><span>As chamadas da rede agora chegam em rádios como o TYT MD380, com sync de estação móvel, como faz o MMDVMHost.</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>SMS e GPS pelo DMR</strong><span>SMS da BrandMeister e GPS para o APRS passam pelo hotspot, e tem limite de tempo de transmissão.</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>O modo de voz digital aberto, pelos refletores M17, com teste de eco e Parrot.</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>Holandês e a BrandMeister Edition</strong><span>Sete línguas na tela, e a versão mais leve: só DMR na BrandMeister.</span></li>
</ol>
<div class="ce-more" markdown>

[Histórico completo de alterações :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Créditos</p>
<h2>Em cima do trabalho de outros, feito com a comunidade</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

Créditos
{: .ce-credits__title }

O software original, o [ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), é de **PD2EMC (Einstein) & PD8JO**. Esta edição não existiria sem o trabalho deles, e os créditos deles ficam no código, na página web e na tela de inicialização.

Community Edition: principal colaborador **PU2TQF**. O PD2EMC (Einstein), autor original, também ajuda esta edição com ideias e testes. Obrigado também ao CA6JAU (firmware MMDVM_HS), ao G4KLX (MMDVMHost e DMRGateway) e às equipes das redes.

Não é a versão oficial: relate problemas desta edição em [nossas issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), não aos autores originais. [Créditos e licença](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

Em memória de PU4BLA
{: .ce-credits__title }

Esta edição é dedicada ao Gustavo, PU4BLA (Silent Key, 2024), cujos vídeos ensinaram uma geração de radioamadores do Brasil a montar hotspots MMDVM e a usar o DMR. [Leia a homenagem](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">Feito com a comunidade</p>

Relatos de problemas, testes em outras redes, traduções e fotos de outras placas ajudam. A maior parte das novidades veio de pedidos dos usuários.

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Relatar um problema](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Como contribuir](contributing.md){ .md-button }
[:material-map-marker-radius: Mapa da comunidade](map.md){ .md-button }

</div>
</div>

Gratuito para radioamadores licenciados, para uso não comercial. **Sem uso comercial** (vender dispositivos com este firmware, cobrar por instalação ou suporte) sem o consentimento por escrito de PD2EMC e PD8JO. Veja [Créditos e licença](credits.md).
{: .ce-license }

</section>

</div>
