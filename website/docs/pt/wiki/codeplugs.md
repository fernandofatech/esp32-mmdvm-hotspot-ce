---
description: "Codeplugs e ajustes de exemplo para usar um rádio DMR, C4FM, D-Star, P25, NXDN ou M17 com o ESP32 MMDVM Hotspot CE: YAML do qdmr, CSV do CPS do OpenGD77 e tabelas de ajustes."
---

# Codeplugs prontos

!!! warning "Exemplos: confira antes de gravar no seu rádio"
    Estes arquivos são pontos de partida, não codeplugs acabados. Abra no software de programação,
    confira cada valor (frequência, color code, o seu ID) e só então grave no rádio. Guarde um backup do
    codeplug que está no seu rádio agora.

Todos os arquivos usam os **padrões de fábrica** do hotspot: **434,000 MHz** simplex, **color code 1**,
**time slot 2**. Se você mudou a frequência ou o color code na configuração do hotspot, mude também no
arquivo (menu do knob → *Configurar o rádio* mostra os valores que o rádio precisa). Troque os
marcadores **1234567** (DMR ID) e **N0CALL** (indicativo) pelos seus.

## DMR { #dmr }

Todos os arquivos DMR têm os mesmos canais, todos na frequência do hotspot, TS2, color code 1:

| Canal | Contato de transmissão | Para que serve |
|---|---|---|
| HS TG91 World | TG 91, chamada de grupo | BrandMeister mundial |
| HS TG724 Brazil | TG 724, chamada de grupo | BrandMeister Brasil (troque pelo TG do seu país) |
| HS TG9 Local | TG 9, chamada de grupo | Local: fica no hotspot |
| HS XLX TG6 | TG 6, chamada de grupo | Um [refletor XLX](dmr.md#xlx) como rede DMR |
| HS Parrot 9990 | 9990, chamada privada | Parrot do BrandMeister: toca de volta o que você fala |
| HS Unlink 4000 | 4000, chamada privada | Derruba os talkgroups dinâmicos |

A lista de grupos de recepção *Hotspot RX* tem os TG 9, 91, 724 e 6, então você ouve todos eles em
qualquer um dos canais. Todos os canais usam o nível de potência mais baixo: o rádio fica ao lado do
hotspot.

Você não precisa de um canal por talkgroup: o hotspot conecta qualquer talkgroup para você pelo menu do
knob (veja [Talkgroups](../talkgroups.md)), e você fala num canal só.

### qdmr (AnyTone, TYT, Retevis, Radioddity, OpenGD77 e outros) { #qdmr }

O [qdmr](https://dm3mat.de/software/qdmr) é um programa de programação gratuito para Linux, Windows e
macOS que grava um mesmo formato de codeplug em muitos rádios: AnyTone AT-D878UV, AT-D868UVE,
AT-D578UV, AT-D168UV, TYT MD-UV380 / MD-UV390, MD-390, MD-2017, Retevis RT3S / RT8 / RT82, Radioddity
GD-77, GD-73, Baofeng RD-5R e DM-32UV, BTECH DMR-6x2 e rádios com o firmware OpenGD77 ou OpenUV380 (a
lista completa está no README do qdmr).

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. Abra o qdmr, *File → Open*, escolha o arquivo.
2. Em *Radio IDs*, troque `1234567` / `N0CALL` pelo seu DMR ID e indicativo.
3. Confira a frequência e o color code dos seis canais.
4. *Device → Write codeplug*: o qdmr detecta o rádio e acrescenta os ajustes específicos do rádio que
   não estão no arquivo.

O arquivo foi conferido com o manual do qdmr (formato de codeplug, versão 0.14.0 do formato) e com os
arquivos de exemplo dele. Os limites de cada rádio (tamanho do nome do canal, número de zonas) são
tratados pelo qdmr na hora de gravar.

### CPS do OpenGD77 (CSV) { #opengd77 }

O CPS do OpenGD77 importa e exporta um codeplug como quatro arquivos CSV. Estes arquivos seguem as
colunas que o CPS lê (`Channels.csv`, `Contacts.csv`, `TG_Lists.csv`, `Zones.csv`):

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
(os quatro arquivos num zip), ou um por um:
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv),
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv),
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv),
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv).

1. Leia o codeplug do rádio no CPS do OpenGD77 e salve (é o seu backup).
2. Descompacte os quatro arquivos numa pasta vazia.
3. Use o menu CSV do CPS. **Import** troca todos os canais, contatos, listas de TG e zonas pelos da
   pasta; **Append** acrescenta ao que você já tem. Os nomes do menu mudam entre versões do CPS:
   procure por *CSV*.
4. O seu DMR ID e o indicativo ficam nos ajustes gerais do CPS, não nos arquivos CSV.
5. Grave o codeplug no rádio.

### CPS da AnyTone e CPS da TYT

Os formatos CSV dos softwares de programação da AnyTone e da TYT mudam entre versões do CPS e modelos
de rádio, e não conseguimos confirmar um formato que importe em todos, então não há CSV para eles aqui.
Use o qdmr (ele grava direto nos rádios AnyTone e TYT), ou digite os seis canais à mão a partir da tabela
acima: leva poucos minutos. O passo a passo de cada rádio está na [página do DMR](dmr.md#setting-up-the-radio).

## C4FM, D-Star, P25, NXDN e M17 { #other-modes }

Esses rádios normalmente são configurados no próprio rádio, ou o software de programação deles não tem
um formato de importação que pudemos conferir. Programe um canal com estes valores:

| Modo | Frequência | Modo no rádio | Código de acesso | Outros campos |
|---|---|---|---|---|
| C4FM | 434,000 MHz simplex | DN (digital narrow) | DG-ID 00 (TX e RX) | nenhum; o Wires-X não é usado. Veja [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434,000 MHz simplex (duplex desligado) | DV, modo DR | nenhum | MY = o seu indicativo, RPT1 = `CALL   B`, RPT2 = `CALL   G`, UR = `CQCQCQ`. Veja [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434,000 MHz simplex | P25 convencional (fase 1) | NAC 293 | Talkgroup = o número do refletor P25, unit ID = o seu DMR ID. Veja [P25](p25.md#setting-up-the-radio) |
| NXDN | 434,000 MHz simplex | NXDN 4800 (6,25 kHz) convencional | RAN 1 | Chamada de grupo para o número do refletor NXDN, o seu NXDN ID. Veja [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434,000 MHz simplex | M17 | CAN 0 | Origem = o seu indicativo, destino `ALL`. Veja [M17](m17.md#setting-up-the-radio) |

`CALL` representa o indicativo do hotspot, completado com espaços para a letra do módulo ser o 8º
caractere.

## Achou um erro?

Se um arquivo não importou no seu software, ou um rádio precisou de outra coisa, conte na
[Ajuda](../help.md) com o modelo do rádio e a versão do software. Correções são bem-vindas.
