# Modos de voz

O hotspot fala **DMR, C4FM (YSF e FCS), D-Star, M17, P25 e NXDN**, e consegue colocar um rádio C4FM num
talkgroup DMR. Um modo fica ativo por vez; a troca leva um segundo e não precisa reiniciar. Esta página é
o resumo de cada modo: o que programar no rádio e como escolher onde falar. Os detalhes estão em
[Redes](networks.md).

!!! info "Wiki dos modos"
    Para a história de cada modo, os rádios que falam esse modo, um exemplo completo de configuração do
    rádio e codeplugs prontos, veja a [Wiki dos modos](wiki/index.md).

| Seu rádio | Modo no hotspot | Onde você fala | Você precisa de |
|---|---|---|---|
| DMR | DMR | talkgroups do BrandMeister, TGIF, FreeDMR, ADN, DMR+, SystemX | DMR ID |
| DMR | DMR com um refletor XLX | um módulo XLX (A a Z) | DMR ID |
| Yaesu C4FM | YSF | refletores YSF ou salas FCS | indicativo |
| Yaesu C4FM (DN) | C4FM > DMR | um talkgroup DMR | DMR ID |
| D-Star | D-STAR | refletores XLX, DCS e XRF | indicativo |
| M17 | M17 | refletores M17 (mrefd), módulos de A a Z | indicativo |
| P25 | P25 | refletores P25 (o número é o talkgroup) | DMR ID |
| NXDN | NXDN | refletores NXDN (o número é o talkgroup) | NXDN ID |

Em todos os modos o rádio usa a **frequência do hotspot** para RX e TX (simplex).

## Trocar o modo

* **Tela:** aperte o knob → *Modo*, gire até o modo e aperte.
* **Página web:** o seletor *Modo ativo* do painel.
* **Console:** `mode dmr`, `mode ysf`, `mode dstar`, `mode m17`, `mode p25`, `mode nxdn`, `mode ysf2dmr`, `mode off`.

O modo fica salvo depois de reiniciar. *Desligado (sem modo de voz)* deixa o Wi-Fi e a página web
ligados com o modem quieto.

![Menu do knob](../assets/screens/tft-mode-menu-pt.png){ width="320" }
![Modo](../assets/screens/tft-mode-page-pt.png){ width="320" }

## DMR

**Rádio:** o color code do hotspot (1), **time slot 2**, um contato de chamada de grupo para o
talkgroup (por exemplo o TG 91) e os talkgroups na lista de grupos de recepção. A chamada privada 4000
desconecta; a chamada privada 9990 é o Parrot do BrandMeister.

**Escolher o talkgroup:** aperte o PTT nele pelo rádio, ou aperte o knob → *Talkgroups* e conecte pelo
hotspot (sem programar nada no rádio). Veja [Talkgroups](talkgroups.md).

## DMR num refletor XLX { #xlx }

!!! tip "Novo, a pedido dos usuários"
    A lista de refletores XLX está no hotspot: escolha o número e o módulo, sem precisar procurar
    endereço.

**Rádio:** o canal DMR acima, com o contato **TG 6** (chamada de grupo) no time slot 2. Opcional: as
chamadas privadas 4001 a 4026 trocam o módulo (A a Z) e a 4000 desconecta.

**Escolher o refletor:** na página web, *DMR Mode → DMR Network → Server → XLX reflector*. Depois, na
tela, aperte o knob → *Talkgroups*: *Refletores XLX* (a lista, uns 900), *Digitar número XLX*,
*Módulo* e *Desconectar*. Console: `xlx link 950 D`, `xlx module E`, `xlx off` para voltar ao seu
master.

![XLX na tela principal](../assets/screens/tft-xlx-home-pt.png){ width="320" }
![Menu XLX](../assets/screens/tft-xlx-chooser-pt.png){ width="320" }
![Lista XLX](../assets/screens/tft-xlx-list-pt.png){ width="320" }
![Módulo XLX](../assets/screens/tft-xlx-module-pt.png){ width="320" }

