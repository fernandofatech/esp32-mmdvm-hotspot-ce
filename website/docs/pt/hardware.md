---
description: "Monte o seu hotspot ESP32 MMDVM: LilyGO T-Display-S3, placa MMDVM_HS, antena, bateria e caixa, ou a placa CE Pocket."
---

# Monte o seu

!!! tip "Pedido dos usuários"
    Esta página foi escrita a pedido de usuários que queriam montar o hotspot por conta própria.

O hotspot são duas placas conversando por uma linha serial: um **ESP32-S3 com tela colorida** que roda
este firmware (Wi-Fi, rede, tela, página web) e um **modem MMDVM_HS** que cuida da parte de rádio
(o mesmo modem usado nos hotspots Pi-Star). Você pode comprar as duas separadas e ligá-las com oito
fios, ou comprar o hotspot de bolso pronto, que já traz as duas dentro.

## Como funciona

![Como o hotspot funciona: rádio, modem, ESP32-S3, Wi-Fi e a rede DMR](../assets/diagrams/architecture.svg)

O que cada parte faz:

| Parte | Função |
|---|---|
| **Rádio DMR** | Seu HT ou móvel, programado com a frequência, o color code, o slot e o talkgroup do hotspot ([Configuração](setup.md)). |
| **Modem MMDVM_HS** | Recebe e transmite DMR em UHF com potência muito baixa (alguns miliwatts, para o mesmo cômodo ou a mesma casa). O STM32 dele roda o firmware aberto MMDVM_HS de CA6JAU e converte RF em quadros DMR e vice-versa. |
| **ESP32-S3** | Roda este firmware: conversa com o modem pela linha serial, entra na rede DMR pelo Wi-Fi, encaminha os quadros de voz nos dois sentidos, desenha a tela e serve a página web. |
| **Tela e knob** | Mostram quem está falando, o estado da rede e o menu; o knob controla tudo sem celular ([Telas](screens.md)). |
| **Bateria** | Opcional. A T-Display-S3 carrega pela USB e mede a tensão dela ([Energia](power.md)). |
| **Rede DMR** | O hotspot entra como qualquer repetidora Homebrew ([Redes](networks.md)). |

Uma chamada, passo a passo: você aperta o PTT do rádio → o modem recebe o RF e entrega quadros DMR ao
ESP32 → o ESP32 os envia pela internet à rede → a rede os distribui a todos no talkgroup. As chamadas
que vêm da rede fazem o mesmo caminho ao contrário e saem do modem para o seu rádio.

## Opção 1: o hotspot de bolso pronto

Um hotspot de bolso com tela colorida de 1,9", knob e bateria é vendido pela internet, normalmente
anunciado como "ESP32 MMDVM hotspot 1.9 inch LCD". Por dentro é o mesmo projeto da opção 2: um módulo
ESP32-S3 com a pinagem da LilyGO T-Display-S3 (marcado "JumboSPOT ESP32 V1.0") e um modem MMDVM_HS
simplex. Este firmware roda nele: instale pela página [Instalação](install.md).

!!! warning
    Esses aparelhos são vendidos por terceiros com uma cópia modificada do firmware de PD2EMC e PD8JO,
    sem autorização dos autores (veja [Créditos](credits.md)). Este projeto não vende nada e não tem
    ligação com esses vendedores. Se puder, monte o seu.


