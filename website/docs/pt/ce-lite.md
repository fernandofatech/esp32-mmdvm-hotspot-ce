---
description: "CE Lite: o hotspot DMR mais barato da comunidade. Três módulos prontos (ESP32-S3 DevKit, modem MMDVM_HS e tela SPI de 1,9\") numa placa simples de 98 x 74 mm, só com peças de furo, e uma caixa impressa em 3D que fica em pé na mesa. Uns US$ 24 a 45."
image: assets/og/lite-pt.jpg
---

# CE Lite: o hotspot mais barato

A **CE Lite** é a versão mais barata do hotspot desta comunidade. Em vez de uma placa que a fábrica
solda inteira, como a [CE Pocket](pocket.md), ela junta **três módulos prontos** numa placa simples,
só com peças de furo, que você solda com um ferro comum. Fica de pé na mesa, numa caixa impressa em 3D,
com a tela e o knob de frente para você e a antena para cima.

![CE Lite na caixa, em pé na mesa, com a antena para cima](../assets/lite/hero.jpg)

!!! warning "Projeto: nenhuma placa foi fabricada ainda"
    A placa passa nas verificações automáticas (DRC e ERC sem erros) e o firmware compila
    (versão `ce-lite`), mas **ninguém montou uma ainda**, e a tela SPI ainda não rodou em hardware.
    Peça um lote pequeno, monte uma e conte o resultado numa
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Vídeo

Uns dois minutos, narrado por PU2TQF: o que a placa tem, quanto custa e como montar.

<video controls preload="none" poster="../../assets/video/lite-poster-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/lite-pt.mp4"></video>

## O que você terá

| Na caixa | De lado |
|---|---|
| ![de frente](../assets/lite/caixa-frente.jpg) | ![de lado, inclinada 15 graus](../assets/lite/caixa-lado.jpg) |
| ![por trás: ventilação e canal do cabo](../assets/lite/caixa-tras.jpg) | ![caixa aberta: frente, placa e pé](../assets/lite/caixa-explodida.jpg) |

