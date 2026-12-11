---
description: "Yaesu System Fusion (C4FM) no ESP32 MMDVM Hotspot CE: história, rádios Yaesu compatíveis, refletores YSF e salas FCS, o que não é suportado (Wires-X), e passo a passo no hotspot e nos rádios FT5D, FT-70D e FTM."
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-pt.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajuste rápido</p>
<div class="ce-quick__item"><span>Frequência</span><strong>434,000 MHz</strong><small>simplex, padrão do hotspot</small></div>
<div class="ce-quick__item"><span>Acesso do rádio</span><strong>DG-ID 00</strong><small>modo DN (VW também funciona no YSF)</small></div>
<div class="ce-quick__item"><span>Sua identidade</span><strong>Indicativo</strong><small>configurado no rádio</small></div>
<div class="ce-quick__item"><span>Onde falar</span><strong>YSF · FCS</strong><small>refletores e salas</small></div>
</div>

## O que é { #what-it-is }

O System Fusion é o modo digital da Yaesu. Ele usa modulação **C4FM** num canal de 12,5 kHz e tem
vários modos de transmissão: **V/D** (aparece como **DN** no rádio: voz com o codec AMBE+2 em metade do
canal, dados na outra metade), **Voice FR** (aparece como **VW**: o canal inteiro para voz, codec IMBE),
**Data FR** (dados em alta velocidade) e FM analógico comum. Num hotspot, "YSF" é o nome do protocolo de
rede e dos refletores.

**História.** A Yaesu lançou o System Fusion em setembro de 2013 com o portátil FT1D, o móvel FTM-400D
e a repetidora DR-1. A ligação pela internet da própria Yaesu é o **WIRES-X**, que passa pelos
equipamentos de nó da Yaesu. Os hotspots usam outro caminho: os **refletores YSF**, escritos primeiro
por Jonathan Naylor G4KLX em 2016 como parte do software MMDVM, e as salas **FCS**, uma segunda rede de
refletores (servidores em `xreflector.net`). O próprio FAQ da Yaesu lembra que os hotspots se conectam a
refletores YSF ou FCS, que não fazem parte da rede WIRES-X.

## Compatibilidade { #compatibility }

**Rádios.** Qualquer rádio Yaesu System Fusion:

| Família de rádios | Exemplos | Observações |
|---|---|---|
| Portáteis | FT5D, FT-70D; antes FT1D, FT3D | DN e VW funcionam nos refletores YSF; só DN no C4FM > DMR |
| Móveis | série FTM-310D, FTM-510D; antes FTM-400D, FTM-300D | Igual |
| Repetidoras | DR-1, DR-2X, DR-3X | Não são usadas com um hotspot |

**Redes.** Refletores YSF (a lista de hosts YSF do Pi-Star, por número, nome ou país) e salas FCS
(`FCSsss-rr`). Um rádio C4FM também pode falar num **talkgroup DMR** pelo
[modo cruzado C4FM > DMR](cross-modes.md).

**O que este hotspot faz no C4FM**

| Recurso | Suportado |
|---|---|
| Voz de e para refletores YSF e salas FCS | Sim, DN e VW passam sem alteração |
| Indicativo e nome de quem chama na tela | Sim (nome pelo RadioID, a partir do indicativo) |
| Escolher o refletor ou a sala na tela, na página web ou no console | Sim |
| Comandos **Wires-X** pelo rádio (a tecla Wires-X, busca de salas, trocar de sala pelo rádio) | **Não**: escolha o refletor no hotspot |
| Roteamento por DG-ID (DGIdGateway: DG-IDs diferentes para refletores diferentes) | Não: um refletor por vez |
| Rádio C4FM num talkgroup DMR | Sim, [C4FM > DMR](cross-modes.md), só DN |

!!! warning "Ainda não testado no ar"
    A parte de rede foi testada (lista de refletores, conexão, chamadas do refletor para o rádio), mas
    chamadas de um rádio C4FM ainda não foram testadas no ar. A conexão FCS foi testada em salas de
    verdade; o áudio ainda precisa ser confirmado. Se você experimentar, conte como foi na
    [Ajuda](../help.md).

## Usando no hotspot { #using-it-on-the-hotspot }

A identidade no C4FM é o seu **indicativo**.

**Escolha o modo**