!!! info "Esgotado (dezembro de 2026)"
    O anúncio de sempre deste modelo no AliExpress esgotou, então os links que você encontrar podem não funcionar mais. Muitas unidades já estão em uso com este firmware, e a comunidade pediu ao vendedor que volte a oferecê-lo. Enquanto isso, monte o seu (opção 2) ou use as placas abertas deste projeto ([CE Pocket](pocket.md), [CE Lite](ce-lite.md)).

    Ele era vendido pela [Selected Tool Store no AliExpress](https://a.aliexpress.com/_Evji2mA). É um aparelho muito bom: se você quer um, entre em contato com a loja e peça que volte a vendê-lo. O firmware é gratuito e se instala pelo navegador em poucos minutos. Este é um projeto da comunidade: buscamos o amor pelo radioamadorismo, não lucro.

## Opção 2: monte a partir das peças

### Lista de compras

| Qtd | Peça | O que procurar | Exemplo |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | A versão **LCD 1,9" simples** (não AMOLED, não Touch, não Long). ESP32-S3 com 16 MB de flash e 8 MB de PSRAM. Peça **com os pinos soldados** se você não solda. | [Loja LILYGO no AliExpress](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **Modem MMDVM_HS, simplex** | "MMDVM jumbospot simplex", "MMDVM_HS_Hat" para Raspberry Pi, **UHF** (430–440 MHz). Um chip ADF7021. Só a placa ou o kit com antena; você não precisa do Raspberry Pi, do OLED nem da caixa. Placas duplex (dois chips) ainda não são suportadas. | [Placa](https://www.aliexpress.com/item/4000970674794.html), [kit com antena](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **Antena UHF** | Antena SMA pequena para 430–440 MHz. Normalmente vem com o modem. | |
| 1 | **Encoder rotativo com botão** | EC11, 5 pinos (A, B, C e dois do botão). Opcional, mas recomendado: sem ele você usa os dois botões da T-Display-S3. | [EC11 avulso](https://www.aliexpress.us/item/3256805559743740.html), [módulo EC11](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **Bateria Li-ion/LiPo** | Opcional. 3,7 V de uma célula com plugue **JST 1.25 mm** de 2 pinos (o conector da T-Display-S3); de 500 a 1500 mAh é mais que suficiente. **Confira a polaridade** com a placa antes de ligar: baterias baratas vêm com ela invertida. | [Busca no AliExpress](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **Jumpers** | Fios Dupont fêmea-fêmea, ou fio fino se você soldar. | |

Os links são exemplos, não indicação de vendedor: os anúncios mudam com frequência, então confira a
descrição e as fotos antes de comprar. Os preços costumam ficar em torno de 25 USD pela T-Display-S3 e
de 10 a 15 USD pelo modem.

### Ligações

O modem tem um conector de 40 pinos de Raspberry Pi. Só seis deles são usados. O pino 1 é o de ilha
quadrada (ou marcado "1"); os pinos ímpares ficam numa fileira e os pares na outra.

![Ligação da T-Display-S3 ao modem MMDVM_HS e ao encoder rotativo](../assets/diagrams/wiring.svg)

| T-Display-S3 | Vai para | Observações |
|---|---|---|
| GPIO 43 | pino 8 do modem | ESP32 transmite, modem recebe (115200 baud) |
| GPIO 44 | pino 10 do modem | Modem transmite, ESP32 recebe |
| GPIO 17 | pino 38 do modem | BOOT0 do modem: só usado para atualizar o firmware do modem pela página web |
| GPIO 18 | pino 40 do modem | RESET do modem: o hotspot reinicia o modem a cada partida |
| 3V3 | pino 1 do modem | Alimenta o modem (consome bem menos de 100 mA) |
| GND | pino 6 do modem | Terra comum |
| GPIO 2 | encoder A | O firmware liga os pull-ups internos, não precisa de resistor |
| GPIO 1 | encoder B | Se o knob girar ao contrário, troque A e B |
| GPIO 0 | botão do encoder | O outro pino do botão vai ao GND. Mesmo pino do botão BOOT |
| GND | encoder C | Pino comum, o do meio dos três |

!!! note "Nota"
    O GPIO 0 também é o botão BOOT. Se o knob estiver apertado quando a placa liga, o ESP32 entra em
    modo de download em vez do hotspot; basta soltar e apertar RESET.

Estes são os padrões do firmware e os mesmos pinos do hotspot pronto. Se ligar de outro jeito, mude-os
na página web em **Settings → Hardware Settings**.

### Montagem

1. **Ligue e teste antes de fechar qualquer coisa.** Conecte a T-Display-S3 ao computador pelo USB-C.
2. **Instale o firmware** pelo [instalador online](web-installer.md) (escolha a versão TFT 1,9" / LilyGO).
3. **Conecte ao Wi-Fi** e configure seu indicativo e seu DMR ID ([Configuração](setup.md)).
4. **Confira o modem.** A tela de status não pode mostrar **NO MODEM**; na página web, o firmware do
   modem aparece como `MMDVM_HS_Hat-v1.x.x`. Se mostrar NO MODEM, confira primeiro os pinos 8 e 10 (TX e
   RX são cruzados: o TX do ESP32 vai ao RX do modem).
5. **Rosqueie a antena antes de qualquer transmissão.** Transmitir sem antena pode danificar o modem.
6. **Programe o rádio** com a frequência, o color code e o slot mostrados na tela **Radio setup** do
   hotspot, e faça uma chamada de teste no TG 91 ou num talkgroup de eco (parrot).
7. **Feche tudo.** Uma caixinha de montagem ou um gabinete impresso em 3D servem; deixe a antena fora
   de qualquer caixa metálica.

!!! warning "Licença e frequências"
    Este é um equipamento de radioamador: você precisa de licença de radioamador para transmitir, e a
    frequência tem de estar dentro da faixa de radioamador do seu país e do plano de banda para hotspots
    de voz digital. O firmware é gratuito para radioamadores licenciados, apenas para uso não comercial
    (veja [Créditos](credits.md)).

## Opção 3: a placa CE Pocket

Uma placa aberta feita por esta comunidade, com tudo isso numa placa só de 84 x 40 mm, montada
pela fábrica: veja [CE Pocket: monte a placa](pocket.md). Ainda é um protótipo.

## A placa CE Lite (a mais barata)

Uma placa simples de 98 x 74 mm, só com peças de furo (dá para soldar com ferro comum), que recebe três
módulos prontos encaixados: um ESP32-S3-DevKitC-1 N16R8, o mesmo modem MMDVM_HS e uma tela SPI de 1,9"
de 8 pinos, com o mesmo vidro da T-Display-S3. Sai por volta de US$ 24 a 45 por hotspot, quase tudo no
modem e no DevKit, e não tem bateria (funciona no USB). No instalador, escolha **CE Lite**. Arquivos,
lista de peças e montagem: [hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite). Ainda é um projeto: nenhuma placa foi feita. Página completa, com fotos, caixa e vídeo: [CE Lite](ce-lite.md).

## A CE Max (tela de 4" com toque)

Uma versão de mesa sem placa nenhuma para fabricar: YD-ESP32-S3 N16R8, tela SPI de 4" (480 x 320) com toque e o
modem MMDVM_HS, ligados com jumpers numa caixa impressa em 3D. Custa uns US$ 40 a 60. No instalador, escolha
**CE Max (4" touch)**. Ainda é um projeto: ninguém montou uma. Página completa: [CE Max](ce-max.md).

## Outras placas

O firmware também roda na placa ETH-Elite ESP32-S3, com OLED e porta Ethernet opcional (versão
`eth-elite`). Todos os GPIOs das duas placas estão em
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md).
Montou em outra placa? Abra uma issue com os detalhes para que ela seja incluída
([Como contribuir](contributing.md)).
