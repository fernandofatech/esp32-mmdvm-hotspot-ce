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

![Menu Talkgroups](../assets/screens/tft-tg-menu-pt.png){ width="480" }

| Lista | Escolhendo | Conectado |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Knob → menu → *Talkgroups* abre um menu de escolha: *Favoritos*, *Todos os talkgroups do
BrandMeister* (a lista oficial inteira, por região), *Digitar um talkgroup* e *Chamada privada*.
Numa lista, gire para mover e **aperte** para conectar; a bolinha verde marca o talkgroup
conectado. Para soltar todos: menu → *Disconnect TG (4000)*. Cada opção, com imagens:
[Talkgroups](talkgroups.md#na-tela-o-menu-talkgroups).

## Menu do knob

| Menu | Durante ou depois de uma chamada |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Item | O que faz |
|---|---|
| Link TG *n* (*callsign*) | Aparece enquanto uma estação fala (ou acabou de falar) em um talkgroup ao qual você não está conectado: um aperto conecta. Durante uma chamada o menu abre neste item |
| Talkgroups | Favoritos, todos os talkgroups do BrandMeister por região, digitar um número ou uma chamada privada (veja [Talkgroups](talkgroups.md)) |
| Cancelar chamada privada *indicativo* | Só aparece enquanto o modo chamada privada está ativo: encerra o modo |
| Disconnect TG (4000) | Solta os talkgroups dinâmicos (mostra o conectado, por exemplo *Disconnect TG 724*) |
| Wi-Fi networks | Suas redes salvas com o sinal de cada uma; aperte uma para trocar para ela, ou busque uma rede nova e digite a senha pelo knob |
| Web page (QR code) | Mostra um QR code: aponte a câmera do celular para abrir o painel web |
| Today | Chamadas, tempo no ar e talkgroups mais movimentados desde a meia-noite |
| Radio setup | O que programar no seu rádio: frequência, color code, time slot, ID |
| Brightness | alto, médio, baixo (fica salvo) |
| Screen off | Apaga a luz de fundo; gire ou aperte o knob para acordar |
| Screen timeout | nunca, 1, 5, 15 ou 30 minutos sem uso (fica salvo) |
| Battery saver | Na bateria, o brilho *alto* vira *médio* (fica salvo, ligado por padrão) |
| Rotate screen | Gira a imagem 180° (fica salvo) |
| Language | O idioma da tela: English, Español, Português, Italiano, Français, 日本語. Cada aperto passa para o próximo (fica salvo) |
| Send CW ID | Seu indicativo em Morse na frequência do hotspot |
| Firmware update | Verifica se há uma versão nova e instala (veja [Atualização](update.md)). Mostra *Firmware update: vX ready* quando há uma esperando |
| Credits | A versão, quem fez o firmware e a homenagem ao Gustavo, PU4BLA (veja [Créditos](#creditos)) |
| Restart hotspot | Aperte duas vezes para confirmar |
| Back | Fecha o menu (ou segure o knob) |

O menu rola; a barra à direita mostra onde você está. Ele abre no último item que você usou e
fecha sozinho depois de 15 segundos sem uso (as páginas abaixo, depois de 60 segundos).

## Idioma da tela

!!! tip "A pedido dos usuários"
    A tela fala inglês, espanhol, português, italiano, francês e japonês. Abra o menu, vá até
    **Language** e aperte o knob até o menu aparecer no idioma que você quer; muda na hora e continua
    depois de reiniciar. O item sempre termina com *(Language)* em inglês, para achar mesmo numa tela
    que você não consegue ler. Pelo console serial: `set lang pt` (`en`, `es`, `pt`, `it`, `fr`, `ja`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

Enquanto você não escolher um idioma, a tela segue o idioma do navegador usado na primeira configuração (a página web avisa o hotspot uma vez); depois de qualquer escolha no botão giratório ou no console, fica como você deixou.

## Tela de inicialização personalizada

!!! tip "Pedido dos usuários"
    Coloque sua própria imagem ou seu indicativo na tela de inicialização, direto pela interface web:
    **Configurações → Configurações de hardware**, cartão **Tela de inicialização** (só placas com tela).

| Na página web | No hotspot |
|---|---|
| ![Cartão Tela de inicialização](../assets/screens/web/bootlogo-pt.png) | ![Tela de inicialização personalizada](../assets/screens/tft-bootlogo.png) |

- **Imagem**: escolha um arquivo PNG, JPG, GIF ou WebP. Ela é encaixada na tela sobre uma cor de fundo
  (tirada do canto superior esquerdo da imagem, dá para trocar); *cortar para preencher* cobre a área
  inteira.
- **Texto**: um indicativo (até 16 caracteres) e uma segunda linha opcional, menor, com cores de texto
  e de fundo. O texto fica do maior tamanho que couber.

A prévia mostra exatamente o que a tela vai mostrar, com a faixa de baixo: a versão e os créditos dos
autores sempre ficam ali. **Salvar no hotspot** grava e o hotspot mostra por 3 segundos na hora e
depois a cada inicialização. **Voltar ao padrão** remove (também `bootlogo reset` no console serial).

## QR code da página web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Sem digitar endereço IP: abra o menu, escolha *Web page (QR code)* e aponte a câmera do celular para a
tela. Se o hotspot estiver no próprio ponto de acesso (primeira configuração), conecte-se antes ao Wi-Fi dele.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

As redes salvas no hotspot (até 6), a que está em uso marcada em verde, e o sinal de cada uma ao
alcance (*not seen* quando não está). Gire para escolher, **aperte** para trocar: o hotspot conecta
a essa rede e mostra o resultado. Se ela não responder, o hotspot volta a tentar todas as redes
salvas, como ao ligar.

### Conectar numa rede nova pelo knob

!!! tip "Pedido dos usuários"
    Incluído na v2026.12.07.1 conforme a solicitação dos usuários: conectar numa rede Wi-Fi nova só com o
    knob, sem celular nem computador.

A última linha da lista, *Search for networks...*, procura as redes ao alcance.

| Redes ao alcance | Teclado da senha |
|---|---|
| ![Redes ao alcance](../assets/screens/tft-wifi-scan.png) | ![Teclado da senha](../assets/screens/tft-wifi-keyboard.png) |
| **Conectando** | **Senha errada** |
| ![Conectando](../assets/screens/tft-wifi-joining.png) | ![Senha errada](../assets/screens/tft-wifi-wrong.png) |

1. Aperte *Search for networks...*. Em alguns segundos a lista mostra as redes ao alcance, da mais
   forte para a mais fraca: a que está em uso (*in use*), as já salvas (*saved*), as abertas (*open*),
   um cadeado nas que têm senha e o sinal em dBm. *Search again*, no fim, procura de novo.
2. Aperte uma rede. Uma salva conecta na hora, uma aberta conecta sem senha, e nas outras abre um
   teclado.
3. No teclado, **gire** para andar de tecla em tecla (depois da última volta para a primeira) e
   **aperte** para digitar. Linha de baixo: `ABC`/`abc` maiúsculas ou minúsculas, `#+=` símbolos,
   `space` espaço, `del` apaga o último caractere, `hide`/`show` esconde a senha, `OK` conecta. Senha
   de Wi-Fi tem pelo menos 8 caracteres.
4. Enquanto conecta, a tela mostra *Connecting to ...*. Quando dá certo, a rede é **salva** num slot
   livre (no mesmo slot se esse nome já estiver salvo; com os 6 slots ocupados, troca o último que
   não seja o padrão nem o que está em uso) e o hotspot segue nela, com a rede DMR junto. Quando não
   dá, o teclado volta com *Did not connect: check the password* e o que você digitou, pronto para
   corrigir.

**Segurar** volta um passo: teclado, lista de redes, redes salvas, menu. As redes também continuam
podendo ser adicionadas na página web, no console ou no [instalador](web-installer.md).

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

## Créditos

![Créditos](../assets/screens/tft-credits-pt.png){ width="480" }

Menu → *Créditos*: a versão, o firmware original de PD2EMC & PD8JO, o firmware do modem de CA6JAU,
a Community Edition de PU2TQF e a homenagem ao Gustavo, PU4BLA (Silent Key 2024). Veja
[Em memória de PU4BLA](in-memory.md).

### Onde ver a versão

A versão (por exemplo *v2026.12.07.3*) aparece em letra grande na tela de inicialização, no canto
de baixo à esquerda dos menus e listas, em *Créditos*, no rodapé da página web e com `version` no
console serial. Informe a versão quando relatar um problema.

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
