---
description: "D-STAR no ESP32 MMDVM Hotspot CE: história, rádios Icom e Kenwood compatíveis, refletores XLX, DCS e XRF, comandos UR, e passo a passo no hotspot e nos rádios Icom em modo DR."
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-pt.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajuste rápido</p>
<div class="ce-quick__item"><span>Frequência</span><strong>434,000 MHz</strong><small>simplex, padrão do hotspot</small></div>
<div class="ce-quick__item"><span>Acesso do rádio</span><strong>RPT1 · RPT2</strong><small>seu indicativo + B, seu indicativo + G</small></div>
<div class="ce-quick__item"><span>Sua identidade</span><strong>Indicativo</strong><small>o do Hotspot Config</small></div>
<div class="ce-quick__item"><span>Onde falar</span><strong>XLX · DCS · XRF</strong><small>UR = CQCQCQ para falar</small></div>
</div>

## O que é { #what-it-is }

O D-STAR (Digital Smart Technologies for Amateur Radio) é um padrão de voz e dados digitais feito para o
radioamadorismo. A voz é digital (modo DV, GMSK a 4800 bit/s) com o codec **AMBE** da DVSI.

**História.** A Japan Amateur Radio League (JARL) começou a pesquisa em 1998, com verba do Ministério
dos Correios e Telecomunicações do Japão, e publicou o padrão em 2001. É um protocolo aberto: qualquer um
pode fabricar rádios para ele. A Icom lançou o primeiro rádio D-STAR, o IC-2200H, em 2004 e ainda faz a
maioria deles. As repetidoras eram ligadas entre si por refletores (REF, com o protocolo DPlus), depois
vieram o DCS, o XRF (DExtra) e o **XLX**, o refletor de LX3JL e LX1IQ que também leva DMR, YSF e outros
modos. A Kenwood também faz portáteis D-STAR: o TH-D74 e o TH-D75.

## Compatibilidade { #compatibility }

**Rádios.**

| Família de rádios | Exemplos | Observações |
|---|---|---|
| Portáteis Icom | ID-52A / ID-52A PLUS, ID-50A | Modo DR com a lista de repetidoras, ou os campos de indicativo à mão |
| Móveis e bases Icom | ID-5100A, ID-4100A, IC-705, IC-9700, IC-7100, IC-905 | O mesmo modo DR dos portáteis |
| Kenwood | TH-D75 (e o TH-D74, mais antigo) | Portáteis D-STAR com modo DR; os menus são diferentes dos da Icom |
| Outros | modelos Icom mais antigos | Qualquer rádio que mande voz D-STAR DV em 70 cm funciona |

**Redes.**

| Tipo de refletor | Protocolo | Neste hotspot |
|---|---|---|
| XLX | DCS (UDP 30051) | Sim, por exemplo `XLX123 B` |
| DCS | DCS (UDP 30051) | Sim, por exemplo `DCS001 C` |
| XRF | DExtra (UDP 30001) | Sim, por exemplo `XRF012 A` |
| REF | DPlus | **Não**: o REF só aceita gateways registrados na rede D-STAR. Muitos refletores REF também podem ser alcançados por um refletor XLX ou DCS |

**O que este hotspot faz no D-STAR**

| Recurso | Suportado |
|---|---|
| Voz de e para refletores XLX, DCS, XRF, módulos de A a Z | Sim |
| Conectar e desconectar pelo rádio com comandos UR | Sim (abaixo) |
| Teste de eco e "qual refletor?" pelo rádio | Sim (`       E`, `       I`) |
| Resposta curta no rádio depois de um comando | Sim (pode ser desligada) |
| Texto de slow data do rádio mostrado na tela | Sim |
| Refletores REF (DPlus) | Não |
| Roteamento por indicativo pelo ircDDB (UR = um indicativo) | Não |
| GPS / DPRS e dados rápidos | Não |

!!! warning "Ainda não testado no ar"
    A parte de rede foi testada (conexões DCS e XRF, chamadas vindas do refletor). Chamadas de um rádio
    D-STAR, os comandos UR e o teste de eco ainda não foram testados no ar. Se você experimentar, conte
    como foi na [Ajuda](../help.md).

## Usando no hotspot { #using-it-on-the-hotspot }

A identidade no D-STAR é o seu **indicativo** (sem número de ID). É o que está em *Config. do hotspot*.

**Escolha o modo**

* Tela: aperte o knob → *Modo: ...* → *D-STAR*.
* Página web: *Modos → Modo D-Star* → *Tornar o D-Star o modo ativo*, ou o seletor *Modo ativo*.
* Console: `mode dstar`.

**Conecte um refletor**

* Tela: aperte o knob → *Refletores D-Star*: *Favoritos*, *XLX / DCS*, *XRF* ou *Digitar um número
  XLX*, depois gire até a letra do módulo e aperte. *Pôr nos favoritos* guarda; *Desconectar* derruba.
