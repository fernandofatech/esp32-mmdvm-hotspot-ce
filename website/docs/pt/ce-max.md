---
description: "CE Max: o hotspot DMR de mesa com tela de 4\" sensível ao toque. Só módulos prontos (YD-ESP32-S3, tela SPI de 4\" com toque e modem MMDVM_HS), ligados com jumpers, numa caixa impressa em 3D. Nenhuma placa para fabricar."
image: assets/og/max-pt.jpg
---

# CE Max: tela grande, sem placa para fabricar

A **CE Max** é o hotspot de mesa desta comunidade: uma **tela de 4" sensível ao toque**, mais fácil de
ler de longe e de usar com o dedo. Você monta em casa só com **módulos prontos**, ligados por fios
com conector (jumpers). Não tem placa para mandar fabricar nem peça para soldar na placa: só os pinos
dos módulos, que às vezes vêm soltos.

![CE Max em pé na mesa, com a tela de 4 polegadas e a antena para cima](../assets/max/hero.jpg)

!!! warning "Projeto: ninguém montou uma ainda"
    O firmware compila (versão `ce-max`) e a caixa foi desenhada em cima das medidas dos módulos,
    mas **nenhuma CE Max foi montada ainda**: a tela de 4" e o toque nunca rodaram em hardware.
    Se você montar uma, conte o resultado numa
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## O que você terá

| De frente | De lado |
|---|---|
| ![de frente, com a barra de toque embaixo](../assets/max/frente.jpg) | ![de lado, inclinada 15 graus no berço](../assets/max/lado.jpg) |
| ![por trás: ventilação e os parafusos da tampa](../assets/max/tras.jpg) | ![sem a tampa: modem, ESP32 e os fios](../assets/max/dentro.jpg) |

![todas as peças separadas](../assets/max/explodida.jpg)

- **Tela de 4,0" com toque**, 480 x 320, o módulo vermelho comum (ST7796S com toque resistivo
  XPT2046). A interface do hotspot ocupa a parte de cima, ampliada, e embaixo fica uma **barra de
  toque** com quatro botões: `<`, `OK`, `>` e `MENU`.
- **YD-ESP32-S3 N16R8**: é o hotspot, com Wi-Fi, rede e painel web.
- **Modem MMDVM_HS simplex** no formato do Raspberry Pi Zero, o mesmo dos hotspots comerciais.
- **Antena no topo**, num conector SMA de painel ligado ao modem por um cabo curto.
- Funciona no **USB**, pela lateral direita: não tem bateria.
- Caixa de **122 x 86 x 40 mm** em três peças impressas, em pé num berço inclinado 15°.

## Quanto custa

Uns **US$ 40 a 60**, quase tudo no modem e na tela, mais uns US$ 5 de plástico e parafusos. Os
preços mudam toda semana: confira antes de comprar.

| Peça | Qtd | Aprox. (US$) |
|---|---|---|
| YD-ESP32-S3 **N16R8** (16 MB de flash, 8 MB de PSRAM) | 1 | 6 a 9 |
| Tela 4,0" SPI 480x320 **ST7796S com toque XPT2046** (a vermelha, com leitor de SD) | 1 | 10 a 15 |
| Modem MMDVM_HS simplex, formato Pi Zero | 1 | 15 a 30 |
| Cabo U.FL para SMA fêmea de painel, uns 10 cm | 1 | 1 a 2 |
| Antena UHF com SMA macho | 1 | 2 a 4 |
| Jumpers fêmea-fêmea de 20 cm (um pente de 40) | 1 | 1,50 |
| Parafusos: 4 M3 x 8 (tela), 4 M3 x 10 (tampa), 4 M2.5 x 6 (modem) | | 1 |
| Uns 110 g de PETG | | 2,50 |

## Ligações

Tudo com jumpers fêmea-fêmea. Use a tabela e confira duas vezes antes de ligar o USB.

| Sinal | GPIO do ESP32 | Vai para |
|---|---|---|
| Tela SCK / SDI (MOSI) | 12 / 11 | tela |
| Tela CS / DC / RESET / LED | 10 / 9 / 8 / 14 | tela |
| Toque T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | tela (pinos `T_`) |
| UART TX / RX do ESP32 | 17 / 18 | modem, pinos 8 / 10 |
| BOOT0 / RESET do modem | 21 / 47 | modem, pinos 38 / 40 |
| 5V | 5V | modem, pino 2, e VCC da tela |
| 3V3 | 3V3 | modem, pino 1 |
| GND | GND | modem, pino 6, e GND da tela |

