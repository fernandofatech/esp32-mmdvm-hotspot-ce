# Telas

O hotspot de bolso tem uma chave liga/desliga e um **knob**: **gire** para mover entre as seis
páginas, **aperte** para abrir o menu, **segure** para voltar. As bolinhas na parte de baixo mostram qual das seis páginas está na tela. Todas as imagens abaixo foram tiradas de um dispositivo real com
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

## BrandMeister ao vivo { #bm-live }

!!! tip "A pedido dos usuários"
    A sexta página, **BM AGORA**, mostra quais talkgroups da BrandMeister estão em uso neste momento,
    como o [Hoseline](https://hose.brandmeister.network): número e nome do talkgroup, quem está
    falando (com a bandeira do país do indicativo) e **agora** enquanto a chamada está no ar, ou há
    quanto tempo a última terminou. As chamadas no ar vêm primeiro, depois as mais recentes; cabem seis
    linhas na tela.

- **Filtro**: *Meu país* (o padrão) mostra os talkgroups do país do seu DMR ID, pelos três primeiros
  dígitos (724 Brasil: 724, 7240, 72411, ...). *Todo o BrandMeister* mostra tudo, inclusive os
  talkgroups mundiais como o 91. Se o seu DMR ID não tem código de país, a página mostra tudo.
- **Aperte** o knob para escolher: a lista para de se mexer, **gire** para mover e **aperte** numa
  linha para conectar aquele talkgroup (o mesmo que conectar pelo menu Talkgroups). Aperte na linha
  *Filtro* para trocar entre *Meu país* e *Todo o BrandMeister* (fica salvo). **Segure** para sair
  sem conectar.
- A página fica na tela por até 10 minutos sem mexer no knob. Uma chamada no seu hotspot continua
  tomando a tela, e a página volta depois dela.
- O hotspot só se conecta ao feed Last Heard da BrandMeister **enquanto esta página está na tela**
  (ou o card do painel web está em *Acompanhar*, ou o comando de console `hose` está rodando) e
  desconecta alguns segundos depois que você sai, então nunca disputa com o seu áudio DMR. Com a tela
  apagada ele não se conecta.
- Em outras redes (TGIF, FreeDMR, ...) a página só diz *Só BrandMeister*. Se o feed não responde,
  aparece *Sem dados* e ele continua tentando.
- O painel web tem a mesma lista no card **Talkgroups ativos (BrandMeister)**: clique em
  **Acompanhar** (só conecta enquanto *Acompanhar* está ligado e a aba visível), escolha o filtro e
  **conecte** um talkgroup.

## Menu do knob

| Menu | Durante ou depois de uma chamada |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Item | O que faz |
|---|---|
| Modo: *DMR* | O modo de voz ativo: DMR, YSF, D-Star, P25, NXDN ou Desligado. Aperte um para trocar na hora, sem reiniciar (veja [Redes](networks.md#ysf-system-fusion)). Só aparecem os modos que este firmware suporta |
| Refletores YSF | Só com YSF como modo ativo (vem primeiro): favoritos, por país, todos por nome, digitar um número, pôr ou tirar o conectado dos favoritos, desconectar. Com YSF ativo os itens de talkgroup somem |
| Refletores D-Star | Só com D-Star como modo ativo (vem primeiro): favoritos, XLX / DCS, XRF, digitar um número XLX e depois girar até a letra do módulo e apertar; pôr ou tirar o conectado dos favoritos, desconectar. Com D-Star ativo os itens de talkgroup somem |
| Talkgroups P25 / Talkgroups NXDN | Só com P25 ou NXDN como modo ativo (vem primeiro): favoritos, todos os talkgroups, digitar um número, pôr ou tirar o conectado dos favoritos, desconectar. O número do refletor é o talkgroup (veja [Redes](networks.md#p25)) |
| Link TG *n* (*callsign*) | Aparece enquanto uma estação fala (ou acabou de falar) em um talkgroup ao qual você não está conectado: um aperto conecta. Durante uma chamada o menu abre neste item |
| Talkgroups | Favoritos, todos os talkgroups do BrandMeister por região, digitar um número ou uma chamada privada (veja [Talkgroups](talkgroups.md)) |
| Cancelar chamada privada *indicativo* | Só aparece enquanto o modo chamada privada está ativo: encerra o modo |
| Disconnect TG (4000) | Solta os talkgroups dinâmicos (mostra o conectado, por exemplo *Disconnect TG 724*) |
| Wi-Fi networks | Suas redes salvas com o sinal de cada uma; aperte uma para trocar para ela, ou busque uma rede nova e digite a senha pelo knob |
| Web page (QR code) | Mostra um QR code: aponte a câmera do celular para abrir o painel web |
| Today | Chamadas, tempo no ar e talkgroups mais movimentados desde a meia-noite |
| Radio setup | O que programar no seu rádio: frequência, color code, time slot, ID |
| Profiles | Seus perfis de rede e rádio salvos, o ativo com um ponto verde: aperte um para carregar e reconectar sem reiniciar; a última linha salva os ajustes atuais como perfil novo. Sem perfis, explica como criar um (veja [Redes](networks.md#perfis)) |
| Calibrate | Ajusta a frequência do modem pelo BER das transmissões do seu rádio (veja [Calibrate](#calibrate)) |
| Brightness | alto, médio, baixo (fica salvo) |
| Screen off | Apaga a luz de fundo; gire ou aperte o knob para acordar |
| Screen timeout | nunca, 1, 5, 15 ou 30 minutos sem uso (fica salvo) |
| Battery saver | Na bateria, o brilho *alto* vira *médio* (fica salvo, ligado por padrão) |
| Statistics | Liga ou desliga o ping anônimo de uso (padrão: ligado). Desligar apaga o registro deste hotspot no servidor. Veja [Telemetria e privacidade](privacy.md) |
| Show on map | Só com Statistics ligado: seu indicativo no [mapa da comunidade](map.md), local arredondado em uns 10 km (padrão: desligado) |
| Rotate screen | Gira a imagem 180° (fica salvo) |
| Language | O idioma da tela: English, Español, Português, Italiano, Français, 日本語, Nederlands, 中文. Cada aperto passa para o próximo (fica salvo) |
| Send CW ID | Seu indicativo em Morse na frequência do hotspot |
| Firmware update | Verifica se há uma versão nova e instala (veja [Atualização](update.md)). Mostra *Firmware update: vX ready* quando há uma esperando |
| Credits | A versão, quem fez o firmware e a homenagem ao Gustavo, PU4BLA (veja [Créditos](#creditos)) |
| Restart hotspot | Aperte duas vezes para confirmar |
| Back | Fecha o menu (ou segure o knob) |

O menu rola; a barra à direita mostra onde você está. Ele abre no último item que você usou e
fecha sozinho depois de 15 segundos sem uso (as páginas abaixo, depois de 60 segundos).

## Idioma da tela

!!! tip "A pedido dos usuários"
    A tela fala inglês, espanhol, português, italiano, francês, japonês, holandês e chinês simplificado. Abra o menu, vá até
    **Language** e aperte o knob até o menu aparecer no idioma que você quer; muda na hora e continua
    depois de reiniciar. O item sempre termina com *(Language)* em inglês, para achar mesmo numa tela
    que você não consegue ler. Pelo console serial: `set lang pt` (`en`, `es`, `pt`, `it`, `fr`, `ja`, `nl`, `zh`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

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
alcance (*not seen* quando não está). Gire para escolher e **aperte** para abrir as opções da rede:

- **Connect** (Conectar): o hotspot conecta a essa rede e mostra o resultado. Se ela não responder,
  volta a tentar todas as redes salvas, como ao ligar.
- **Forget this network** (Esquecer esta rede): apaga o nome e a senha do hotspot. Aperte uma vez, a
  linha fica vermelha com *Push again to forget*, e aperte de novo para confirmar. Se for a rede em
  uso, o hotspot sai dela e procura outra rede salva.
- **Back** (Voltar), ou segurar o knob, volta para a lista.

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
2. Aperte uma rede. Uma salva conecta na hora e nas que têm senha abre um teclado. Uma rede aberta
   (sem senha) pede **dois apertos**: o primeiro só marca a rede com *again?*, para um clique a mais
   não te levar para a rede aberta de alguém.
3. No teclado, **gire** para andar de tecla em tecla (depois da última volta para a primeira) e
   **aperte** para digitar. Linha de baixo: `ABC`/`abc` maiúsculas ou minúsculas, `#+=` símbolos,
   `space` espaço, `del` apaga o último caractere, `hide`/`show` esconde a senha, `OK` conecta. Senha
   de Wi-Fi tem pelo menos 8 caracteres.
4. Enquanto conecta, a tela mostra *Connecting to ...*. Quando dá certo, a rede é **salva** num slot
   livre (no mesmo slot se esse nome já estiver salvo; com os 6 slots ocupados, troca o último que
   não seja o padrão nem o que está em uso) e o hotspot segue nela, com a rede DMR junto. Quando não
   dá, o teclado volta com o que você digitou, pronto para corrigir, e o motivo: *check the password*
   (senha recusada), *network not found* (rede fora do alcance ou só em 5 GHz), *got no IP* (entrou
   mas a rede não entregou endereço) ou *no answer* (a rede não respondeu). O hotspot espera até 30 s,
   e até 45 s quando já entrou e só falta o endereço: hotspot de celular, principalmente iPhone,
   demora para acordar. No iPhone, ligue *Maximizar compatibilidade* e deixe a tela do Acesso Pessoal
   aberta enquanto conecta.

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

## Calibrate { #calibrate }

!!! tip "A pedido dos usuários"
    Como a calibração do Pi-Star (MMDVMCal), mas no knob e sem computador.

!!! warning "Ainda não testado no ar"
    A tela Calibrate funciona, mas a calibração pelo BER de um rádio de verdade ainda não foi testada no
    ar. Se você usar, conte como foi na [Ajuda](help.md).

Um modem MMDVM_HS barato costuma estar algumas centenas de Hz fora da frequência. O hotspot ainda
decodifica o seu rádio, mas com erros: áudio picotado ou robótico na rede, `RS FAILED` no log.
**Aperte o knob** e escolha *Calibrar*:

- o número grande à esquerda é o **ajuste de RX** em Hz; à direita, o **BER** (taxa de erro de
  bits) da transmissão do seu rádio, ao vivo enquanto você fala e guardado depois: verde abaixo de
  1 %, amarelo abaixo de 3 %, vermelho acima;
- **transmita no seu rádio** e fale por alguns segundos. Qualquer talkgroup serve: com esta tela
  aberta, nada vai para a rede;
- **gire** o knob para mudar o ajuste em 25 Hz (um giro rápido muda 100 Hz). O modem recebe o valor
  novo assim que você solta o PTT, sem reiniciar (enquanto isso aparece *aplica ao fim da
  chamada...*);
- transmita de novo e compare. Cada transmissão entra no histórico embaixo (ajuste e BER, a mais
  recente primeiro);
- **apertar** salva o ajuste com o menor BER; **segurar** sai e volta aos valores de antes.

O ajuste de TX acompanha na mesma medida (*(segue o RX)* na tela), porque nesses modems RX e TX usam
o mesmo cristal. Para calibrar só o RX: `set caltx 0` no console. Os ajustes também estão na página
web (*Modem Settings*, *RF Settings*, com o BER da última chamada) e no console: `calib`,
`set rxoffset -150`.

Um bom resultado é BER abaixo de 1 %. Se nunca fica abaixo de 3 %, confira a distância, o color code
e a antena antes de passar de uns 2 kHz para qualquer lado.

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

A interface web fala inglês, espanhol, português, italiano, francês, japonês, holandês e chinês simplificado. Ela segue o idioma
do navegador; o seletor no canto superior direito (EN, ES, PT, IT, FR, JA, NL, ZH) muda, e a escolha fica
guardada naquele navegador.

### Ao vivo { #live }

!!! tip "Pedido dos usuários"
    Uma página em tela cheia que mostra quem está falando num mapa-múndi. Serve para um tablet ou
    celular ao lado do rádio, uma TV na parede ou uma live (OBS).

![Ao vivo durante uma chamada](../assets/screens/web/live-call.png)

Abra `http://<hotspot>/live`, *Ao vivo* no menu, ou *⛶ Live* no cartão *On Air* do painel. Durante
uma chamada:

- uma linha sai do país de quem fala e chega até a sua estação pelo caminho mais curto do globo, e o
  mapa se aproxima para mostrar as duas pontas;
- o cartão mostra o indicativo com a bandeira, nome, cidade, estado e país, talkgroup e nome, slot,
  duração, a distância aproximada até você (do centro do país de quem fala até o seu quadrado do
  locator, escrita também sobre o arco) e o talker alias quando o rádio envia;
- chamada do seu rádio (*RF*) fica em verde, e o mapa se aproxima da sua região.

Sem ninguém falando, o mapa mostra o mundo centrado na sua estação, um ponto para cada país das
últimas estações ouvidas e a lista à direita, com o tempo de transmissão de cada uma (⏱). No topo ficam o seu indicativo, o quadrado do locator,
o modo, a rede e quantas chamadas e minutos de áudio houve hoje.

![Ao vivo em espera](../assets/screens/web/live-idle.png)

**Privacidade:** a página nunca mostra a sua posição exata, só o quadrado do locator de 4 caracteres
(uns 100 × 200 km). Quem fala aparece no centro do próprio país. Para esconder até o quadrado, use
`?hideme`.

**Leve:** o mapa, o script e o estilo ficam no cache do navegador (uns 15 KB comprimidos, baixados
uma vez). Depois disso a página só busca um JSON de menos de 1 KB: a cada 1,5 s durante uma chamada,
a cada 3 s parada, e nada com a aba escondida. O hotspot monta esse JSON no máximo a cada 0,7 s,
então várias telas abertas custam o mesmo que uma. As animações usam só o que o navegador acelera, e
param quando o sistema está com *reduzir movimento* ligado.

| Endereço | Para quê |
|---|---|
| `/live` | Mapa, cartão e lista (TV, tablet) |
| `/live?view=map` | Sem a lista |
| `/live?view=card` | Só o cartão de quem fala, ocupando a janela inteira (fonte de navegador no OBS) |
| `/live?view=card&bg=clear` | O mesmo com fundo transparente, por cima da câmera |
| `/live?hideme` | Sem a sua posição no mapa |

O botão ♫ toca dois bips curtos quando começa uma chamada (vem desligado; a escolha fica guardada no
navegador). ⛶ passa para tela cheia, e a tela não apaga com a página aberta, onde o navegador deixa.
Na vertical, o mapa fica numa faixa em cima e a lista embaixo. Usa o mesmo login das outras páginas.

<img src="../../assets/screens/web/live-phone.png" alt="Ao vivo no celular" width="260">

!!! tip "Numa live com o OBS"
    Adicione uma *Fonte de navegador* com `http://<hotspot>/live?view=card&bg=clear`, largura 1280 e
    altura 320, e coloque no canto da cena. O texto acompanha o tamanho da fonte. Com o login da
    interface ligado, entre uma vez pelo botão *Interagir* da fonte.

![Cartão para o OBS](../assets/screens/web/live-obs.png)

## Suas próprias capturas de tela

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
