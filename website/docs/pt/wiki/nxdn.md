---
description: "NXDN no ESP32 MMDVM Hotspot CE: história, rádios Kenwood NEXEDGE e Icom IDAS, refletores NXDN, RAN 1, o que o hotspot suporta, e passo a passo no hotspot e no rádio."
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-pt.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajuste rápido</p>
<div class="ce-quick__item"><span>Frequência</span><strong>434,000 MHz</strong><small>simplex, padrão do hotspot</small></div>
<div class="ce-quick__item"><span>Acesso do rádio</span><strong>RAN 1</strong><small>NXDN 4800, 6,25 kHz</small></div>
<div class="ce-quick__item"><span>Sua identidade</span><strong>NXDN ID</strong><small>do RadioID</small></div>
<div class="ce-quick__item"><span>Onde falar</span><strong>TG 65000</strong><small>número do refletor = talkgroup</small></div>
</div>

## O que é { #what-it-is }

O NXDN é um protocolo de rádio digital de banda estreita para rádio profissional. Ele usa FDMA com FSK
de 4 níveis num canal de **6,25 kHz** (4800 bit/s, "NXDN 4800") ou num canal de 12,5 kHz, e o codec de
voz **AMBE+2**. A Kenwood vende como **NEXEDGE** e a Icom como **IDAS**. O **RAN** (Radio Access Number)
separa os rádios que estão na mesma frequência, como o color code do DMR.

**História.** A Icom e a Kenwood começaram a desenvolver o NXDN juntas em 2003, anunciaram em 2005 e
lançaram os primeiros produtos em 2006. No radioamadorismo é um modo de nicho, usado com rádios
profissionais. Os radioamadores falam pelos **refletores NXDN**, numerados como talkgroups, escritos por
Jonathan Naylor G4KLX como parte do NXDNClients, cujo gateway escolhe o refletor a partir do talkgroup
que o rádio chama.

## Compatibilidade { #compatibility }

**Rádios.** Rádios Kenwood NEXEDGE e Icom IDAS, e outros rádios NXDN, que possam ser programados com um
canal **NXDN 4800 (6,25 kHz) convencional** na frequência do hotspot (70 cm). Confira a faixa de
frequências do modelo e se você consegue o software de programação.

**Redes.** Refletores NXDN da lista de hosts NXDN do Pi-Star. O número do refletor **é** o talkgroup: o
TG 65000 é o refletor 65000.

**O que este hotspot faz no NXDN**

| Recurso | Suportado |
|---|---|
| Voz NXDN 4800 (6,25 kHz) de e para refletores NXDN | Sim |
| Conectar pelo rádio: chamar outro talkgroup da lista conecta esse talkgroup | Sim (*Seguir o talkgroup do rádio*, ligado por padrão) |
| Desconectar pelo rádio | Sim, uma chamada de grupo para o TG 9999 |
| Verificação do RAN | Sim: RAN 1 por padrão (0 a 63) |
| Indicativo de quem chama na tela | Sim, pela base NXDN do RadioID |
| NXDN 9600 (12,5 kHz), trunking, chamadas de dados | Não |

!!! warning "Ainda não testado no ar"
    Chamadas da rede para o rádio foram testadas; chamadas de um rádio NXDN ainda não foram testadas no
    ar. Se você experimentar, conte como foi na [Ajuda](../help.md).

## Usando no hotspot { #using-it-on-the-hotspot }

**Escolha o modo**

* Tela: aperte o knob → *Modo: ...* → *NXDN*.
* Página web: *Modos → Modo NXDN* → *Tornar NXDN o modo ativo*.
* Console: `mode nxdn`.

**Conecte um talkgroup**

* Tela: aperte o knob → *Talkgroups NXDN*: *Favoritos*, *Todos os talkgroups*, *Digitar um número*.
  *Pôr nos favoritos* guarda o conectado; *Desconectar* derruba.
* Página web: *Modo NXDN → Talkgroup*.
* Console: `nxdn link 65000`, `nxdn unlink`, `nxdn find <text>`, `nxdn fav`.
* Rádio: chame outro talkgroup da lista para conectar; o TG 9999 desconecta.

O talkgroup salvo é conectado de novo a cada inicialização.

**Ajustes** (*Modo NXDN → Configurações NXDN*): RAN (0 a 63), tempo de espera, nível de TX (0 = o
global), conectar ao iniciar, seguir o rádio. Console: `nxdn ran 1`, `nxdn follow off`.

## Configurando o rádio { #setting-up-the-radio }

**Exemplo completo** com os padrões do hotspot:

| Campo | Valor |
|---|---|
| Tipo de canal | Convencional, NXDN digital |
| Largura de banda / taxa | 6,25 kHz, NXDN 4800 (não 9600) |
| Frequência de RX e TX | 434,000 MHz (simplex, sem offset) |
| RAN | 1 (RX e TX) |
| Chamada | chamada de grupo para o talkgroup 65000 (ou o refletor que você quiser) |
| Unit ID | o seu NXDN ID do [RadioID](https://www.radioid.net/) |
| Potência | o nível mais baixo |
| Opcional | um segundo grupo 9999 para desconectar pelo rádio |

Os softwares de programação da Kenwood e da Icom dão nomes diferentes a esses campos. Os nomes mudam;
procure por *conventional channel*, *NXDN*, *6.25 kHz* ou *narrow*, *RAN*, *talk group* e *unit ID*.

Quando você aperta o PTT no 65000, a tela do hotspot mostra o seu indicativo, *TG 65000* e RX. Se nada
aparecer, confira o RAN: o log diz *Ignored a frame with another RAN* quando ele não bate.

## Codeplug pronto { #ready-codeplug }

Não existe um formato de arquivo comum para rádios NXDN: use a tabela acima. Veja
[Codeplugs prontos](codeplugs.md#other-modes).

## Para ir mais fundo { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/): o grupo da indústria por trás do NXDN, com os padrões
  abertos do NXDN para download.
* [NXDNClients](https://github.com/g4klx/NXDNClients) do G4KLX: o NXDNGateway, a referência deste modo.
* [RadioID](https://www.radioid.net/): NXDN IDs.
* [DVSI](https://www.dvsinc.com/): o codec AMBE+2.
* Neste site: [Redes: NXDN](../networks.md#nxdn), [Modos de voz](../voice-modes.md).
