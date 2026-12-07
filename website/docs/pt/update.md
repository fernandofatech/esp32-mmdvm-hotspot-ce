# Atualização

O hotspot se atualiza sozinho a partir das [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
deste projeto: sem computador e sem arquivo para baixar. Ele precisa de internet no Wi-Fi.

## Pelo knob

Menu → **Firmware update**. A página mostra a versão do hotspot e a última release:

- *Up to date*: nada a fazer.
- *Update available*: aperte uma vez (*push again to install*) e aperte de novo. O download leva
  cerca de um minuto; o progresso aparece na tela e o hotspot reinicia com a versão nova.

Quando há uma release esperando, o próprio item do menu mostra *Firmware update: vX ready*.

![Firmware update](../assets/screens/tft-update.png){ width="480" }

## Pela página web

*Menu → System → Firmware*. O cartão **ESP32 firmware** mostra *Community Edition* com a versão e a
última release (*Check now* consulta de novo). **Install** baixa e grava; a página acompanha o
progresso.

![Firmware page](../assets/screens/web/firmware.png)

*Other update options* mantém os caminhos antigos: enviar um arquivo `.bin`, instalar o firmware
original de PD2EMC e PD8JO ou (ETH-Elite) a imagem de fábrica.

## Pelo console

```text
update            # state: current, latest, progress
update check      # ask GitHub now
update install    # download and install the latest release
```

## Qual versão eu tenho?

A versão (por exemplo *v2026.12.07.3*) aparece em letra grande toda vez que o hotspot liga, no
canto de baixo à esquerda dos menus do knob, em *Menu → Créditos*, no rodapé de toda página web e
com `version` no console serial. Informe a versão quando relatar um problema.

## O que acontece, e o que é seguro

- O firmware é gravado no **outro** slot de aplicação; o que está rodando não é tocado até o novo
  estar completo e verificado. Um download que falhe ou seja interrompido não muda nada: tente de novo.
- Um arquivo feito para outra placa é recusado antes de gravar qualquer coisa (*Wrong firmware*).
- As configurações (Wi-Fi, indicativo, rede, favoritos) ficam.
- Builds feitos do seu próprio código dizem `dev` e veem toda release como mais nova.

!!! warning "Dual boot com o firmware de fábrica"
    Se você mantém o firmware do vendedor no primeiro slot e roda este no segundo
    ([Instalação → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), uma atualização grava
    no primeiro slot e **substitui o firmware de fábrica**. Guarde o seu backup completo
    (`read_flash 0 ALL`): com ele você sempre pode gravar o firmware de fábrica de volta, ou restaurá-lo
    pelo [instalador online](web-installer.md).

## Outros caminhos

- **Instalador no navegador:** aperte o botão de instalar de novo e escolha *não* apagar: as configurações ficam.
- **Arquivos de release:** `esptool write_flash 0x10000 <board>-app.bin`.
