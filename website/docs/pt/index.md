---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">Firmware da comunidade para hotspots de radioamador</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">Um hotspot DMR, YSF, D-Star, P25 e NXDN num ESP32-S3 com uma tela pequena e um knob. Funciona com todas as redes DMR Homebrew e se instala pelo navegador.</p>

[:material-usb-flash-drive: Instalar pelo navegador](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Primeiros passos](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>Outros caminhos: [Instalar](install.md) · [Primeira configuração](setup.md) · [Histórico de alterações](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="A tela do hotspot durante uma chamada DMR: indicativo, nome, cidade, talkgroup e um mapa" width="320" height="170"></div>
</div>

</div>

Um hotspot DMR, YSF, D-Star, P25 e NXDN que cabe no bolso: um ESP32 com um hat MMDVM_HS (ADF7021), Wi-Fi, bateria e uma
tela de 1,9". Esta **edição da comunidade** parte do
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) de **PD2EMC & PD8JO** e acrescenta
suporte a todas as redes DMR Homebrew, controle de talkgroups pelo próprio hotspot, áudio de rede
melhor e diagnósticos muito mais completos.

## O que você ganha

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **Todas as redes DMR Homebrew**

    ---

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX e XLX, com a porta, a senha e as opções certas para cada uma, e um master reserva.

    [:octicons-arrow-right-24: Redes](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF e FCS, D-Star, M17, P25, NXDN**

    ---

    Um modo de voz por vez ao lado do DMR, trocado pelo knob, pela página web ou pelo console sem reiniciar: refletores YSF e salas FCS, D-Star (DCS, XLX, XRF), M17, P25 e NXDN.

    [:octicons-arrow-right-24: Modos de voz](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **Rádio C4FM em talkgroups DMR**

    ---

    Modo cruzado C4FM > DMR, como o YSF2DMR de um Pi-Star: um rádio Yaesu em DN fala num talkgroup DMR pelo login DMR do hotspot. Os bits de voz são repassados, não decodificados.

    [:octicons-arrow-right-24: Modo cruzado](crossmode.md)

-   :material-knob:{ .lg .middle } **Menus na tela, pelo knob**

    ---

    Talkgroups, ligar a estação que você ouve, redes Wi-Fi, Hoje, Ajuste do rádio, QR code da página web, brilho e mais.

    [:octicons-arrow-right-24: Telas](screens.md)

-   :material-cloud-download:{ .lg .middle } **Atualização online, estável ou beta**

    ---

    O hotspot instala a versão mais nova sozinho, pelo knob ou pela página web, e mantém suas configurações. Escolha o canal estável ou o beta, ou volte para uma versão anterior.

    [:octicons-arrow-right-24: Atualizar](update.md)

-   :material-translate:{ .lg .middle } **Página web em sete línguas**

    ---

    Interface web e documentação em inglês, espanhol, português, italiano, francês, japonês e holandês.

    [:octicons-arrow-right-24: Interface web](screens.md)

-   :material-console:{ .lg .middle } **Console serial**

    ---

    Configure Wi-Fi, indicativo, frequências e rede pela USB, sem a interface web. `diag` e `stats` mostram o que está acontecendo.

    [:octicons-arrow-right-24: Console](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket, hardware aberto**

    ---

    Uma placa de hotspot aberta feita por esta comunidade: ESP32-S3, modem MMDVM_HS, tela de 1,9", knob, bateria e USB-C numa placa só de 84 x 40 mm. Ainda é um protótipo.

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "Novo na v2026.12.08.1, a pedido dos usuários"
    Salas FCS, refletores XLX no DMR e um rádio C4FM em talkgroups DMR (C4FM > DMR). Guias novos: [Primeiros passos](quickstart.md), do zero até o primeiro QSO, e [Modos de voz](voice-modes.md), com a programação do rádio para DMR, C4FM, D-Star, P25 e NXDN. Veja o [Histórico de alterações](changelog.md).


## Já no ar

Não é projeto no papel. O hotspot de bolso pronto esgotou no AliExpress, mas muitos radioamadores que compraram usam este firmware todo dia, no Brasil, na Europa, nos Estados Unidos, na Índia e em outros lugares, e outros montam o seu com peças avulsas ou com as placas abertas deste projeto.

| | |
|---|---|
| ![Um hotspot de bolso com a Community Edition na BrandMeister](assets/uso/uso-mao.jpg) | ![O mesmo hotspot no suporte impresso, transmitindo uma chamada](assets/uso/uso-mesa.jpg) |
| Um hotspot de bolso com a Community Edition na BrandMeister | O mesmo hotspot no suporte impresso, transmitindo uma chamada (os dados de quem chamou estão desfocados) |

O Bahia K9 (PY6MCD) usa o hotspot de bolso com este firmware no dia a dia. Os vídeos dele:

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Na moto, na estrada</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Em casa, chamadas do mundo todo</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Menu e teste de eco com o rádio</figcaption></figure></div>

<small>Vídeos do Bahia K9. Mais no Instagram dele: [na moto, na estrada](https://www.instagram.com/reel/DgvMBGiK17c/), [em casa, chamadas do mundo todo](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu e teste de eco com o rádio](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## Como funciona

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**Instale pelo navegador**

Ligue o hotspot no computador com um cabo USB, abra o [instalador online](web-installer.md) no Chrome ou no Edge e clique em Instalar. Leva cerca de um minuto.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Conecte no seu Wi-Fi**

O instalador pede o seu Wi-Fi. Ou entre na rede `MMDVM-Setup` pelo celular e cadastre a sua rede lá.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**Indicativo, ID e rede**

Na página web do hotspot, coloque seu indicativo, seu ID DMR e a frequência, e escolha uma rede. Porta e senha vêm preenchidas.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**Programe o rádio e fale**

Um canal na frequência do hotspot, color code 1, time slot 2. Chame o Parrot (9990) para ouvir a própria voz.

</div>

</div>

## Vídeo tutorial

<video controls preload="none" poster="../assets/video/tutorial-poster-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-pt.mp4"></video>

Narrado em português, com legendas. Também em inglês, espanhol, italiano, francês e japonês.

As novidades e um vídeo curto por função: [Vídeos](videos.md).

## E também

<div class="grid cards" markdown>

-   :material-broadcast: **BM LIVE e gerenciador BrandMeister**

    Os talkgroups ativos agora na BrandMeister, aperte para conectar. Talkgroups estáticos na
    BrandMeister e no TGIF pelo hotspot, com a sua própria chave de API (pedido dos usuários).

-   :material-swap-horizontal: **Talkgroups sem usar o rádio**

    Conecte e desconecte talkgroups pelo hotspot: favoritos e a lista completa do BrandMeister na
    tela, digitar um talkgroup com o knob, o modo chamada privada, a lista por país na página web, e
    "um talkgroup de cada vez".

-   :material-waveform: **Áudio de rede limpo**

    Os quadros de voz vão para o rádio no ritmo do próprio modem, e apenas um fluxo de rede de cada vez:
    chega de voz picotada e robótica.

-   :material-stethoscope: **Diagnóstico**

    Tempo de ping até o master, o motivo de cada login recusado, underruns de áudio, qualidade do Wi-Fi,
    memória: no console serial com `diag` e `stats`.
    Teste de jitter da rede com um veredito claro, e um arquivo de suporte sem nenhuma senha
    (pedido dos usuários).

-   :material-battery-charging: **Economiza bateria**

    A CPU desacelera e o Wi-Fi entra em repouso enquanto nada acontece.

-   :material-image-edit: **Sua própria tela de inicialização**

    Seu indicativo ou uma imagem quando o hotspot liga, configurado pela página web (pedido dos usuários).

-   :material-folder-account: **Perfis**

    Até 5 perfis com as configurações de rede e rádio de cada lugar, carregados pelo knob sem
    reiniciar (pedido dos usuários).

-   :material-tune-vertical: **Calibração e comandos remotos**

    Ajuste o modem pelo BER do seu rádio no knob, e comande o hotspot com chamadas privadas do seu
    rádio (pedido dos usuários).

-   :material-account-voice: **Chamada ao vivo e APRS-IS**

    Uma página em tela cheia com quem está falando, para um tablet ou um celular, e a sua posição no
    mapa APRS pela internet (pedido dos usuários).

</div>

## Hardware suportado

| Placa | Display | Build |
|---|---|---|
| Hotspot de bolso comercial (LilyGO **T-Display-S3** por dentro, MMDVM_HS_Hat, bateria) | TFT ST7789 de 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 de 0,96" | `eth-elite` |
| [CE Pocket](pocket.md) (placa aberta feita por esta comunidade, **protótipo**) | TFT ST7789 de 1,9" 320×170 | `tdisplay-s3` |

!!! note "Em memória de PU4BLA"
    Esta edição é dedicada ao Gustavo, PU4BLA (Silent Key, 2024), cujos vídeos ensinaram uma geração de radioamadores do Brasil a montar hotspots MMDVM e a usar o DMR. [Leia a homenagem](in-memory.md).

!!! info "Não é a versão oficial"
    Esta edição é mantida pela comunidade (principal colaborador: PU2TQF). Todo o crédito pelo
    software original é de PD2EMC & PD8JO. Relate problemas desta edição em
    [nossas issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), não aos autores originais.

<div class="ce-community" markdown>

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

## Licença

Gratuito para radioamadores licenciados, para uso não comercial. **Sem uso comercial** (vender
dispositivos com este firmware, cobrar por instalação ou suporte) sem o consentimento por escrito de
PD2EMC e PD8JO. Veja [Créditos e licença](credits.md).
