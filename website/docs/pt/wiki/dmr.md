---
description: "DMR no ESP32 MMDVM Hotspot CE: história do modo, rádios e redes compatíveis, o que o hotspot suporta, e passo a passo no hotspot e nos rádios AnyTone, TYT, Retevis e OpenGD77."
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-pt.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajuste rápido</p>
<div class="ce-quick__item"><span>Frequência</span><strong>434,000 MHz</strong><small>simplex, padrão do hotspot</small></div>
<div class="ce-quick__item"><span>Acesso do rádio</span><strong>CC 1 · TS2</strong><small>color code 1, time slot 2</small></div>
<div class="ce-quick__item"><span>Sua identidade</span><strong>DMR ID</strong><small>do RadioID</small></div>
<div class="ce-quick__item"><span>Onde falar</span><strong>TG 91</strong><small>Mundial; Parrot 9990 para testar</small></div>
</div>

## O que é { #what-it-is }

O DMR (Digital Mobile Radio) é um padrão aberto de rádio digital do ETSI, o Instituto Europeu de Normas
de Telecomunicações. Ele divide um canal de 12,5 kHz em **dois time slots**, então uma repetidora leva
duas chamadas ao mesmo tempo, e usa o codec de voz **AMBE+2** da DVSI.

**História.** O ETSI publicou o primeiro padrão DMR, o TS 102 361, em abril de 2005, para rádio
profissional e empresarial. Os radioamadores começaram a usar por volta de 2010, puxados pela rede
DMR-MARC, em repetidoras feitas para o mercado profissional. Depois vieram os portáteis baratos, e em
novembro de 2015 começou o **BrandMeister**: uma rede mundial de masters feita para radioamadores.
Hotspots como este usam o protocolo e o software MMDVM de Jonathan Naylor G4KLX, que este firmware segue.

## Compatibilidade { #compatibility }

**Rádios.** Quase todo rádio DMR funciona com um hotspot simplex: ele só precisa transmitir e receber na
mesma frequência, com um color code e o time slot 2.