* Tela: aperte o knob → *Modo: ...* → *YSF*.
* Página web: *Modos → Modo YSF* → *Usar YSF como modo ativo*, ou o seletor *Modo ativo*.
* Console: `mode ysf`.

**Conecte um refletor YSF**

* Tela: aperte o knob → *Refletores YSF*: *Favoritos*, *Por país*, *Todos (por nome)*, *Digitar um
  número*. *Pôr nos favoritos* guarda o conectado; *Desconectar* derruba.
* Página web: *Modo YSF → Refletor*: busque por nome, descrição ou número, filtre por país, aperte
  *Vincular*. Um refletor que não está na lista pode ser digitado como host e porta.
* Console: `ysf link 21080`, `ysf link <name>`, `ysf link host:port`, `ysf unlink`, `ysf find <text>`.

**Ou uma sala FCS**

* Tela: aperte o knob → *Refletores YSF* → *Salas FCS*: salas favoritas, digite o número de uma sala
  (`00450` é FCS004-50), ou um servidor e depois uma sala.
* Página web: *Modo YSF → Salas FCS*.
* Console: `ysf fcs 00450` (também `FCS004-50`), `ysf fcs list 4`, `ysf fcs find <text>`.

Conectar uma sala desconecta o refletor YSF, e o contrário também. O que estiver salvo é conectado de
novo a cada inicialização. Detalhes: [Redes: YSF](../networks.md#ysf-system-fusion) e
[Salas FCS](../networks.md#fcs-rooms).

**Ajustes** (*Modo YSF → Ajustes do YSF*): sufixo do indicativo (deixe vazio, a não ser que o refletor
peça um), tempo de espera, nível de TX (0 = o global), desvio baixo, *Conectar o refletor salvo ao
iniciar*.

## Configurando o rádio { #setting-up-the-radio }

**Exemplo completo** com os padrões do hotspot:

| Ajuste | Valor |
|---|---|
| Frequência | 434,000 MHz |
| Shift | nenhum (simplex) |
| Modo | **DN** (VW também funciona nos refletores YSF; DN é obrigatório no C4FM > DMR) |
| DG-ID | **00** para TX e RX (ou DG-ID desligado) |
| Potência | o nível mais baixo |
| Indicativo | o seu indicativo, configurado no rádio |

### Yaesu FT5D, FT3D, FT-70D (portáteis)

1. Sintonize o VFO (ou uma memória) em **434,000 MHz**, simplex: confira se o rádio não coloca um
   shift de repetidora nessa frequência.
2. Aperte a tecla **D/X** (MODE em alguns modelos) até o display mostrar **DN**.
3. Coloque o **DG-ID** em 00 para transmitir e receber. O nome do menu muda conforme o modelo; procure
   por *DG-ID*.
4. Coloque a potência no nível mais baixo e salve a frequência numa memória.
5. Aperte o PTT: a tela do hotspot mostra o seu indicativo e o refletor.

### Yaesu FTM-310D, FTM-510D, FTM-300D, FTM-400D (móveis)

Os mesmos passos na banda que você usa: frequência 434,000 MHz sem shift, **D/X** em **DN**, DG-ID 00,
potência baixa.

### Sobre o Wires-X

A tecla **Wires-X** do rádio fala com os nós WIRES-X da Yaesu. O hotspot não responde a ela, então a
lista de salas e a busca de salas do rádio não fazem nada aqui. Troque de refletor ou de sala no
hotspot: knob, página web ou console.

## Codeplug pronto { #ready-codeplug }

Os rádios Yaesu são configurados no próprio rádio; a tabela acima é tudo o que o rádio precisa. Veja
[Codeplugs prontos](codeplugs.md#other-modes).

## Para ir mais fundo { #go-deeper }

* [Yaesu](https://www.yaesu.com/): rádios System Fusion e manuais.
* [Página do Yaesu FT-70DR](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds),
  cujo FAQ explica o DG-ID e a diferença entre o WIRES-X e os refletores YSF / FCS.
* [YSFClients](https://github.com/g4klx/YSFClients) do G4KLX: o YSFGateway, a referência deste modo.
* [xreflector.net](http://xreflector.net/): servidores FCS (http simples).
* [Pi-Star](https://www.pistar.uk/): a origem das listas YSF e FCS que o hotspot usa.
* Neste site: [Redes: YSF](../networks.md#ysf-system-fusion), [Modos cruzados](cross-modes.md),
  [Modos de voz](../voice-modes.md).
