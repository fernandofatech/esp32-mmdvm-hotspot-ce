# CE Pocket: monte a placa

A **CE Pocket** é uma placa de hotspot aberta, feita por esta comunidade: ESP32-S3, modem MMDVM_HS,
tela colorida de 1,9", knob, LEDs, micro-SD, bateria e USB-C, tudo em **uma placa de 84 x 40 mm**.
A fábrica solda todas as peças. Você encaixa a tela, fecha a caixa impressa em 3D e instala o
firmware por este site.

![CE Pocket de pé na mesa, na caixa impressa em 3D](../assets/pocket/hero.jpg)

!!! warning "Protótipo: nenhuma placa foi fabricada ainda"
    O projeto passa em todas as verificações automáticas (DRC: 0 erros, 0 pads desconectados), mas
    **ninguém montou uma ainda**. As primeiras placas são um teste. Peça o lote mínimo (5 placas),
    monte uma, siga a [lista de testes](#7-lista-de-testes) e conte o resultado numa
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues). Pedido grande para o
    grupo é **depois** que um protótipo funcionar.

**Baixe o guia completo em PDF:**
[Português](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-guia-de-montagem-pt.pdf) ·
[English](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-build-guide-en.pdf)

## O que você terá

| Frente | Verso |
|---|---|
| ![frente](../assets/pocket/frente.jpg) | ![verso, com a ventilação embaixo](../assets/pocket/verso.jpg) |
| ![knob, LEDs e os dois botões redondos](../assets/pocket/knob.jpg) | ![USB-C e fenda do micro-SD](../assets/pocket/portas.jpg) |
| ![lateral](../assets/pocket/lateral.jpg) | ![deitado na mesa](../assets/pocket/deitado.jpg) |

Impressa em PETG transparente, a placa aparece, como nas caixas de acrílico dos hotspots comerciais:

| PETG transparente | PETG transparente, verso |
|---|---|
| ![caixa transparente](../assets/pocket/clara-hero.jpg) | ![caixa transparente, verso](../assets/pocket/clara-verso.jpg) |

- **ESP32-S3-WROOM-1 N16R8** (16 MB de flash, 8 MB de PSRAM): roda este firmware.
- **Modem MMDVM_HS**: ADF7021 + STM32F103 + TCXO de 14,7456 MHz. A parte de RF é o cobre do
  MMDVM_HS_Hat r2.0, já comprovado, sem redesenho. UHF, simplex.
- **Tela colorida de 1,9" e 170 x 320**, o mesmo painel da LilyGO T-Display-S3.
- **Knob** que gira e aperta, botões **SCREEN** e **RESET**, LEDs **CHG / TX / RX**.
- **USB-C** para alimentação, carga, firmware e console serial.
- **Bateria LiPo** interna (603450, uns 1000 mAh), carga de 300 mA, com **chave liga/desliga**.
- Slot de **micro-SD** para logs, listas e o banco de usuários.
- A mesma pinagem da T-Display-S3, então **o firmware Community Edition roda nela sem mudar nada**.

![vista explodida: tampa, capa do knob, placa, bateria, fundo](../assets/pocket/explodida.jpg)

## Onde fica cada coisa

![frente da placa](../assets/pocket/mapa-frente.svg)

![verso da placa](../assets/pocket/mapa-verso.svg)


## Por dentro

Tudo que faz o trabalho fica no verso da placa. Cada bloco está numerado:

![arquitetura do verso da placa](../assets/pocket/arquitetura-verso-pt.jpg)

![arquitetura da frente da placa](../assets/pocket/arquitetura-frente-pt.jpg)

| | |
|---|---|
| ![rádio UHF e modem: ADF7021, STM32, TCXO](../assets/pocket/zoom-radio.jpg) | ![módulo ESP32-S3](../assets/pocket/zoom-esp32.jpg) |
| ![USB-C, carregador, 3,3 V e micro-SD](../assets/pocket/zoom-energia.jpg) | ![frente: knob, LEDs, botões](../assets/pocket/zoom-frente.jpg) |
| ![a placa inteira, frente](../assets/pocket/placa-frente.jpg) | ![a placa inteira, verso](../assets/pocket/placa-verso.jpg) |

Como as peças se encaixam, e uma volta completa:

