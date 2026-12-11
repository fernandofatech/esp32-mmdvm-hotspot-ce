---
description: "Qual modo de voz digital combina com qual rádio, e o que o ESP32 MMDVM Hotspot CE faz em cada um: DMR, C4FM (YSF e FCS), D-Star, P25, NXDN, M17 e C4FM > DMR."
---

# Qual modo, qual rádio

Esta wiki tem uma página para cada modo de voz do hotspot. Cada página conta a história do modo em
poucas linhas, lista os rádios e as redes que falam esse modo, diz exatamente o que o hotspot faz e o
que não faz nele, e mostra o passo a passo no hotspot e no rádio. O resumo de cada modo está em
[Modos de voz](../voice-modes.md); os detalhes dos servidores estão em [Redes](../networks.md).

## Comece pelo seu rádio

Quem decide o modo é o rádio que você tem. Procure o seu na primeira coluna:

| Seu rádio | Modo no hotspot | Página |
|---|---|---|
| Um rádio DMR: AnyTone, TYT, Retevis, Radioddity, Baofeng DMR, Motorola, Hytera... | DMR | [DMR](dmr.md) |
| Um rádio Yaesu System Fusion (FT5D, FT3D, FTM-300D, FT-70D...) | YSF (refletores e salas FCS) | [C4FM / YSF](c4fm.md) |
| O mesmo rádio Yaesu, mas você quer talkgroups DMR | C4FM > DMR | [Modos cruzados](cross-modes.md) |
| Um rádio Icom D-STAR (ID-52, ID-50, IC-705, IC-9700...) | D-STAR | [D-Star](dstar.md) |
| Um rádio P25 (muitas vezes um rádio usado de segurança pública) | P25 | [P25](p25.md) |
| Um rádio NXDN (Kenwood NXDN, Icom IDAS) | NXDN | [NXDN](nxdn.md) |
| Um rádio M17 (CS7000-M17, OpenRTX, Module17) | M17 | [M17](m17.md) |

Alguns rádios falam mais de um modo. Escolha o modo que você vai usar mais: o hotspot roda **um modo
por vez** e não fica alternando entre eles. A troca leva cerca de um segundo e não precisa reiniciar.

## Os modos lado a lado

| Modo | Codec de voz | Canal | Código de acesso do rádio | Sua identidade na rede | Onde você fala |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12,5 kHz, 2 time slots | Color code (padrão do hotspot 1), time slot 2 | DMR ID | Talkgroups (BrandMeister, TGIF, FreeDMR...) ou um módulo XLX |
| C4FM | AMBE+2 (DN) ou IMBE (VW) | 12,5 kHz | DG-ID 00 | Indicativo | Refletores YSF, salas FCS |
| D-STAR | AMBE | cerca de 6 kHz (GMSK) | nenhum (campos RPT1 / RPT2) | Indicativo | Refletores XLX, DCS, XRF |
| P25 fase 1 | IMBE | 12,5 kHz | NAC (padrão do hotspot 293) | DMR ID | Refletores P25 (número = talkgroup) |
| NXDN | AMBE+2 | 6,25 kHz (NXDN 4800) | RAN (padrão do hotspot 1) | NXDN ID | Refletores NXDN (número = talkgroup) |
| M17 | Codec 2 | 9 kHz | CAN 0 | Indicativo | Refletores M17, módulos de A a Z |

O codec importa por um motivo: dois modos só podem ser ligados sem um chip vocoder quando usam o mesmo
codec. É por isso que um rádio C4FM em **DN** consegue falar no DMR pelo hotspot, e em VW não consegue.
Veja [Modos cruzados](cross-modes.md).

## O que todos os modos têm em comum neste hotspot

* **Simplex, uma frequência só.** O rádio recebe e transmite na frequência do hotspot. O padrão de
  fábrica é **434,000 MHz** (`DMR_RX_FREQ` / `DMR_TX_FREQ` em `include/config.h`); troque na primeira
  configuração por uma frequência de hotspot permitida no seu país e longe de entradas de repetidoras e
  de satélites. Todos os modos usam essa mesma frequência.
* **Um lugar só para escolher o modo.** Aperte o knob → *Modo: ...*, o seletor *Modo ativo* do painel
  da página web, ou `mode <nome>` no [console serial](../console.md).
* **A escolha fica salva** depois de reiniciar, e o refletor ou talkgroup de cada modo também.
* **Pouca potência basta.** O rádio fica ao lado do hotspot: use o nível de potência mais baixo.

## Arquivos prontos para o rádio

[Codeplugs prontos](codeplugs.md) tem arquivos para carregar no software de programação (qdmr para
muitos rádios DMR, o CPS do OpenGD77), e tabelas de ajustes para os modos cujos rádios não importam um
arquivo.