| Placa montada | Os módulos |
|---|---|
| ![placa com os três módulos](../assets/lite/placa-hero.jpg) | ![módulos fora dos soquetes](../assets/lite/explodida.jpg) |
| ![vista de cima](../assets/lite/frente.jpg) | ![verso da placa](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8** (ou um clone com a mesma pinagem de 2 x 22): é o hotspot, com Wi-Fi,
  rede e painel web. USB para baixo.
- **Modem MMDVM_HS simplex** no formato do Raspberry Pi Zero, o mesmo dos hotspots comerciais, com a
  antena em cima.
- **Tela IPS de 1,9" e 170 x 320**, módulo SPI de 8 pinos. É o mesmo vidro da T-Display-S3, então
  todas as telas do firmware ficam iguais.
- **Knob** EC11 que gira e aperta, botão **NEXT** e um **LED** de status.
- Funciona no **USB**: não tem bateria.
- Placa de **98 x 74 mm**, duas camadas, abaixo de 10 x 10 cm (o tamanho mais barato nas fábricas), e
  **só peças de furo**: sem montagem na fábrica.

## Quanto custa

Uns **US$ 24 a 45 por hotspot**, quase tudo no modem e no DevKit, mais uns US$ 5 para a caixa. Os
módulos vêm de lojas cujo preço muda toda semana: confira antes de comprar. A tabela completa, com os
códigos LCSC das peças pequenas, está no
[README da placa](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost).

| Peça | Qtd | Aprox. (US$) |
|---|---|---|
| Placa de 98 x 74 mm, 2 camadas (lote de 5) | 1 | 0,40 + frete |
| ESP32-S3-DevKitC-1 N16R8 ou clone | 1 | 4,50 a 13 |
| Modem MMDVM_HS simplex, formato Pi Zero | 1 | 15 a 25 |
| Tela IPS 1,9" ST7789 170x320 SPI, 8 pinos | 1 | 3 a 5 |
| Barras de pinos: 2 fêmea 1x22, 1 macho 2x20, 1 fêmea 1x8 | | 0,60 |
| Encoder EC11 com botão, eixo de 20 mm, e capa de knob | 1 | 0,50 a 2,30 |
| Tátil 6 x 6 mm (5 mm de altura), LED 3 mm, resistor 1k, 100 µF, 100 nF | | 0,15 |
| **Caixa:** adaptador SMA de 90° macho-fêmea | 1 | 1 |
| **Caixa:** cabo USB-C com plugue em L (90°) | 1 | 2 |
| **Caixa:** 3 parafusos auto-atarraxantes M3 x 16 e uns 70 g de PETG | | 1,60 |

## Ligações

| Sinal | GPIO do DevKit | Vai para |
|---|---|---|
| UART TX / RX do ESP32 | 17 / 18 | modem, pinos 8 / 10 |
| BOOT0 / RESET do modem | 16 / 15 | modem, pinos 38 / 40 |
| Tela SCL / SDA | 12 / 11 | tela |
| Tela CS / DC / RES / BLK | 10 / 9 / 14 / 13 | tela |
| Knob A / B | 4 / 5 | EC11 |
| Botão do knob | 0 (o BOOT) | EC11 |
| Botão NEXT | 6 | SW2 |
| LED de status | 7 | D1, pelo R1 |

!!! tip "Confira a ordem dos pinos da tela antes de soldar"
    A maioria dos módulos SPI de 1,9" usa `GND VCC SCL SDA RES DC CS BLK`, mas alguns vendedores
    trocam pinos. Se o seu for diferente, ligue com jumpers curtos.

## 1. Peça a placa

Suba o [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
na [JLCPCB](https://jlcpcb.com) ou na [PCBWay](https://www.pcbway.com): **2 camadas, 1,6 mm**,
qualquer cor, acabamento HASL, 5 placas. **Sem montagem**: não tem peça SMD. O esquema e os desenhos
de montagem estão em
[`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab).

## 2. Solde

![a placa, frente](../assets/lite/placa-top.png)

1. As peças baixas primeiro: R1, C2, o botão NEXT.
2. As duas barras fêmea de 1x22 do DevKit, a barra macho de 2x20 do modem, a fêmea de 1x8 da tela,
   o C1 (a perna comprida vai no `+`) e o knob.
3. O **LED**: se for usar a caixa, deixe as **pernas compridas**, com o topo do LED a uns 15 mm da
   placa, para ele aparecer pela janelinha da frente.
4. Encaixe o DevKit com o USB na borda de baixo, o modem com o SMA em cima e a tela virada para cima.

## 3. Imprima a caixa

Quatro peças, **sem suporte**, em
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa):

| Arquivo | Peça | Como deitar |
|---|---|---|
| `frente.stl` | frente: janela da tela, knob, NEXT, LED e passagem da antena | face para baixo |
| `fundo.stl` | fundo: apoios da placa, furos dos parafusos, ventilação | traseira na mesa |
| `pe.stl` | pé: berço inclinado 15°, canal do cabo | base na mesa |
| `botao.stl` | haste do botão NEXT | cabeça na mesa |

PETG ou ASA, camada de 0,2 mm, 3 paredes, 20% de preenchimento. Fechada, a caixa mede
105 x 82,5 x 25 mm.

## 4. Monte

1. Deite a placa, com os módulos, sobre os apoios do fundo.
2. Coloque a haste do NEXT no furo da frente, por dentro, e feche a frente sobre a placa. Três
   parafusos **M3 x 16** entram por trás, passam pela placa e prendem nas colunas da frente. Os calços
   da frente seguram o modem no conector.
3. Encaixe a capa do knob no eixo do encoder.
4. Rosqueie o **adaptador SMA de 90°** no SMA do modem, pela abertura do canto de cima, vire para cima
   e rosqueie a antena. Nunca transmita sem antena.
5. Ligue um cabo USB-C com **plugue em L** na porta do DevKit marcada **USB** (embaixo), apoie a caixa
   no pé e passe o cabo pelo canal, para trás.

## 5. Instale o firmware

1. Abra o [instalador web](web-installer.md) no Chrome ou no Edge, escolha **Community Edition** e a
   placa **CE Lite (DevKit + SPI TFT)**, e clique em **Connect and install**.
2. O hotspot cria a própria rede Wi-Fi. Conecte nela e termine a [primeira configuração](setup.md).
3. Grave o firmware do modem pela página web, em **System > Firmware > MMDVM Modem Firmware**, se o
   seu modem vier sem ele ou com uma versão antiga.
4. Se a imagem ficar de cabeça para baixo, digite `set flip 1` no [console serial](console.md).

## Lista de testes

Conte numa issue, com fotos:

- [ ] Antes de ligar, sem curto entre **3V3** e **GND**.
- [ ] O instalador web grava e a tela mostra a imagem (a tela SPI é a parte nova).
- [ ] Knob: girar troca a tela, apertar abre o menu. NEXT e LED funcionam.
- [ ] O modem é detectado e o rádio fala com o hotspot.
- [ ] Na caixa: a tela aparece inteira pela janela, o knob e o NEXT não raspam, o LED aparece.
- [ ] A antena com o adaptador de 90° fica firme e o cabo USB passa pelo canal do pé.

## Licença

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt). Feita pela comunidade de radioamadores, em
memória de Gustavo, PU4BLA. Os arquivos, os scripts que os geram e as notas completas estão em
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite).