<video src="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/assets/pocket/montagem.mp4" controls muted loop playsinline width="100%"></video>

<video src="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/assets/pocket/giro.mp4" controls muted loop playsinline width="100%"></video>

## O que você precisa

### Da fábrica (um pedido)

A placa com todas as peças soldadas dos dois lados. Os arquivos estão no repositório:

| Arquivo | Para que serve |
|---|---|
| [`ce-pocket-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-gerbers.zip) | a placa em si (é o primeiro upload) |
| [`bom-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-jlcpcb.csv) + [`posicao-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-jlcpcb.csv) | lista de peças e posições para a **JLCPCB** |
| [`bom-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-pcbway.csv) + [`posicao-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-pcbway.csv) | lista de peças (com código do fabricante) e posições para a **PCBWay** |
| [`ce-pocket-montagem-frente.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-frente.pdf), [`-verso.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-verso.pdf) | desenhos de montagem, para conferir a orientação das peças |

Ou baixe tudo de uma vez:
[`ce-pocket-v0.2-kit.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-v0.2-kit.zip)
(arquivos da fábrica, STL da caixa e este guia em PDF).

### Peças que você compra à parte

| Qtd | Peça | O que procurar |
|---|---|---|
| 1 | **Tela TFT de 1,9"** | 170 x 320, ST7789, **paralela de 8 bits**, **cabo flat de 30 vias e 0,5 mm**: o painel da T-Display-S3. A PCBWay pode comprar para você (é a última linha da BOM deles). Busca: "1.9 inch TFT ST7789 170x320 30 pin". |
| 1 | **Bateria LiPo** | 3,7 V, **603450** (50 x 34 x 6 mm) ou menor, **com circuito de proteção**, plugue **Molex PicoBlade 1,25 mm de 2 vias** (o plugue da bateria da T-Display-S3). Busca: "603450 lipo 1.25mm". |
| 1 | **Antena UHF** | SMA **macho**, 430-440 MHz, **reta, de 4 a 5 cm, sem articulação** (uma "stubby" de hotspot ou de HT). Fica em pé, reta, com o hotspot de pé na mesa. |
| 1 | **Cartão micro-SD** | Opcional. Até 32 GB, formatado em FAT32. |
| 2 | **Parafusos autoatarraxantes M2 x 12** | Fecham a caixa. |
| 1 | **Espuma de 3,5 mm** | Embaixo da bateria. Fita dupla face de espuma serve. |
| 1 | **Fita dupla face fina** | Para fixar a tela na placa. |
| 4 | **Pés de silicone de 5 mm** | Opcional. |
| uns 30 g | **Filamento PETG ou ASA** | Para a caixa. PLA não: amolece num carro quente. |

Ferramentas: multímetro (para conferir a polaridade da bateria), chave Phillips pequena,
impressora 3D (ou um amigo com uma, ou um serviço de impressão), computador com Chrome ou Edge e
**cabo USB-C de dados**.

## Comprando tudo, passo a passo

