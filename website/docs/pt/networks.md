---
description: "Todas as redes DMR Homebrew no hotspot ESP32: BrandMeister, TGIF, FreeDMR, XLX, ADN, SystemX e outras, com servidor, porta e opções de cada uma."
---

# Redes

Todas as redes abaixo falam o mesmo protocolo **Homebrew (MMDVM)**, então o hotspot se conecta a
todas da mesma forma: só mudam o host, a porta, a senha e as opções. Na página web
(*DMR Mode → DMR Network*) escolha um master da lista e a porta e a senha pública são preenchidas
para você.

| Rede | Porta | Senha | Opções (RPTO) | Observações |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Pessoal: *SelfCare → Hotspot Security* | Não usadas: defina os talkgroups estáticos no SelfCare | Escolha o master do seu país (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Pessoal: *tgif.network → User Security* | Não usadas | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Itália: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | As opções têm suporte completo. |
| **ADN Systems** | 62031 | `passw0rd` | Mesma sintaxe da FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Os masters são informados por endereço IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Refletores XLX** | **62030** | Qualquer uma (`passw0rd`) | Não usadas | Escolha *XLX reflector* na lista e depois o refletor e o módulo: veja [Refletores XLX](#xlx). |

Os talkgroups estáticos do BrandMeister e do TGIF também podem ser gerenciados pelo hotspot, com uma
chave de API: veja o [gerenciador BrandMeister](talkgroups.md#bm-manager).

Fontes: a [lista de hosts DMR do Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), os sites
das redes e o código do [DMRGateway](https://github.com/g4klx/DMRGateway). Os hosts mudam: se um
master parar de responder, consulte a página da própria rede.

## Refletores XLX { #xlx }

!!! tip "A pedido dos usuários"
    Um refletor XLX pode ser a rede DMR do hotspot: escolha o refletor na lista XLX e um módulo (A a
    Z), sem precisar procurar endereço. O seu master do BrandMeister (ou de outra rede), a senha e as
    opções continuam salvos e voltam quando você escolhe um master de novo.

!!! warning "Testado no ar em parte"
    Feito a partir do código do refletor XLX (xlxd) e do jeito que o DMRGateway (Pi-Star, WPSD) conversa
    com ele. O login, a conexão do módulo e a volta para o BrandMeister foram testados num refletor de
    verdade (XLX062, módulo D). O áudio nos dois sentidos ainda não foi conferido: relatos são bem-vindos.

Como funciona:

* O hotspot entra no refletor pela porta UDP **62030** com o seu **DMR ID** (os refletores XLX só
  aceitam IDs que conhecem, então o sufixo ESSID fica de fora). A senha não é conferida; o hotspot manda
  `passw0rd`.
* Depois de cada login (inclusive depois de uma reconexão) ele conecta o módulo com uma **chamada
  privada** curta no TS2: 4001 para o módulo A, 4002 para o B, até 4026 para o Z. Para trocar de
  módulo ele manda primeiro a 4000 e depois o novo.
* O áudio do refletor chega no seu rádio como **chamada de grupo para o TG 6 no TS2** (o refletor manda
  TG 9; o hotspot entrega ao rádio como TG 6, igual ao Pi-Star). Tudo o que você transmite como chamada
  de grupo no TS2 vai para o módulo conectado.
* A tela mostra o refletor e o módulo (`XLX950 D`) no lugar do talkgroup.

Passo a passo:

1. Programe um canal no rádio: frequência do hotspot, o color code do hotspot, **TS2**, contato
   **TG 6** (chamada de grupo) e o TG 6 na lista de grupos de recepção. Opcional: contatos de chamada
   privada de 4001 a 4026 para trocar o módulo pelo rádio, e 4000 para desconectar.
2. Na web: **DMR Mode → DMR Network → Server**, escolha **XLX reflector (choose below)** no fim da
   lista.
3. Digite o número do refletor em *XLX reflector* (por exemplo `950`) ou escolha nas sugestões: o nome
   ou o país e o módulo inicial do refletor aparecem logo abaixo. Escolha o **módulo**.
4. **Link now (no restart)** conecta na hora. **Save** guarda para a próxima partida (e reinicia).
5. Aperte o PTT no TG 6. O log mostra `Connected to XLX950` e `linking module D`.

Na tela do hotspot: aperte o knob → **Talkgroups**. Com o XLX como rede, esse menu traz *Refletores
XLX* (a lista), *Digitar número XLX*, *Módulo* (gire para escolher de A a Z, aperte para conectar) e
*Desconectar*.

Console: `xlx` (estado), `xlx list [texto]`, `xlx link 950 D`, `xlx module E`, `xlx off` (volta para o
master).

Pelo rádio: uma chamada privada de 4001 a 4026 conecta esse módulo quando nenhum está conectado (mande a
4000 antes para trocar); uma chamada privada para a 4000 desconecta.

A lista de refletores (uns 900) é baixada quando precisa do
[XLXHosts.txt do pistar.uk](https://www.pistar.uk/downloads/XLXHosts.txt) (número, endereço, módulo
inicial), com o [registro XLX](http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster) como reserva, e os
nomes e países vêm da lista de refletores do registro. Ela fica guardada por 7 dias. O endereço do
refletor escolhido também fica salvo, então o hotspot conecta ao ligar mesmo sem a lista.

Os perfis também guardam a escolha do XLX: um perfil salvo enquanto estava no XLX carrega o mesmo
refletor e o mesmo módulo.

| Problema | Causa usual |
|---|---|
| *Waiting for the XLX list* | Ainda sem internet, ou os servidores da lista não responderam: o hotspot continua tentando |
| Nenhuma resposta ao login | O refletor está fora do ar ou não tem DMR, ou o seu DMR ID ainda não está na base dele (IDs novos levam um dia) |
| Conectado, mas não se ouve nada | O módulo está quieto, ou o rádio não está no TG 6 / TS2 (confira a lista de grupos de recepção) |

## Master de reserva

*Fallback server* recebe um segundo master **da mesma rede**. Depois que as tentativas de login no
primeiro falham, o hotspot passa para o segundo e registra isso no log. Deixe vazio para ficar em um só.

## Opções (RPTO) { #options-rpto }

O campo *Options* é enviado após o login, exatamente como digitado (no máximo 255 caracteres). É por
ele que FreeDMR, ADN, DMR+ e SystemX definem talkgroups estáticos, o refletor padrão, o idioma dos
anúncios de voz e mais. BrandMeister e TGIF o ignoram.

Exemplo para FreeDMR, TG 91 estático no slot 2, apenas um talkgroup de cada vez, temporizador de 10 minutos:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problemas de login { #login-problems }

Quando o master recusa o hotspot, ele responde *NAK*; o console (`diag`) e o log dizem em qual
etapa, e o que isso costuma significar:

| Recusado em | Causa usual |
|---|---|
| Login | O DMR ID (ou ID + ESSID) não é conhecido ou não é permitido nesta rede |
| Password | Senha do hotspot errada. BrandMeister e TGIF usam a senha pessoal da página de self-care deles, não a senha da sua conta |
| Configuration | Este ID já está conectado em outro hotspot: dê a cada hotspot o seu próprio ESSID |
| Running | O master derrubou a sessão: muitas vezes o mesmo ID fez login em outro lugar |
| No answer | O host está errado, fora do ar ou bloqueado pela sua internet: não é problema de senha |

## Perfis

!!! tip "A pedido dos usuários"
    Um hotspot de bolso muda de lugar: casa, o radioclube, uma viagem. Os **perfis** guardam os ajustes
    de rede e de rádio de cada lugar e trocam todos de uma vez, como o gerenciador de perfis do WPSD.

Um perfil guarda exatamente os ajustes de rede e de rádio: a origem DMR (rede ou relé ESP-NOW), master e
master reserva, porta, senha, opções (RPTO), o sufixo do ID do hotspot (ESSID), frequência de RX e TX,
color code, potência RF, os talkgroups favoritos, *um talkgroup por vez* e o talkgroup ligado pelo
hotspot quando você salvou. Redes Wi-Fi, login da web, tela, idioma e serviços (Telegram, MQTT,
DAPNET...) **não** fazem parte de um perfil: ficam como estão.

Até **5 perfis**, cada um com um nome de até 16 caracteres.

- **Página web**: *DMR Mode*, cartão **Perfis**. Escolha um número, digite um nome e salve os ajustes
  atuais; cada perfil salvo mostra rede, servidor, frequência, color code e talkgroup, com *Carregar*,
  *Renomear* e *Apagar*. A senha nunca aparece: a página só sabe que há uma salva.
- **No hotspot**: aperte o botão, **Profiles**. O perfil ativo tem um ponto verde; aperte um para
  carregá-lo. A última linha, *Salvar o atual como perfil novo*, salva os ajustes em uso como *Profile N*.
- **Console**: `profile list`, `profile save 2 Clube`, `profile load 2`, `profile rename 2 Clube`,
  `profile del 2` (veja [Console](console.md)).

Carregar um perfil aplica os ajustes dele, salva como os atuais e entra de novo na rede dele **sem
reiniciar**: o hotspot fecha a sessão com o master antigo, entra no novo, manda a nova frequência e o
color code para o modem e, depois do login, liga o talkgroup do perfil. Só um perfil que troca entre uma
rede e o relé ESP-NOW reinicia o hotspot.

Os perfis ficam na flash interna (`/profiles/<n>.json`, sem a senha) e as senhas deles na memória de
ajustes (NVS), como os ajustes principais. Eles **não** entram no *Export configuration* nem nos
snapshots de configuração: depois de *Reset all settings* os arquivos ficam, mas as senhas não, e ao
carregar um a senha em uso é mantida (salve de novo com a senha certa).
## Relatório de posição APRS

!!! tip "Pedido dos usuários"
    Como no Pi-Star, o hotspot pode aparecer no mapa APRS (aprs.fi e outros).

Na interface web: **Mensagens → Posição APRS**. Desligado por padrão.

| Configuração | Padrão | Observações |
|---|---|---|
| Ativar | Desligado | |
| SSID | 10 | Enviado como `INDICATIVO-10`; 0 significa sem SSID |
| Intervalo | 30 min | Mínimo de 10 min |
| Símbolo | `/r` | Tabela e código, dois caracteres |
| Comentário | `ESP32 MMDVM Hotspot <frequência> MHz CC<color code>` | Até 60 caracteres |
| Latitude, longitude | A localização do Config. do hotspot | Graus decimais. *Usar a localização deste celular* preenche pelo navegador |

O hotspot conecta em `rotate.aprs2.net:14580`, entra com o seu indicativo e o passcode padrão do
APRS-IS (calculado a partir do indicativo, nada para digitar), envia um relatório de posição e
desconecta. O primeiro sai um minuto depois de ligar, ou na hora em que você ativa a opção, e depois
um por intervalo. Roda numa tarefa própria em segundo plano, então um servidor lento nunca afeta o
áudio DMR. Cada relatório fica no log (`[APRS]`). Console: `aprs` mostra o estado e o último resultado,
`aprs now` envia um na hora.

!!! note "Só internet"
    Isto só informa a posição à rede APRS-IS pela internet. O hotspot não transmite APRS por RF e nada
    é enviado pelo DMR.

*Usar a localização deste celular* precisa de um navegador que entregue a localização à página. A
maioria só faz isso em páginas seguras (https) e a página do hotspot é http, então talvez você precise
digitar as coordenadas (qualquer app de mapas mostra).
## YSF (System Fusion)

!!! tip "A pedido dos usuários"
    O hotspot também fala **Yaesu System Fusion (C4FM)** por refletores YSF. Um modo fica ativo por
    vez: DMR ou YSF. A troca leva um segundo e não precisa reiniciar.

!!! warning "Ainda não testado no ar"
    A parte de rede foi testada (lista de refletores, conexão, chamadas do refletor para o rádio), mas
    chamadas de um rádio YSF ainda não foram testadas no ar. Se você usar, conte como foi na
    [Ajuda](help.md).

**Escolher o modo.** Na tela: aperte o knob → *Modo* → *YSF*. Na página web: o seletor *Modo ativo* do
painel, ou *Modo YSF → Usar YSF como modo ativo*. No console: `mode ysf` (e `mode dmr` para voltar). A
escolha fica salva depois de reiniciar. O hotspot não varre os modos sozinho: funciona o modo ativo.

**Escolher o refletor.** A lista de refletores YSF (a
[lista de hosts YSF do Pi-Star](https://www.pistar.uk/downloads/YSF_Hosts.txt)) é baixada na primeira
vez que você abre e fica guardada por uma semana.

* Tela: aperte o knob → *Refletores YSF*: favoritos, por país, todos por nome, ou digite o número do
  refletor. *Pôr nos favoritos* guarda o conectado na sua lista.
* Página web: *Modo YSF → Refletor*: busque por nome, descrição ou número, filtre por país, marque
  favoritos com a estrela, ou digite um host e uma porta que não estão na lista.
* Console: `ysf link 21080`, `ysf link <nome>`, `ysf link host:porta`, `ysf unlink`, `ysf find <texto>`.

O refletor salvo é conectado de novo a cada partida (ajuste *Conectar o refletor salvo ao iniciar*).

**O rádio.** Programe um canal C4FM na frequência do hotspot, modo digital *DN* ou *VW*, sem DG-ID (ou
00). A tela mostra quem está falando, o refletor e se a chamada vem do seu rádio (RF) ou do refletor
(NET); o nome vem do RadioID pelo indicativo, quando a estação tem cadastro.

**Ajustes** (*Modo YSF → Ajustes do YSF*): sufixo do indicativo (enviado como *INDICATIVO-SUFIXO*;
deixe vazio, a não ser que o refletor peça), tempo de espera, nível de TX (0 = o global) e desvio
baixo.

Não suportado: comandos Wires-X do rádio (o refletor é escolhido no hotspot). Para usar um rádio C4FM
em talkgroups DMR, veja [Rádio C4FM em talkgroups DMR](crossmode.md).

### Salas FCS { #fcs-rooms }

!!! tip "A pedido dos usuários"
    O FCS é a outra rede de refletores do System Fusion, ao lado do YSF. No modo YSF o hotspot conecta
    **ou** um refletor YSF **ou** uma sala FCS, um de cada vez. Conectar um desconecta o outro.

Uma sala se escreve *FCSsss-rr*: servidor *sss* e sala *rr*, por exemplo *FCS004-50* (número `00450`).
Cada servidor responde em `fcssss.xreflector.net`, porta UDP 62500. O protocolo segue o YSFGateway do
G4KLX: o hotspot manda um *PING* com os seis primeiros caracteres do seu indicativo a cada 0,8 s, manda
as suas frequências, o locator (pela latitude e longitude do hotspot) e o DMR ID quando a sala
responde, e *CLOSE* quando você desconecta. O sufixo do indicativo dos ajustes do YSF não é usado no
FCS.

Os nomes das salas vêm da
[lista de hosts FCS do Pi-Star](https://www.pistar.uk/downloads/FCS_Hosts.txt) (a lista do
xreflector.net), baixada na primeira vez que você abre as salas FCS e guardada por uma semana. Salas
sem nome (*nn*) não aparecem na lista, mas ainda podem ser conectadas pelo número. Quando não dá para
baixar a lista, o hotspot usa a lista de servidores embutida: qualquer sala ainda pode ser digitada.

* Tela: aperte o knob → *Refletores YSF* → *Salas FCS*: *Salas favoritas*, *Digitar uma sala*
  (`00450`), ou um servidor e depois uma das salas dele. *Pôr nos favoritos* na página do YSF guarda a
  sala conectada nas suas salas favoritas.
* Página web: *Modo YSF → Salas FCS*: digite o número de uma sala, ou busque por nome ou número, filtre
  por servidor, marque favoritos com a estrela.
* Console: `ysf fcs 00450` (também `FCS00450` ou `FCS004-50`), `ysf fcs list`, `ysf fcs list 4`,
  `ysf fcs find <texto>`, `ysf fcs fav [<sala>]`; `ysf unlink` sai da sala.

!!! warning "Testado no ar em parte"
    A conexão com o FCS segue o código do YSFGateway. A lista de salas (umas 1400) e a conexão foram
    testadas em salas de verdade (FCS001-00, -01 e -06 responderam a todas as consultas). Não passou
    voz durante o teste, então o áudio ainda precisa ser confirmado: se você usar, conte como foi na
    [Ajuda](help.md).

## D-Star { #d-star }

!!! tip "A pedido dos usuários"
    O hotspot também fala **D-Star** pelos refletores DCS, XLX e XRF. Um modo fica ativo por vez:
    DMR, YSF ou D-Star. A troca leva um segundo e não precisa reiniciar.

!!! warning "Ainda não testado no ar"
    A parte de rede foi testada (conexões DCS e XRF, chamadas do refletor), mas chamadas de um rádio
    D-Star, os comandos UR e o teste de eco ainda não foram testados no ar. Se você usar, conte como foi
    na [Ajuda](help.md).

**Escolhendo o modo.** Na tela: aperte o botão → *Modo* → *D-STAR*. Na página web: o seletor
*Modo ativo* no painel, ou *Modo D-Star → Tornar o D-Star o modo ativo*. No console: `mode dstar`. A
escolha fica guardada depois de reiniciar.

**Refletores suportados.**

| Tipo | Protocolo | Exemplo |
|---|---|---|
| XLX | DCS (UDP 30051) | `XLX123 B` |
| DCS | DCS (UDP 30051) | `DCS001 C` |
| XRF | DExtra (UDP 30001) | `XRF012 A` |
| REF | DPlus | não suportado |

Os refletores REF (DPlus) só aceitam gateways registrados na rede D-Star, então o hotspot não consegue
conectar neles. A maioria também é alcançável por um refletor XLX ou DCS: use esse. As listas de
refletores ([DCS](https://www.pistar.uk/downloads/DCS_Hosts.txt) e
[XRF](https://www.pistar.uk/downloads/DExtra_Hosts.txt), do Pi-Star) são baixadas na primeira vez que
você abre e guardadas por uma semana.

* Tela: aperte o botão → *Refletores D-Star*: favoritos, XLX / DCS, XRF, ou digite um número XLX;
  depois gire até a letra do módulo e aperte para conectar. *Adicionar aos favoritos* guarda o refletor
  e o módulo conectados na sua lista.
* Página web: *Modo D-Star → Refletor*: busque por nome ou host, filtre por tipo, marque favoritos com
  estrela ou digite um nome. Os botões *Vincular* usam o módulo escolhido no topo.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <texto>`, `dstar fav XLX123 B`.

O refletor salvo é conectado de novo a cada início (ajuste *Conectar o refletor salvo ao iniciar*).

**O rádio.** Programe um canal D-Star (modo DR) na frequência do hotspot:

| Campo | Valor |
|---|---|
| MY | seu indicativo |
| RPT1 | o indicativo do hotspot com a letra do módulo na 8ª posição, por exemplo `PA1ABC B` |
| RPT2 | o indicativo do hotspot com `G` na 8ª posição, por exemplo `PA1ABC G` |
| UR | `CQCQCQ` para falar no refletor |

A letra do módulo é a de *Ajustes D-Star* (B por padrão). O hotspot aceita qualquer RPT1 e RPT2, mas
com esses valores o rádio se comporta como no Pi-Star.

**Comandos pelo rádio (campo UR).** Coloque o comando no UR, aperte o PTT por um segundo e solte. O
hotspot executa, nunca manda para o refletor, e responde com uma transmissão curta cujo texto mostra o
resultado no rádio:

| UR | Faz |
|---|---|
| `XLX123BL` | conecta XLX123 módulo B (refletor, módulo, `L`); também `DCS001CL`, `XRF012AL` |
| `       U` | desconecta (7 espaços e depois `U`) |
| `       I` | informa qual refletor está conectado |
| `       E` | teste de eco: o que você fala é reproduzido quando solta o PTT |

Volte o UR para `CQCQCQ` para falar. As respostas podem ser desligadas em *Ajustes D-Star*.

**A tela** mostra quem está falando, o nome (do RadioID pelo indicativo, quando a estação tem), o
refletor e o módulo, se a chamada vem do seu rádio (RF) ou do refletor (NET), e o texto que o rádio
envia (dados lentos).

**Ajustes** (*Modo D-Star → Ajustes D-Star*): módulo do hotspot, sufixo das respostas do hotspot,
responder pelo rádio após comandos UR, nível de TX (0 = o global) e *Conectar o refletor salvo ao
iniciar*.

Não suportado: refletores REF (DPlus), roteamento por indicativo via ircDDB (UR = um indicativo),
GPS / DPRS e dados rápidos.

## P25

!!! tip "A pedido dos usuários"
    O hotspot também fala **APCO P25 (fase 1)** por refletores P25. É mais um modo ativo, como o YSF: a
    troca leva um segundo e não precisa reiniciar.

!!! warning "Ainda não testado no ar"
    As chamadas da rede para o rádio foram testadas, mas chamadas de um rádio P25 ainda não foram
    testadas no ar. Se você usar, conte como foi na [Ajuda](help.md).

**Escolher o modo.** Na tela: aperte o botão → *Modo* → *P25*. Na página web: *P25 Mode → Tornar P25 o
modo ativo*. No console: `mode p25` (e `mode dmr` para voltar).

**Escolher o talkgroup.** No P25 o número do refletor é o talkgroup (por exemplo 10200). A lista de
refletores (a [lista de hosts P25 do Pi-Star](https://www.pistar.uk/downloads/P25_Hosts.txt)) é baixada
quando o modo começa e guardada por uma semana.

* Tela: aperte o botão → *Talkgroups P25*: favoritos, todos, ou digite o número. *Adicionar aos
  favoritos* guarda o conectado na sua lista.
* Página web: *P25 Mode → Talkgroup*: busque por número ou host, marque os favoritos com a estrela, ou
  digite número, host e porta que não estão na lista.
* Console: `p25 link 10200`, `p25 link 12345 host:porta`, `p25 unlink`, `p25 find <texto>`, `p25 fav`.
* Rádio: com *Seguir o talkgroup do rádio* ligado (o padrão), uma chamada para outro talkgroup da lista
  conecta esse, como faz o P25Gateway. O TG 9999 desconecta.

As chamadas do seu rádio sempre vão para o talkgroup conectado. O talkgroup salvo é conectado de novo a
cada início (opção *Conectar o talkgroup salvo ao iniciar*).

**O rádio.** Programe um canal P25 convencional na frequência do hotspot com NAC 293 e o talkgroup do
refletor. O ID do seu rádio é o seu ID DMR: a tela mostra quem fala com o nome do RadioID.

**Configurações** (*P25 Mode → Configurações P25*): NAC (3 dígitos hexadecimais; F7E aceita qualquer
NAC), tempo de espera, nível de TX (0 = o global), conectar ao iniciar e seguir o rádio. Console:
`p25 nac 293`, `p25 follow off`.

Não suportado: fase 2 (TDMA), trunking e dados (TSDU, PDU).

## NXDN

!!! tip "A pedido dos usuários"
    O hotspot também fala **NXDN** (Kenwood NXDN, Icom IDAS) por refletores NXDN. É mais um modo ativo,
    como o YSF: a troca leva um segundo e não precisa reiniciar.

!!! warning "Ainda não testado no ar"
    As chamadas da rede para o rádio foram testadas, mas chamadas de um rádio NXDN ainda não foram
    testadas no ar. Se você usar, conte como foi na [Ajuda](help.md).

**Escolher o modo.** Na tela: aperte o botão → *Modo* → *NXDN*. Na página web: *NXDN Mode → Tornar NXDN
o modo ativo*. No console: `mode nxdn`.

**Escolher o talkgroup.** Como no P25, o número do refletor é o talkgroup (por exemplo 65000). A lista
(a [lista de hosts NXDN do Pi-Star](https://www.pistar.uk/downloads/NXDN_Hosts.txt)) é baixada quando o
modo começa e guardada por uma semana. A tela (*Talkgroups NXDN*), a página web (*NXDN Mode →
Talkgroup*) e o console (`nxdn link 65000`, `nxdn unlink`, `nxdn find <texto>`, `nxdn fav`) funcionam
como no P25, e também *Seguir o talkgroup do rádio* (o TG 9999 desconecta).

**O rádio.** Programe um canal NXDN convencional na frequência do hotspot: NXDN 4800 (6,25 kHz), RAN 1,
chamada de grupo para o talkgroup do refletor. O seu ID NXDN vem do RadioID: a tela mostra quem fala com
o indicativo da base NXDN do RadioID.

**Configurações** (*NXDN Mode → Configurações NXDN*): RAN (de 0 a 63), tempo de espera, nível de TX,
conectar ao iniciar e seguir o rádio. Console: `nxdn ran 1`.

Não suportado: NXDN 9600 (12,5 kHz), trunking e chamadas de dados.
