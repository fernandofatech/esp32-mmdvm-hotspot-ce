---
description: "A versão mais simples deste projeto: só DMR na BrandMeister, nada para escolher."
title: BrandMeister Edition
---

# BrandMeister Edition

A versão mais simples e leve deste projeto, para quem só usa **DMR na BrandMeister**. É o mesmo
firmware com menos escolhas: nada para errar nos menus.

| | Community Edition | BrandMeister Edition |
|---|---|---|
| DMR na BrandMeister | sim | sim |
| Outras redes DMR (TGIF, FreeDMR, ADN, DMR+, SystemX) e XLX | sim | não |
| D-Star, M17, C4FM/YSF, P25, NXDN, C4FM para DMR | sim | não |
| Wi-Fi, página web, atualização online, talkgroups, BrandMeister ao vivo, mapa, MQTT, Telegram, APRS, POCSAG, bateria | sim | sim |
| Tamanho do firmware (hotspot de bolso com TFT) | 3,09 MB | 2,96 MB |

## A abertura de aniversário

Ao ligar, a BrandMeister Edition mostra uma pequena homenagem à rede: os anos desde que a BrandMeister começou, em 2014 (contados pela data da versão, então cada versão conta sozinha), as masters e as repetidoras e hotspots no ar pelo mundo, e uma curiosidade da BrandMeister. Três toques no botão continuam abrindo a recuperação, como em todo boot. É uma homenagem não oficial da comunidade.

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## Mesmo código, toda atualização

A BrandMeister Edition sai do mesmo código da Community Edition, em toda versão: cada correção e cada novidade chegam nas duas no mesmo dia, só fica de fora o que não é BrandMeister.

## Instalação

No [instalador online](web-installer.md) escolha **BrandMeister Edition**. Por enquanto ela existe
para o hotspot de bolso com TFT (T-Display-S3).

Ou, num hotspot que já roda a Community Edition: **Atualizar firmware › Edição: BrandMeister**, escolha uma versão e aperte duas vezes. Sem cabo.

## Atualizações

A atualização online continua na mesma edição: um hotspot BrandMeister Edition baixa o
`tdisplay-s3-bm-app.bin` de cada versão. A tela mostra **BM** ao lado da versão, e o `status` do
console diz `"edition":"BrandMeister Edition"`.

## Voltar para a edição completa

No hotspot: **Atualizar firmware › Edição: Community**, escolha uma versão e aperte duas vezes. Ou instale a *Community Edition* pelo instalador online. As configurações ficam, a não ser que você apague o aparelho.

Pela página web do hotspot: **System › Firmware**. Na BrandMeister Edition ela mostra um aviso com o botão **Install the Community Edition (complete)**, que instala a versão completa mais nova numa vez só.
