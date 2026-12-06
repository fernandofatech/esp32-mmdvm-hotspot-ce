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

![Menu](../assets/screens/tft-menu.png){ width="480" }

| Item | O que faz |
|---|---|
| Talkgroups | Escolhe um favorito e conecta |
| Disconnect TG (4000) | Solta os talkgroups dinâmicos (mostra o conectado, por exemplo *Disconnect TG 724*) |
| Web page (QR code) | Mostra um QR code: aponte a câmera do celular para abrir o painel web |
| Brightness | alto, médio, baixo (aperte de novo para mudar) |
| Screen off | Apaga a luz de fundo; gire ou aperte o knob para acordar |
| Screen timeout | nunca, 1, 5, 15 ou 30 minutos sem uso (fica salvo) |
| Rotate screen | Gira a imagem 180° (fica salvo) |
| Send CW ID | Seu indicativo em Morse na frequência do hotspot |
| Restart hotspot | Aperte duas vezes para confirmar |
| Back | Fecha o menu (ou segure o knob) |

O menu rola; a barra à direita mostra onde você está. Ele abre no último item que você usou e
fecha sozinho depois de 15 segundos sem uso.

## QR code da página web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Sem digitar endereço IP: abra o menu, escolha *Web page (QR code)* e aponte a câmera do celular para a
tela. Se o hotspot estiver no próprio ponto de acesso (primeira configuração), conecte-se antes ao Wi-Fi dele.

## Interface web

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: rede, porta, senha (nunca mostrada de novo depois de salva), master de reserva, opções,
e o cartão **Talkgroups** com favoritos, o catálogo da BrandMeister, o botão de desconectar e
"um talkgroup de cada vez".

## Suas próprias capturas de tela

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
