---
title: QRV Hotspot para o Raspberry Pi
description: "QRV Hotspot: o projeto irmão do CE para quem já tem um Raspberry Pi com hat MMDVM. DMR, D-Star, YSF, P25, NXDN, M17, painel web com cara de rádio e cross-mode C4FM para DMR."
---

# QRV Hotspot para o Raspberry Pi

**Já tem um hotspot com Pi-Star ou WPSD?** O QRV é o projeto irmão do CE para o Raspberry Pi com
hat MMDVM. Mesma comunidade, mesmas ideias, os mesmos sete idiomas, no hardware que você já tem.
Ele instala ao lado do Pi-Star / WPSD e um comando volta para eles.

![Painel de rádio do QRV](../assets/qrv/panel.jpg){ loading=lazy }

[:material-download: Instalar o QRV](https://fernandofatech.github.io/qrv-hotspot/pt/install/){ .md-button .md-button--primary }
[:material-book-open-variant: Documentação completa](https://fernandofatech.github.io/qrv-hotspot/pt/){ .md-button }
[:material-github: Código-fonte](https://github.com/fernandofatech/qrv-hotspot){ .md-button }

## CE ou QRV?

| | Hotspot ESP32 CE | QRV Hotspot |
|---|---|---|
| Computador | ESP32-S3 (poucos dólares) | Raspberry Pi (Zero 2 W ou melhor) |
| Modem | MMDVM_HS simplex | hat MMDVM_HS simplex ou duplex, MMDVM USB |
| Tela | TFT colorida com knob no próprio hotspot | painel web no celular/PC, OLED opcional |
| Instalação | pelo navegador, 1 minuto | um comando por SSH |
| Modos | DMR, YSF, FCS, D-Star, P25, NXDN, M17 | DMR, D-Star, YSF/FCS, P25, NXDN, M17, POCSAG, APRS |
| Melhor para | um hotspot de bolso novo | dar vida nova a um hotspot Pi-Star / WPSD |

## Como funciona

O QRV mantém os programas de rádio que todo hotspot MMDVM roda (MMDVM-Host e os gateways do
G4KLX), oficiais e sem alteração, e troca tudo em volta deles por um programa pequeno, o `ce-pid`,
e um painel web.

```text
Seu rádio ⇄ hat MMDVM ⇄ MMDVM-Host ⇄ gateways ⇄ BrandMeister / refletores
                          │            │
                          └── MQTT ────┴──► ce-pid ──► painel web, OLED
```

- **Um rádio na tela.** LCD, teclas, medidores de RX/TX/Wi-Fi/CPU, mapa ao vivo, VFO e MEM com
  codeplug, linha de comando (`91`, `ysf brazil`, `dcs001 c`, `m17 m17-m17 c`) e atalhos de teclado.
  Uma tela só no celular, no tablet ou no computador.
- **Todos os modos do modem**, cada um com uma chave, e as redes já preenchidas.
- **M17**, com o firmware do modem atualizado pelo navegador (MMDVM_HS 1.6), com backup antes.
- **Cross-mode C4FM ⇄ DMR** sem vocoder, como no CE.
- **Indicativo falado** em voz DMR depois de cada câmbio da rede.
- **TGs do BrandMeister** pelo painel: agenda, um TG por vez, queda por inatividade.
- **Telegram**, avisos no navegador e métricas para o Prometheus.

## Instale em três passos

1. Entre no Pi por SSH (Pi-Star, WPSD ou Raspberry Pi OS 32 bits).
2. Rode:

    ```bash
    curl -fsSL https://github.com/fernandofatech/qrv-hotspot/releases/latest/download/install-qrv.sh | sudo bash
    sudo qrv on
    ```

3. Abra `http://<ip-do-pi>/`, crie uma senha e confira a configuração (o QRV importa indicativo,
   ID, frequência e rede do Pi-Star / WPSD).

`sudo qrv off` devolve a imagem antiga exatamente como estava.

<div class="grid" markdown>

![QRV no celular](../assets/qrv/phone.jpg){ loading=lazy width=300 }

<div markdown>

## Aberto, para todos

O QRV é software livre (GPL-2.0 ou posterior). O código dele foi escrito a partir das
especificações públicas, sem nada do Pi-Star ou do WPSD. Os programas de rádio são do G4KLX e o
firmware do modem é do CA6JAU, e cada versão lista os commits exatos deles.

Issues, traduções e pull requests são bem-vindos no
[GitHub](https://github.com/fernandofatech/qrv-hotspot).

</div>
</div>
