---
title: QRV Hotspot para la Raspberry Pi
description: "QRV Hotspot: el proyecto hermano del CE para quien ya tiene una Raspberry Pi con hat MMDVM. DMR, D-Star, YSF, P25, NXDN, M17, panel web con aspecto de radio y modo cruzado C4FM a DMR."
---

# QRV Hotspot para la Raspberry Pi

**¿Ya tienes un hotspot con Pi-Star o WPSD?** QRV es el proyecto hermano del CE para la Raspberry Pi
con hat MMDVM. La misma comunidad, las mismas ideas, los mismos siete idiomas, en el hardware que ya
tienes. Se instala junto a Pi-Star / WPSD y un comando vuelve a ellos.

![Panel de radio de QRV](../assets/qrv/panel.jpg){ loading=lazy }

[:material-download: Instalar QRV](https://fernandofatech.github.io/qrv-hotspot/es/install/){ .md-button .md-button--primary }
[:material-book-open-variant: Documentación completa](https://fernandofatech.github.io/qrv-hotspot/es/){ .md-button }
[:material-github: Código fuente](https://github.com/fernandofatech/qrv-hotspot){ .md-button }

## ¿CE o QRV?

| | Hotspot ESP32 CE | QRV Hotspot |
|---|---|---|
| Ordenador | ESP32-S3 (pocos dólares) | Raspberry Pi (Zero 2 W o mejor) |
| Módem | MMDVM_HS simplex | hat MMDVM_HS simplex o dúplex, MMDVM USB |
| Pantalla | TFT a color con perilla en el hotspot | panel web en el teléfono/PC, OLED opcional |
| Instalación | desde el navegador, 1 minuto | un comando por SSH |
| Modos | DMR, YSF, FCS, D-Star, P25, NXDN, M17 | DMR, D-Star, YSF/FCS, P25, NXDN, M17, POCSAG, APRS |
| Ideal para | un hotspot de bolsillo nuevo | dar nueva vida a un hotspot Pi-Star / WPSD |

## Cómo funciona

QRV mantiene los programas de radio que usa todo hotspot MMDVM (MMDVM-Host y los gateways de
G4KLX), oficiales y sin cambios, y reemplaza todo lo que los rodea por un programa pequeño,
`ce-pid`, y un panel web.

```text
Tu radio ⇄ hat MMDVM ⇄ MMDVM-Host ⇄ gateways ⇄ BrandMeister / reflectores
                         │            │
                         └── MQTT ────┴──► ce-pid ──► panel web, OLED
```

- **Una radio en la pantalla.** LCD, teclas, medidores de RX/TX/Wi-Fi/CPU, mapa en vivo, VFO y MEM
  con codeplug, línea de comandos (`91`, `ysf brazil`, `dcs001 c`, `m17 m17-m17 c`) y atajos de
  teclado. Una sola pantalla en el teléfono, la tableta o el ordenador.
- **Todos los modos del módem**, cada uno con un interruptor, y las redes ya configuradas.
- **M17**, con el firmware del módem actualizado desde el navegador (MMDVM_HS 1.6), con copia antes.
- **Modo cruzado C4FM ⇄ DMR** sin vocoder, como en el CE.
- **Indicativo hablado** en voz DMR después de cada llamada de la red.
- **TG de BrandMeister** desde el panel: horario, un TG a la vez, baja por inactividad.
- **Telegram**, avisos en el navegador y métricas para Prometheus.

## Instala en tres pasos

1. Entra a la Pi por SSH (Pi-Star, WPSD o Raspberry Pi OS de 32 bits).
2. Ejecuta:

    ```bash
    curl -fsSL https://github.com/fernandofatech/qrv-hotspot/releases/latest/download/install-qrv.sh | sudo bash
    sudo qrv on
    ```

3. Abre `http://<ip-de-la-pi>/`, crea una contraseña y revisa los ajustes (QRV importa indicativo,
   ID, frecuencia y red de Pi-Star / WPSD).

`sudo qrv off` devuelve la imagen anterior tal como estaba.

<div class="grid" markdown>

![QRV en el teléfono](../assets/qrv/phone.jpg){ loading=lazy width=300 }

<div markdown>

## Abierto, para todos

QRV es software libre (GPL-2.0 o posterior). Su código se escribió a partir de las
especificaciones públicas, sin nada de Pi-Star ni de WPSD. Los programas de radio son de G4KLX y el
firmware del módem es de CA6JAU, y cada versión lista sus commits exactos.

Issues, traducciones y pull requests son bienvenidos en
[GitHub](https://github.com/fernandofatech/qrv-hotspot).

</div>
</div>
