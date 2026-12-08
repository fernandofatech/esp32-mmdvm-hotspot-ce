---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot: Community Edition

Um hotspot DMR, YSF, D-Star, P25 e NXDN que cabe no bolso: um ESP32 com um hat MMDVM_HS (ADF7021), Wi-Fi, bateria e uma
tela de 1,9". Esta **edição da comunidade** parte do
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) de **PD2EMC & PD8JO** e acrescenta
suporte a todas as redes DMR Homebrew, controle de talkgroups pelo próprio hotspot, áudio de rede
melhor e diagnósticos muito mais completos.

!!! note "Em memória de PU4BLA"
    Esta edição é dedicada ao Gustavo, PU4BLA (Silent Key, 2024), cujos vídeos ensinaram uma geração de radioamadores do Brasil a montar hotspots MMDVM e a usar o DMR. [Leia a homenagem](in-memory.md).

!!! info "Não é a versão oficial"
    Esta edição é mantida pela comunidade (principal colaborador: PU2TQF). Todo o crédito pelo
    software original é de PD2EMC & PD8JO. Relate problemas desta edição em
    [nossas issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), não aos autores originais.

!!! tip "Novo na v2026.12.07.4, a pedido dos usuários"
    YSF, D-Star, P25 e NXDN junto com o DMR, um modo por vez: veja [Redes](networks.md#ysf-system-fusion). BM LIVE e o gerenciador BrandMeister / TGIF: veja [Telas](screens.md#bm-live) e [Talkgroups](talkgroups.md#bm-manager). Perfis, calibração pelo BER, comandos remotos pelo rádio, teste de jitter, arquivo de suporte, página de chamada ao vivo e APRS-IS: veja o [Histórico de alterações](changelog.md). A parte de rádio dos novos modos, a calibração pelo BER, os comandos remotos e o gerenciador BrandMeister / TGIF ainda não foram testados no ar.

[Instalador online](web-installer.md){ .md-button .md-button--primary }
[Instalar](install.md){ .md-button }
[Primeira configuração](setup.md){ .md-button }


## Vídeo tutorial

<video controls preload="none" poster="../assets/video/tutorial-poster-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-pt.mp4"></video>

Narrado em português, com legendas. Também em inglês, espanhol, italiano, francês e japonês.

As novidades e um vídeo curto por função: [Vídeos](videos.md).

## O que você ganha

<div class="grid cards" markdown>

-   :material-access-point-network: **Todas as redes Homebrew**

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX e XLX, com a porta, a senha
    e as opções certas para cada uma, e um master de reserva.

-   :material-radio-handheld: **DMR, YSF, D-Star, P25 e NXDN**

    Um modo de voz por vez, trocado pelo knob, pela página web ou pelo console sem reiniciar:
    refletores YSF, D-Star (DCS, XLX, XRF), P25 e NXDN junto com o DMR (pedido dos usuários).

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

-   :material-console: **Console serial**

    Configure Wi-Fi, indicativo, frequências e rede por USB, sem a interface web.

-   :material-battery-charging: **Economiza bateria**

    A CPU desacelera e o Wi-Fi entra em repouso enquanto nada acontece.

-   :material-knob: **Tudo pelo knob**

    Talkgroups, ligar a estação que você ouve, redes Wi-Fi, Hoje, Configurar rádio, QR code do painel, brilho e mais.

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

-   :material-cloud-download: **Atualização online**

    O hotspot instala sozinho a última versão, pelo knob ou pela web, e mantém a sua configuração.

-   :material-translate: **Seis línguas**

    Painel web e documentação em inglês, espanhol, português, italiano, francês e japonês.

</div>

## Hardware suportado

| Placa | Display | Build |
|---|---|---|
| Hotspot de bolso comercial (LilyGO **T-Display-S3** por dentro, MMDVM_HS_Hat, bateria) | TFT ST7789 de 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 de 0,96" | `eth-elite` |

## Licença

Gratuito para radioamadores licenciados, para uso não comercial. **Sem uso comercial** (vender
dispositivos com este firmware, cobrar por instalação ou suporte) sem o consentimento por escrito de
PD2EMC e PD8JO. Veja [Créditos e licença](credits.md).