Tudo de uma vez sai bem mais barato. Os links são buscas: escolha o vendedor com boas avaliações e
entrega para o seu país. Confira os detalhes em [O que você precisa](#o-que-voce-precisa) antes de
pagar. No Brasil, o Mercado Livre entrega mais rápido; o AliExpress costuma ser mais barato.

1. **A placa montada** (um pedido, umas 2 a 4 semanas com o frete):
   [orçamento na JLCPCB](https://cart.jlcpcb.com/quote) ou
   [montagem na PCBWay](https://www.pcbway.com/pcb-assembly.html). O passo a passo está em
   [1. Peça a placa](#1-peca-a-placa).
2. **A tela**, se a fábrica não mandar:
   [TFT 1,9" ST7789 170x320, 30 vias](https://www.aliexpress.com/w/wholesale-1.9-inch-tft-st7789-170x320-30pin.html).
   Tem de ser a paralela de 8 bits, com cabo flat de 30 vias, não a SPI de 8 pinos.
3. **A bateria**: [LiPo 603450 com plugue 1,25 mm](https://www.aliexpress.com/w/wholesale-603450-lipo-battery-1.25mm.html) ou
   [no Mercado Livre](https://lista.mercadolivre.com.br/bateria-lipo-603450). Com circuito de proteção. Menores (502540, 503035)
   também cabem.
4. **A antena**: [stubby UHF reta, SMA macho](https://www.aliexpress.com/w/wholesale-sma-male-433mhz-stubby-antenna.html) ou
   [no Mercado Livre](https://lista.mercadolivre.com.br/antena-sma-macho-uhf-433). SMA **macho** (pino no meio), 433 MHz, 4 a 5 cm,
   sem articulação.
5. **Parafusos e pés**: [parafuso autoatarraxante M2 x 12](https://lista.mercadolivre.com.br/parafuso-auto-atarraxante-m2x12) e
   [pezinhos de silicone de 5 mm](https://lista.mercadolivre.com.br/pe-de-silicone-adesivo-5mm).
6. **Fitas**: [fita dupla face de espuma de 3 mm](https://lista.mercadolivre.com.br/fita-dupla-face-espuma-3mm) para a bateria e
   [fita dupla face fina](https://lista.mercadolivre.com.br/fita-dupla-face-fina) para a tela.
7. **micro-SD** (opcional): qualquer [cartão micro-SD](https://lista.mercadolivre.com.br/cartao-micro-sd-32gb) de até 32 GB.
8. **A caixa**: imprima em [PETG](https://lista.mercadolivre.com.br/filamento-petg-1.75) (cinza escuro ou transparente), ou mande
   os três STL para um serviço de impressão, por exemplo a [JLC3DP](https://jlcpcb.com/3d-printing)
   em nylon (MJF), no mesmo carrinho da placa.
9. **Ferramentas que talvez faltem**: um [cabo USB-C de dados](https://lista.mercadolivre.com.br/cabo-usb-c-dados), um
   [multímetro](https://lista.mercadolivre.com.br/multimetro-digital) simples para a polaridade da bateria e, só se o modem não
   gravar pela página web, um [ST-Link V2](https://lista.mercadolivre.com.br/st-link-v2).

## 1. Peça a placa

O pedido é feito no site da fábrica: você sobe os arquivos acima e paga no final. As duas fábricas
pedem uma conta.

### JLCPCB

1. Em [jlcpcb.com](https://jlcpcb.com), **Order now** e suba o `ce-pocket-gerbers.zip`.
2. Opções da placa:
    - **Layers: 4**, espessura **1.6 mm**.
    - Acabamento (surface finish): **ENIG** (o chip de rádio QFN e o conector de 0,5 mm da tela
      soldam muito melhor assim).
    - Quantidade: **5** para o primeiro protótipo.
    - O resto fica no padrão.
3. Ligue **PCB Assembly**:
    - Tipo: **Standard**.
    - Lado: **Both sides** (knob, botões e LEDs ficam na frente, o resto no verso). Aceite a etapa
      de solda through-hole por causa do knob.
    - Quantidade montada: 2 bastam para o primeiro teste.
4. Suba o `bom-jlcpcb.csv` e o `posicao-jlcpcb.csv`.
5. Na tela de peças, confira linha por linha. Os códigos LCSC são de peças comuns, mas o estoque
   muda. **Linhas sem código LCSC precisam ser escolhidas à mão**: os capacitores e indutores
   pequenos da parte de RF do modem, o conector da tela, o da bateria e o soquete do micro-SD. Use o
   valor e o encapsulamento da linha, e o código do fabricante que está no `bom-pcbway.csv`.
6. Na prévia de posicionamento, confira a rotação do **U1** (ADF7021), **U2** (STM32), **U10**
   (ESP32), **J11**, **J12** e dos três LEDs com os [desenhos de montagem](#da-fabrica-um-pedido).
   Rotação no verso e polaridade de LED são os erros mais comuns.

### PCBWay

1. Em [pcbway.com](https://www.pcbway.com), **PCB Instant Quote** → **PCB Assembly**, suba o
   `ce-pocket-gerbers.zip`: 4 camadas, 1,6 mm, ENIG.
2. Mande o `bom-pcbway.csv` e o `posicao-pcbway.csv`. Esta BOM tem o código do fabricante em todas
   as linhas.
3. Nas observações, escreva: *"Assemble both sides. LCD1 (last BOM line) is not soldered: please
   source it and ship it loose with the boards."*
4. A PCBWay revisa os arquivos e manda o orçamento antes de você pagar.

## 2. Imprima a caixa

Três peças, **sem suporte**, arquivos em
[`hardware/ce-pocket/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa):

![as três peças na mesa da impressora](../assets/pocket/mesa.jpg)

| Arquivo | Peça | Como deitar |
|---|---|---|
| `tampa.stl` | tampa: janela da tela, furos dos LEDs, dois botões redondos flexíveis | face para baixo |
| `fundo.stl` | fundo: berço da bateria, torres dos parafusos, aberturas | piso na mesa |
| `capa-knob.stl` | capa do knob | de cabeça para baixo |

- **PETG ou ASA**, camada de 0,2 mm, 3 a 4 paredes, 20% de preenchimento, bico de 0,4 mm.
- No mínimo 3 camadas de topo/fundo na tampa, para os botões redondos de 1 mm dobrarem sem trincar.
- Se uma abertura ficar justa, abra com uma broca. Nunca force a placa.

Fechada, a caixa mede **88 x 44 x 17 mm** (21 mm no knob).

## 3. Monte

| Bateria no fundo | Placa por cima | Tampa fechada |
|---|---|---|
| ![bateria sobre a espuma no fundo](../assets/pocket/passo1.jpg) | ![placa por cima, bateria ligada](../assets/pocket/passo2.jpg) | ![tampa fechada, knob no lugar](../assets/pocket/passo3.jpg) |

1. **Tela.** Passe o cabo flat da tela pela fenda da borda esquerda da placa. No verso, levante a
   trava do **J11**, encaixe o cabo com os **contatos virados para a placa** e abaixe a trava. Fixe
   o painel na frente com fita dupla face fina, dentro do contorno marcado. Embaixo dele estão
   impressos os indicativos de quem fez o projeto.
2. **Polaridade da bateria. Não pule esta etapa.** Com o multímetro, confira o plugue: **o pino 1,
   marcado `+` ao lado do J13, tem de ser o positivo.** Muita bateria barata vem com os fios
   invertidos, e bateria invertida queima o carregador. Se a sua vier invertida, troque os dois
   terminais de lugar no plugue (levante as travinhas de plástico com uma agulha).
3. **Bateria no fundo.** Cole a espuma no berço do fundo e deite a bateria sobre ela, com os fios
   para o lado do plugue. Deixe a chave da borda direita em **OFF**.
4. **Placa por cima**, tela para cima, e ligue a bateria no **J13**.
5. **Tampa.** Pressione: ela trava no degrau do fundo. Coloque os dois parafusos **M2 x 12** por
   baixo, passando pela placa, até a tampa. Firmes, sem apertar demais.
6. **Knob.** Coloque a capa sobre o encoder, prenda com a porca M7 e a arruela do próprio encoder,
   e encaixe o botão do knob.
7. Rosqueie a **antena**. Nunca transmita sem antena.

## 4. Instale o firmware

1. Ligue o **USB-C** (a chave pode ficar em OFF: o USB alimenta a placa e carrega a bateria). O LED
   **CHG** acende enquanto a bateria carrega.
2. Abra o [instalador web](web-installer.md) no Chrome ou no Edge, escolha **Community Edition** e
   **TFT pocket hotspot (T-Display-S3)**, e clique em **Connect and install**. A placa aparece como
   uma porta serial USB.
3. O hotspot cria a própria rede Wi-Fi. Conecte nela e termine a [primeira configuração](setup.md):
   indicativo, ID DMR, rede, frequência e o Wi-Fi da sua casa.
4. Na configuração, em **placa**, escolha **1.9" TFT hotspot (commercial board)**: ela usa os mesmos
   pinos de knob da Pocket (A = GPIO 2, B = GPIO 1).
5. Se a imagem ficar de cabeça para baixo, digite `set flip 1` (ou `set flip 0`) no
   [console serial](console.md). Gira na hora e fica salvo.

## 5. Grave o firmware do modem

O STM32 do modem vem vazio da fábrica. O próprio hotspot grava, pelas linhas BOOT0 e NRST ligadas
ao ESP32. Não precisa de gravador.

1. Na página web do hotspot, abra **System > Firmware**.
2. Em **MMDVM Modem Firmware**, escolha **Single MMDVM Modem v1.6.1** (é o `mmdvm_hs_hat_fw.bin`
   do CA6JAU, feito para o MMDVM_HS_Hat com TCXO de 14,7456 MHz, que é o da Pocket).
3. Clique em **Download & Flash**, espere chegar a 100% e reinicie.
4. Em **System > Modem** deve aparecer a versão do modem.

Se a gravação pela web falhar com o chip vazio, use um ST-Link nos **pads SWD** da frente, à direita
do knob (1 = 3V3, SWDIO, SWCLK, NRST, GND), e grave o mesmo `mmdvm_hs_hat_fw.bin` no endereço
`0x08000000`. Depois conte numa issue: quer dizer que o caminho automático precisa de ajuste.

## 6. Ajustes finais

- **micro-SD:** vem **desligado**. Ligue em **System > Hardware > SD Card** e salve. O cartão entra pela
  fenda da borda de baixo: empurre com a unha ou a ponta de um clipe até travar, e de novo para soltar.
- **Offset de frequência:** calibre como em qualquer hotspot MMDVM_HS. Acompanhe o BER na
  [página de diagnóstico](diagnostics.md) enquanto fala com o rádio perto, e ajuste o offset de RX
  até ficar o mais baixo possível.
- **Bateria:** a carga leva umas 4 horas. Não carregue no sol nem em carro fechado. Se for ficar no
  USB o dia todo, deixe sem bateria.

## 7. Lista de testes

Confira nas primeiras placas e poste o resultado numa issue, com fotos:

- [ ] Antes de ligar pela primeira vez, sem curto entre **3V3** e **GND** (multímetro, continuidade).
- [ ] No USB: 3,3 V no pad 1 do SWD, LED CHG aceso com bateria, apagado ou piscando sem.
- [ ] A placa aparece no USB e o instalador web grava.
- [ ] A tela mostra a imagem, na posição certa (ou depois do `set flip`).
- [ ] Knob: girar troca a tela, apertar abre o menu. SCREEN e RESET funcionam.
- [ ] O Wi-Fi conecta e a página web abre.
- [ ] O firmware do modem grava pela página web e a versão do modem aparece.
- [ ] Os LEDs TX e RX acendem; o rádio ouve o hotspot e o hotspot ouve o rádio.
- [ ] BER abaixo de 1% depois da calibração.
- [ ] Bateria: funciona na bateria sem o USB, a chave desliga e ela carrega.
- [ ] O micro-SD monta depois de ligado.
- [ ] Depois de 30 minutos no ar, nada esquenta a ponto de incomodar ao toque.

## Problemas comuns

| O que acontece | O que conferir |
|---|---|
| Nada acende, não aparece no USB | Cabo USB-C só de carga (use um de dados); solda em curto no USB-C (J12) ou no ESP32 (U10). |
| Tela branca ou preta | Cabo flat mal encaixado no J11, trava aberta ou contatos virados para o lado errado. |
| Imagem de cabeça para baixo | `set flip 1` no console serial. |
| Knob não faz nada | A placa escolhida na configuração tem de ser **1.9" TFT hotspot (commercial board)**. |
| "Modem not detected" | Grave o firmware do modem (etapa 5). Depois confira o U2 e o TCXO de 14,7456 MHz (X1). |
| O rádio não ouve | Antena colocada? Mesma frequência e color code nos dois? Depois, o offset de RX/TX. |
| LED CHG apagado com bateria | Polaridade da bateria, proteção da bateria desarmada (carregue uma vez no USB). A chave não interfere na carga. |

Qualquer outra coisa: [abra uma issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)
com fotos dos dois lados da placa.

## Licença

A parte do modem vem do MMDVM_HS_Hat r2.0 de Mathis Schmieder e colaboradores, sob
[CC BY-NC-SA 3.0](https://creativecommons.org/licenses/by-nc-sa/3.0/). A CE Pocket é uma obra
derivada sob a **mesma licença**: monte para você e para os amigos, compartilhe e modifique, mas
**não venda com fins lucrativos**.

Os arquivos do projeto, os scripts que os geram e as notas técnicas completas estão em
[`hardware/ce-pocket`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket).