O toque tem fios próprios, separados dos da tela. O leitor de SD da tela não é usado.

## 1. Imprima a caixa

Três peças, **sem suporte**, em
[`hardware/ce-max/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max/caixa):

| Arquivo | Peça | Como deitar |
|---|---|---|
| `frente.stl` | moldura e paredes: janela da tela, colunas, furo da antena, janela do USB | face para baixo |
| `traseira.stl` | tampa de trás: trilhos do ESP32, espaçadores do modem, ventilação | lado de fora na mesa |
| `pe.stl` | berço inclinado 15° | base na mesa |

PETG ou ASA, camada de 0,2 mm, 3 paredes, 20% de preenchimento.

!!! tip "Meça os seus módulos antes"
    A caixa segue as medidas mais comuns: tela de 105,4 x 68 mm com furos M3 a 3,2 mm das bordas,
    YD-ESP32-S3 de 64 x 28 mm, modem de 65 x 30 mm. Se o seu módulo for diferente, as medidas estão
    no topo do `caixa_max.py`: mude e gere os STLs de novo com o Blender.

## 2. Monte

1. Prenda a **tela** nas quatro colunas da frente com parafusos M3 x 8, o vidro virado para a janela
   e os pinos do lado esquerdo.
2. Passe o **conector SMA de painel** pelo furo do topo, de dentro para fora, e aperte a porca.
3. Prenda o **modem** nos espaçadores da tampa com M2.5 x 6, os chips virados para dentro, e ligue o
   U.FL do cabo da antena.
4. Encaixe o **ESP32** de cabeça para baixo entre os trilhos da tampa, com o USB para o lado da janela.
5. Ligue os **jumpers** pela tabela acima.
6. Feche a tampa com quatro M3 x 10 e apoie a caixa no berço. Rosqueie a antena: nunca transmita
   sem ela.

## 3. Instale o firmware

1. Abra o [instalador web](web-installer.md) no Chrome ou no Edge, escolha **Community Edition** e a
   placa **CE Max (4" touch)**, e clique em **Connect and install**.
2. O hotspot cria a própria rede Wi-Fi. Conecte nela e termine a [primeira configuração](setup.md).
3. Grave o firmware do modem pela página web, em **System > Firmware > MMDVM Modem Firmware**, se o
   seu modem vier sem ele ou com uma versão antiga.

## 4. Calibre o toque

Cada tela de toque sai da fábrica um pouco diferente. Se o toque cair no botão errado, calibre
pelo [console serial](console.md), com o cabo USB ligado no computador:

1. Digite `touch`. Por 5 segundos o hotspot mostra o valor cru de cada toque e onde ele cai na tela.
2. Toque perto dos quatro cantos e anote os valores de x e de y nas bordas.
3. Grave com `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]`. O padrão é
   `300 3800 300 3800 1 0 0`. Use `swap` 1 se mexer o dedo na horizontal mudar o y, e `invx`/`invy`
   1 se um eixo estiver ao contrário.
4. `get touchcal` mostra o que está gravado e `set touchcal default` volta ao padrão.

Um toque na parte de cima da tela só acorda a tela: os comandos ficam na barra de baixo, para um
toque sem querer não escolher nada no menu. Segurar o `OK` por quase um segundo faz o mesmo que
segurar o knob nas outras versões.

!!! tip "Se a imagem sair estranha"
    - **Fundo branco ou cores de negativo:** mude `CE_MAX_TFT_INVERT` para `true` em
      `src/boards/board_ce_max.h` e compile de novo.
    - **Imagem de cabeça para baixo:** `set flip 1` no console (o toque vira junto).
    - **Imagem falhando ou com riscos:** encurte os fios da tela. São 40 MHz passando por jumpers.

## Lista de testes

Conte numa issue, com fotos:

- [ ] O instalador grava e a tela de 4" mostra a imagem, nas cores certas e do lado certo.
- [ ] A barra de toque responde: `<` e `>` trocam a tela, `OK` confirma, `MENU` abre o menu.
- [ ] O modem é detectado e o rádio fala com o hotspot.
- [ ] Os módulos cabem na caixa e a tampa fecha sem apertar os fios.
- [ ] O cabo USB entra pela janela da lateral com a caixa no berço.

## Licença

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt) para a caixa. Feita pela comunidade de
radioamadores, em memória de Gustavo, PU4BLA. Os arquivos e os scripts que os geram estão em
[`hardware/ce-max`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max).