Detalhes: [Refletores XLX](networks.md#xlx).

## C4FM: refletores YSF

**Rádio (Yaesu):** um canal na frequência do hotspot, modo digital **DN** ou **VW**, DG-ID **00** (ou
desligado). O Wires-X não é usado.

**Escolher o refletor:** aperte o knob → *Refletores YSF*: *Favoritos*, *Por país*, *Todos (por nome)*
ou *Digitar um número*. Console: `ysf link 21080`, `ysf unlink`.

![YSF na tela principal](../assets/screens/tft-ysf-home-pt.png){ width="320" }
![Refletores YSF](../assets/screens/tft-ysf-chooser-pt.png){ width="320" }
![Por país](../assets/screens/tft-ysf-groups-pt.png){ width="320" }
![Lista de refletores](../assets/screens/tft-ysf-list-pt.png){ width="320" }

## C4FM: salas FCS { #fcs }

!!! tip "Novo, a pedido dos usuários"
    O FCS é a outra rede C4FM. No modo YSF o hotspot conecta um refletor YSF **ou** uma sala FCS.

**Rádio:** o mesmo canal C4FM do YSF.

**Escolher a sala:** aperte o knob → *Refletores YSF* → *Salas FCS*: *Salas favoritas*, *Digitar uma
sala* (por exemplo `00450` para FCS004-50), ou um servidor e depois uma sala. Console:
`ysf fcs 00450`, `ysf fcs list 4`.

![Item Salas FCS](../assets/screens/tft-ysf-fcs-pt.png){ width="320" }
![Servidores FCS](../assets/screens/tft-fcs-servers-pt.png){ width="320" }
![Salas FCS](../assets/screens/tft-fcs-rooms-pt.png){ width="320" }

Detalhes: [Salas FCS](networks.md#fcs-rooms).

## Rádio C4FM num talkgroup DMR { #c4fm-dmr }

!!! tip "Novo, a pedido dos usuários"
    Igual ao YSF2DMR do Pi-Star: o seu Yaesu fala num talkgroup DMR usando o login DMR que você já
    tem.

**Rádio:** o canal C4FM, mas **só em DN** (o VW não tem como ser convertido; a tela avisa).

**Escolher o talkgroup:** configure o DMR primeiro (ele usa o mesmo login). Depois aperte o knob →
*Modo* → *C4FM > DMR* e, no menu, *Talkgroup C4FM > DMR*: um dos seus favoritos do DMR ou *Digitar um
número*. Console: `xmode tg 91`, `mode ysf2dmr`.

![C4FM > DMR durante uma chamada](../assets/screens/tft-x2d-home-pt.png){ width="320" }
![Menu](../assets/screens/tft-x2d-menu-pt.png){ width="320" }
![Talkgroup](../assets/screens/tft-x2d-tg-pt.png){ width="320" }

Detalhes: [Rádio C4FM em talkgroups DMR](crossmode.md).

## D-Star

**Rádio:** um canal em modo DR na frequência do hotspot:

| Campo | Valor |
|---|---|
| MY | seu indicativo |
| RPT1 | indicativo do hotspot, letra do módulo na 8ª posição (`PA1ABC B`) |
| RPT2 | indicativo do hotspot, `G` na 8ª posição (`PA1ABC G`) |
| UR | `CQCQCQ` |

**Escolher o refletor:** aperte o knob → *Refletores D-Star*: favoritos, XLX / DCS, XRF ou digite um
número XLX, depois o módulo. Pelo rádio: UR `XLX123BL` conecta, `       U` desconecta. Console:
`dstar link XLX123 B`. Os refletores REF (DPlus) não são suportados.

![D-Star na tela principal](../assets/screens/tft-ds-home-pt.png){ width="320" }
![Refletores D-Star](../assets/screens/tft-ds-chooser-pt.png){ width="320" }
![Lista de refletores](../assets/screens/tft-ds-list-pt.png){ width="320" }

## M17

**Rádio:** um canal M17 na frequência do hotspot, origem = seu indicativo, CAN 0. O destino pode ser
qualquer um: as chamadas vão para o refletor conectado.

**Escolher o refletor:** aperte o knob → *Refletores M17* → *Lista de refletores*, depois o módulo.
Pelo rádio: destino `M17-XOR C` conecta, `UNLINK` desconecta, `ECHO` é o teste de eco. Console:
`m17 link M17-XOR C`.

Detalhes: [M17](m17.md).

## P25

**Rádio:** um canal P25 convencional na frequência do hotspot, **NAC 293**, o talkgroup do refletor
(por exemplo 10200). O ID do seu rádio é o seu DMR ID.

**Escolher o talkgroup:** aperte o knob → *Talkgroups P25*, ou chame outro talkgroup da lista pelo
rádio (o TG 9999 desconecta). Console: `p25 link 10200`.

![P25 na tela principal](../assets/screens/tft-p25-home-pt.png){ width="320" }
![Talkgroups P25](../assets/screens/tft-p25-chooser-pt.png){ width="320" }
![Lista P25](../assets/screens/tft-p25-list-pt.png){ width="320" }

## NXDN

**Rádio:** um canal NXDN convencional na frequência do hotspot, **NXDN 4800 (6,25 kHz)**, **RAN 1**,
chamada de grupo para o talkgroup do refletor (por exemplo 65000).

**Escolher o talkgroup:** aperte o knob → *Talkgroups NXDN*, ou chame pelo rádio (o TG 9999
desconecta). Console: `nxdn link 65000`.

![NXDN na tela principal](../assets/screens/tft-nxdn-home-pt.png){ width="320" }
![Talkgroups NXDN](../assets/screens/tft-nxdn-chooser-pt.png){ width="320" }

## Ouvir no navegador { #player }

O botão 🔊 na barra de cima da página web abre o **player**: uma janelinha que toca a chamada que está
passando pelo hotspot, no navegador, com cerca de meio segundo de atraso. Ele toca os sete modos de voz:
**DMR**, **M17**, **P25**, **D-Star**, **NXDN** e **YSF** nos modos largo (VW) e normal (DN), vindos do
refletor e do seu rádio. Chamadas criptografadas ficam em silêncio. Num talkgroup do BrandMeister, a página
Live também tem o link **Ouvir na Hoseline**.

Na primeira vez, o navegador carrega o decodificador de voz (uns 200 KB) do GitHub e entrega uma cópia
ao hotspot, que guarda no LittleFS para as próximas. O player e os decodificadores são trabalho do
PD2EMC no firmware original; os decodificadores são o Codec 2 e os decodificadores IMBE e D-Star do
RadioFoundry e o dmr-vocoder do VA3BPF para AMBE+2, usado com a permissão dele para o radioamadorismo
(créditos na página License).

### Falar pelo player (M17) { #talk }

No modo **M17**, com um refletor ligado, o player mostra também o botão **Segure para falar**. Segure (ou a
barra de espaço) e fale; solte para parar. Com **Toque para começar, toque para parar** marcado, um toque
começa e o outro para, e o botão de play/pause do fone ou do fone de ouvido Bluetooth faz o mesmo enquanto o
player está tocando. O navegador grava o microfone e codifica o Codec 2 ele mesmo; o hotspot manda para o
refletor como uma chamada do seu indicativo, só pela rede (ele não transmite isso em RF). Com uma chamada no
ar o botão responde "ocupado", e a fala para depois de 3 minutos.

- **O microfone precisa de HTTPS.** O navegador só abre o microfone em página segura, e o hotspot fala HTTP.
  Ponha o hotspot atrás de um proxy reverso com HTTPS na sua rede (Traefik, Caddy, nginx) ou, no Chrome ou
  no Edge (no Android também), inclua o endereço do hotspot em
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure`. No iPhone e no iPad só HTTPS funciona.
- **Fone Bluetooth:** pareie com o celular ou o computador. O ESP32-S3 só tem Bluetooth LE, sem os perfis
  Classic que um fone usa (A2DP, HFP), então o hotspot não consegue parear um fone sozinho.
- Por enquanto só M17. Os outros modos precisam de um codificador de voz no navegador; o DMR espera a
  permissão do autor para usar o codificador dele.

## O que já foi testado no ar

A parte de rede de todos os modos foi testada em refletores e talkgroups de verdade. Chamadas de um
rádio real foram testadas no DMR. Nos outros modos a parte de rádio segue o software de referência (o
MMDVMHost e os gateways do G4KLX) e os vetores de teste, mas ainda não foi experimentada com um rádio
de verdade. Se você usar um deles, conte como foi na [Ajuda](help.md): ajuda todo mundo.