* Página web: *Modo D-Star → Refletor*: escolha o módulo no alto, busque, aperte *Vincular*.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <text>`, `dstar fav XLX123 B`.

As listas de refletores (DCS e XRF, do Pi-Star) são baixadas na primeira vez e guardadas por uma semana.
O refletor salvo é conectado de novo a cada inicialização.

**Ajustes** (*Modo D-Star → Ajustes D-Star*): o módulo do hotspot (B por padrão), o sufixo das respostas
(`INFO` por padrão), respostas ligadas ou desligadas, nível de TX (0 = o global), *Conectar o refletor
salvo ao iniciar*. Console: `dstar module C`.

## Configurando o rádio { #setting-up-the-radio }

**Exemplo completo.** Indicativo `PA1ABC` (coloque o seu), módulo do hotspot B (o padrão), frequência do
hotspot 434,000 MHz:

| Campo | Valor |
|---|---|
| Frequência | 434,000 MHz |
| Duplex | Off (simplex) |
| Modo | DV |
| MY | `PA1ABC` (o seu indicativo) |
| RPT1 | `PA1ABC B` (o indicativo do hotspot, a letra do módulo na 8ª posição) |
| RPT2 | `PA1ABC G` (`G` na 8ª posição: o gateway) |
| UR | `CQCQCQ` para falar no refletor conectado |
| Potência | o nível mais baixo |

O indicativo é completado com espaços até 7 caracteres, para a letra do módulo cair na 8ª posição
(`PA1ABC B` tem um espaço, `PU2ABC B` também, `K1AB   B` tem três). O hotspot aceita qualquer RPT1 e
RPT2, mas com esses valores o rádio se comporta como com um Pi-Star.

### Icom ID-52, ID-50, IC-705, IC-9700 (modo DR)

Os rádios Icom usam o **modo DR** com uma **lista de repetidoras**: o DR só funciona com entradas dessa
lista.

1. Adicione o hotspot à lista de repetidoras. No rádio a lista fica em *MENU → MEMORY → Repeater
   List* no ID-52; no software CS da Icom é a página *Repeater List*. O nome do menu muda; procure por
   *Repeater List*.
2. Preencha a entrada: um nome (por exemplo *Hotspot*), o **call sign** `PA1ABC B` (o seu indicativo,
   módulo na 8ª posição), o **gateway call sign** `PA1ABC G`, a frequência **434,000 MHz**, duplex
   **OFF**. Alguns rádios pedem o tipo primeiro: escolha o tipo de repetidora DV, para o campo do
   gateway aparecer.
3. Aperte **DR**. Coloque o **FROM** (a repetidora de acesso) em *Hotspot*.
4. Coloque o **TO** na entrada de CQ local / *Use Reflector* (UR = `CQCQCQ`) para falar no refletor que
   o hotspot conectou.
5. Aperte o PTT. A tela do hotspot mostra o seu indicativo, o refletor e RX.

No Kenwood TH-D74 / TH-D75 a ideia é a mesma (lista de repetidoras, FROM, TO); os nomes são os da
Kenwood.

### Sem o modo DR

A maioria dos rádios D-STAR também deixa digitar os quatro campos de indicativo (MY, UR, RPT1, RPT2)
num canal DV. Use a tabela acima. O nome do menu muda; procure por *Call Sign*.

### Comandos pelo rádio (campo UR)

Coloque o comando no UR, aperte o PTT por um segundo e solte. O hotspot executa, nunca manda para o
refletor, e responde com uma transmissão curta cujo texto mostra o resultado:

| UR | Faz |
|---|---|
| `XLX123BL` | conecta o XLX123 módulo B (refletor, módulo, `L`); também `DCS001CL`, `XRF012AL` |
| `       U` | desconecta (7 espaços, depois `U`) |
| `       I` | diz qual refletor está conectado |
| `       E` | teste de eco: o que você fala é tocado de volta quando você solta |

Volte o UR para `CQCQCQ` para falar. Nos rádios Icom a lista TO pode guardar esses comandos como
comandos de *Reflector* (*Link to Reflector*, *Unlink Reflector*, *Echo Test*, *Repeater Information*);
o nome do menu muda.

## Codeplug pronto { #ready-codeplug }

Os rádios Icom importam listas de repetidoras em CSV, mas as colunas mudam entre modelos e não
conseguimos confirmar um formato único, então ainda não há arquivo aqui. Adicione a única entrada do
hotspot à mão com a tabela acima (veja também [Codeplugs prontos](codeplugs.md#other-modes)).

## Para ir mais fundo { #go-deeper }

* [Padrão D-STAR da JARL](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf) (PDF, em inglês).
* [Icom: D-STAR](https://icomamerica.com/explore/d-star/): rádios e como o D-STAR funciona.
* [xlxd](https://github.com/LX3JL/xlxd): o refletor XLX.
* [DStarGateway](https://github.com/g4klx/DStarGateway) e [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)
  do G4KLX, a referência que este firmware segue.
* [Pi-Star](https://www.pistar.uk/): a origem das listas de refletores DCS e XRF que o hotspot usa.
* Neste site: [Redes: D-Star](../networks.md#d-star), [Modos de voz](../voice-modes.md).
