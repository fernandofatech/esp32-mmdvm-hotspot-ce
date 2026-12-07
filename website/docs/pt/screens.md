# Telas

O hotspot de bolso tem uma chave liga/desliga e um **knob**: **gire** para mover entre as cinco
páginas, **aperte** para abrir o menu, **segure** para voltar. As bolinhas na parte de baixo mostram qual das cinco páginas está na tela. Todas as imagens abaixo foram tiradas de um dispositivo real com
`tools/screenshot.py`, usando estações de exemplo (`set privacy 1` e `demo`).

## Durante uma chamada

![Call](../assets/screens/tft-call.png){ width="480" }

Quem está falando (indicativo, nome, cidade, país e bandeira), o talkgroup e o time slot, há quanto
tempo a chamada dura, e uma linha no mapa-múndi do seu hotspot até a estação. **TX** no topo
significa que o hotspot está transmitindo para o seu rádio.

## Em repouso

![Idle](../assets/screens/tft-idle.png){ width="480" }

A última estação ouvida fica na tela com a hora em que foi ouvida.

## Chamadas recentes

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## Rede

![Network](../assets/screens/tft-network.png){ width="480" }

Estado da conexão e master, os modos ligados, rede Wi-Fi, sinal e endereço.

## Sistema

![System](../assets/screens/tft-system.png){ width="480" }

## Talkgroups

| Lista | Escolhendo | Conectado |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Knob → menu → *Talkgroups*: gire para mover, **aperte** para conectar. A bolinha verde marca o talkgroup
conectado. Para soltar todos: menu → *Disconnect TG (4000)*. Veja [Talkgroups](talkgroups.md).

## Menu do knob

| Menu | Durante ou depois de uma chamada |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Item | O que faz |
|---|---|
| Link TG *n* (*callsign*) | Aparece enquanto uma estação fala (ou acabou de falar) em um talkgroup ao qual você não está conectado: um aperto conecta. Durante uma chamada o menu abre neste item |
| Talkgroups | Escolhe um favorito e conecta |
| Disconnect TG (4000) | Solta os talkgroups dinâmicos (mostra o conectado, por exemplo *Disconnect TG 724*) |
| Wi-Fi networks | Suas redes salvas com o sinal de cada uma; aperte uma para trocar para ela |
| Web page (QR code) | Mostra um QR code: aponte a câmera do celular para abrir o painel web |
| Today | Chamadas, tempo no ar e talkgroups mais movimentados desde a meia-noite |
| Radio setup | O que programar no seu rádio: frequência, color code, time slot, ID |
| Brightness | alto, médio, baixo (fica salvo) |
| Screen off | Apaga a luz de fundo; gire ou aperte o knob para acordar |
| Screen timeout | nunca, 1, 5, 15 ou 30 minutos sem uso (fica salvo) |
| Battery saver | Na bateria, o brilho *alto* vira *médio* (fica salvo, ligado por padrão) |
| Rotate screen | Gira a imagem 180° (fica salvo) |
| Send CW ID | Seu indicativo em Morse na frequência do hotspot |
| Firmware update | Verifica se há uma versão nova e instala (veja [Atualização](update.md)). Mostra *Firmware update: vX ready* quando há uma esperando |
| Restart hotspot | Aperte duas vezes para confirmar |
| Back | Fecha o menu (ou segure o knob) |

O menu rola; a barra à direita mostra onde você está. Ele abre no último item que você usou e
fecha sozinho depois de 15 segundos sem uso (as páginas abaixo, depois de 60 segundos).

## QR code da página web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Sem digitar endereço IP: abra o menu, escolha *Web page (QR code)* e aponte a câmera do celular para a
tela. Se o hotspot estiver no próprio ponto de acesso (primeira configuração), conecte-se antes ao Wi-Fi dele.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

As redes salvas no hotspot (até 6), a que está em uso marcada em verde, e o sinal de cada uma ao
alcance (*not seen* quando não está). Gire para escolher, **aperte** para trocar: o hotspot conecta
a essa rede e mostra o resultado. Se ela não responder, o hotspot volta a tentar todas as redes
salvas, como ao ligar. As redes novas se adicionam na página web, no console ou no
[instalador](web-installer.md).

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

Desde a meia-noite local: número de chamadas (e quantas vieram do seu rádio), tempo no ar, a
chamada mais longa e os talkgroups mais movimentados. Os mesmos dados no console: `today`.

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

Tudo o que o canal do seu rádio precisa, em letras grandes: frequência, color code, time slot, um
talkgroup para começar e o seu DMR ID. Útil para programar um rádio longe de casa.

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

Ao abrir a página, ela consulta o GitHub pela última versão. Quando há uma mais nova, aperte uma
vez para armar e outra para instalar; o progresso aparece na tela e o hotspot reinicia sozinho.
Veja [Atualização](update.md).

## Interface web

![Dashboard](../assets/screens/web/dashboard.png)

*Painel*: a tela do hotspot ao vivo, com os mesmos controles do knob, as últimas chamadas e o estado de cada modo e serviço.

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: rede, porta, senha (nunca mostrada de novo depois de salva), master de reserva, opções,
e o cartão **Talkgroups** com favoritos, o catálogo da BrandMeister, o botão de desconectar e
"um talkgroup de cada vez".

### Idiomas

![Firmware page in Japanese](../assets/screens/web/firmware-ja.png)

A interface web fala inglês, espanhol, português, italiano, francês e japonês. Ela segue o idioma
do navegador; o seletor no canto superior direito (EN, ES, PT, IT, FR, JA) muda, e a escolha fica
guardada naquele navegador.

## Suas próprias capturas de tela

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