| Família de rádios | Exemplos | Observações |
|---|---|---|
| AnyTone | AT-D878UV, AT-D878UVII, AT-D578UV, AT-D168UV, AT-D868UVE | CPS do fabricante ou [qdmr](https://dm3mat.de/software/qdmr) |
| TYT e Retevis | MD-380, MD-390, MD-UV380, MD-UV390, MD-2017, Retevis RT3S, RT8, RT82 | CPS do fabricante ou qdmr; a família MD-UV380 também roda OpenGD77 |
| Radioddity e Baofeng | GD-77, GD-73, RD-5R, DM-1801, DM-32UV | CPS do fabricante ou qdmr |
| Firmware aberto | OpenGD77 e as versões dele para RD-5R, DM-1801, MD-UV380 e DM-1701 | Firmware livre com CPS próprio ([OpenGD77](https://www.opengd77.com/)); o qdmr também programa esses rádios |
| Rádios DMR comerciais | Motorola, Hytera e outros | Precisam de um canal com a frequência do hotspot, o color code e TS2; programados com o software do fabricante |

**Redes.** O hotspot fala o protocolo Homebrew (MMDVM), então entra no BrandMeister, TGIF, FreeDMR, ADN
Systems, DMR+ (IPSC2), SystemX e outros masters Homebrew, e pode usar um **refletor XLX** como rede DMR.
Servidores, portas e senhas: [Redes](../networks.md).

**O que este hotspot faz no DMR**

| Recurso | Suportado |
|---|---|
| Chamadas de grupo para talkgroups, nos dois sentidos | Sim |
| Chamadas privadas (por exemplo 9990 Parrot, 4000 desconectar) | Sim |
| Conectar talkgroups pelo hotspot (knob, web, console), sem programar o rádio | Sim ([Talkgroups](../talkgroups.md)) |
| Modo chamada privada (as chamadas do seu rádio vão para uma estação) | Sim |
| Refletor XLX como rede, módulos de A a Z | Sim ([abaixo](#xlx)) |
| Talkgroups estáticos no BrandMeister e no TGIF (chave de API) | Sim ([Gerenciador BrandMeister](../talkgroups.md#bm-manager)) |
| Comandos remotos por chamada privada do seu rádio | Sim, desligado por padrão ([Comandos remotos](../talkgroups.md#remote-commands)) |
| Talker Alias mostrado na tela | Sim, recebido da rede |
| Time slot | **TS2** num hotspot simplex (a página *Configurar o rádio* mostra qual slot usar) |
| SMS DMR, GPS / posição e outros dados do rádio | **Sim**, nos dois sentidos: SMS do BrandMeister e GPS para o APRS ([como](../talkgroups.md#sms-gps)) |
| Late entry (rádio ouvido depois do começo de uma chamada) | Aparece na tela, não vai para a rede: uma chamada só é enviada depois de um cabeçalho de voz limpo |

## Usando no hotspot { #using-it-on-the-hotspot }

A primeira configuração (indicativo, DMR ID, rede, senha, frequência, color code) está em
[Primeira configuração](../setup.md). Depois:

**Escolha o modo**

* Tela: aperte o knob → *Modo: ...* → *DMR*.
* Página web: o seletor *Modo ativo* do painel.
* Console: `mode dmr`.

**Veja o que o rádio precisa.** Aperte o knob → *Configurar o rádio*. A página mostra a frequência, o
color code, o time slot (2), um talkgroup e o seu ID: programe o rádio exatamente com esses valores.

**Escolha o talkgroup**

* Pelo rádio: aperte o PTT num talkgroup. A rede conecta esse talkgroup (talkgroup dinâmico).
* Tela: aperte o knob → *Talkgroups* → *Favoritos*, *Todos os talkgroups do BrandMeister*, *Digitar um
  talkgroup* ou *Chamada privada*. Gire e aperte para conectar.
* Página web: *Modos → Modo DMR → Talkgroups*: *Vincular* ao lado de um favorito, ou digite um número.
* Console: `tg 91`; `unlink` derruba os talkgroups dinâmicos; `fav add 724 Brazil` guarda um favorito.

Para derrubar tudo: aperte o knob → *Desconectar TG (4000)*, o botão da página web *Desconectar
talkgroups (4000)*, ou uma chamada privada para 4000 pelo rádio.

### Refletor XLX no lugar de um master { #xlx }

Página web: *Modo DMR → Rede DMR → Servidor → Refletor XLX*, escolha o número e o módulo, *Conectar
agora (sem reiniciar)*. Tela: aperte o knob → *Talkgroups* → *Refletores XLX*, *Digitar um número XLX*,
*Módulo*, *Desconectar*. Console: `xlx link 950 D`, `xlx module E`, `xlx off`. No rádio, fale no
**TG 6**, TS2. Detalhes: [Refletores XLX](../networks.md#xlx).

## Configurando o rádio { #setting-up-the-radio }

**Exemplo completo** com os padrões do hotspot (troque a frequência e o color code se você mudou):

| Campo | Valor |
|---|---|
| Tipo de canal | Digital (DMR) |
| Frequência de RX | 434,000 MHz |
| Frequência de TX | 434,000 MHz (simplex, sem offset) |
| Color code | 1 |
| Time slot | 2 |
| Contato de TX | TG 91, chamada de grupo |
| Lista de grupos de RX | TG 9, TG 91, TG 724 (o seu país), TG 6 se você usa XLX |
| Radio ID | o seu DMR ID do [RadioID](https://www.radioid.net/), com o seu indicativo |
| Potência | o nível mais baixo |
| Contatos extras | 9990 chamada privada (Parrot), 4000 chamada privada (desconectar) |

Quando você define um ESSID, o hotspot entra na rede com o seu DMR ID mais dois dígitos (por exemplo
`123456701`); o rádio continua com o seu ID simples de 7 dígitos.

### AnyTone AT-D878UV, AT-D578UV, AT-D168UV

No CPS da AnyTone:

1. *Digital Contact List* (*Talk Groups*): adicione os TG 91, 9 e 724 como chamadas de grupo; 9990 e
   4000 como chamadas privadas.
2. *Receive Group List*: uma lista com os TG 9, 91 e 724.
3. *Channel*: um canal novo com *Channel Type* = D-Digital, *Receive Frequency* e *Transmit
   Frequency* = 434.00000, *Color Code* = 1, *Slot* = 2, *Contact* = TG 91, *Receive Group List* = a
   lista acima, *Radio ID* = o seu ID, *Transmit Power* = Low.
4. *Zone*: coloque o canal numa zona e grave o codeplug.

Os nomes dos menus e dos campos mudam um pouco entre versões do CPS e modelos. O qdmr consegue gravar o
mesmo canal a partir do nosso [codeplug pronto](codeplugs.md#qdmr).

### TYT MD-380 / MD-UV380 e Retevis RT3S

No CPS da TYT: adicione os contatos em *Digital Contacts*, uma *Digital RX Group List*, e depois um
canal com *Channel Mode* = Digital, a mesma frequência de RX e TX, *Color Code* = 1, *Repeater Slot* = 2,
*Contact Name* = TG 91 e a lista de grupos. Os nomes mudam conforme a versão do CPS; procure por *slot*,
*color code* e *group list*. O qdmr também programa esses rádios.

### Radioddity GD-77 (ou qualquer rádio) com OpenGD77

Carregue os arquivos CSV de [Codeplugs prontos](codeplugs.md#opengd77) no CPS do OpenGD77, ou faça no
rádio: crie um canal novo em 434,000 MHz, coloque *Colour Code* 1, *Timeslot* 2 e o contato TG 91. No
OpenGD77 você também pode trocar o talkgroup pelos menus do próprio rádio; com este hotspot dá também
para deixar o rádio num canal só e conectar os talkgroups pelo knob.

### Teste

1. Selecione o canal e aperte o PTT por dois segundos no TG 91. A tela do hotspot mostra o seu
   indicativo, *TG 91* e RX; a rede conecta o TG 91.
2. Selecione *HS Parrot 9990* e fale algumas palavras: o BrandMeister toca de volta.
3. Sem resposta? Confira primeiro o color code e o time slot, e depois use *Calibrar* no menu do knob
   ([Telas](../screens.md#calibrate)) se a tela mostrar uma taxa de erro de bits alta.

## Codeplugs prontos { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml): qdmr, para rádios AnyTone, TYT,
  Retevis, Radioddity, Baofeng DMR e OpenGD77.
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip): importação CSV
  no CPS do OpenGD77.

O que tem dentro e como carregar: [Codeplugs prontos](codeplugs.md#dmr). São exemplos: confira antes de
gravar no seu rádio.

## Para ir mais fundo { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/): o padrão da
  interface aérea do DMR (download grátis).
* [BrandMeister](https://brandmeister.network/) e a [wiki do BrandMeister](https://wiki.brandmeister.network/)
  (a wiki pode mostrar uma verificação contra robôs antes de abrir).
* [TGIF](https://tgif.network/) e [FreeDMR](https://www.freedmr.uk/): outras redes DMR.
* [RadioID](https://www.radioid.net/): tire o seu DMR ID.
* [qdmr](https://dm3mat.de/software/qdmr) e o [manual](https://static.dm3mat.de/qdmr/manual/) dele.
* [OpenGD77](https://www.opengd77.com/): firmware aberto para muitos rádios DMR.
* [DVSI](https://www.dvsinc.com/): a empresa por trás do codec AMBE+2.
* [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) e [DMRGateway](https://github.com/g4klx/DMRGateway)
  do G4KLX, e [xlxd](https://github.com/LX3JL/xlxd), o refletor XLX.
* [Pi-Star](https://www.pistar.uk/) e o [manual do WPSD](https://manual.wpsd.radio/): o software de
  hotspot para Raspberry Pi que muitos guias citam.
* Neste site: [Talkgroups](../talkgroups.md), [Redes](../networks.md),
  [Modos de voz](../voice-modes.md).
