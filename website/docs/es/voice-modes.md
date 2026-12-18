# Modos de voz

El hotspot habla **DMR, C4FM (YSF y FCS), D-Star, M17, P25 y NXDN**, y puede llevar una radio C4FM a un
talkgroup DMR. Hay un modo activo a la vez; cambiar lleva un segundo y no requiere reiniciar. Esta
página es la versión corta de cada modo: qué programar en la radio y cómo elegir dónde hablar. Los
detalles están en [Redes](networks.md).

!!! info "Wiki de modos"
    Para la historia de cada modo, las radios que lo hablan, un ejemplo práctico de configuración de la
    radio y codeplugs listos, mira la [Wiki de modos](wiki/index.md).

| Tu radio | Modo en el hotspot | Dónde hablas | Necesitas |
|---|---|---|---|
| DMR | DMR | talkgroups de BrandMeister, TGIF, FreeDMR, ADN, DMR+, SystemX | DMR ID |
| DMR | DMR con un reflector XLX | un módulo XLX (de la A a la Z) | DMR ID |
| Yaesu C4FM | YSF | reflectores YSF o salas FCS | indicativo |
| Yaesu C4FM (DN) | C4FM > DMR | un talkgroup DMR | DMR ID |
| D-Star | D-STAR | reflectores XLX, DCS y XRF | indicativo |
| M17 | M17 | reflectores M17 (mrefd), módulos de la A a la Z | indicativo |
| P25 | P25 | reflectores P25 (el número es el talkgroup) | DMR ID |
| NXDN | NXDN | reflectores NXDN (el número es el talkgroup) | NXDN ID |

En todos los modos la radio usa la **frecuencia del hotspot** para RX y TX (símplex).

## Cambiar de modo

* **Pantalla:** pulsa la perilla → *Modo*, gira hasta el modo y pulsa.
* **Página web:** el selector *Modo activo* del panel.
* **Consola:** `mode dmr`, `mode ysf`, `mode dstar`, `mode m17`, `mode p25`, `mode nxdn`, `mode ysf2dmr`, `mode off`.

El modo se mantiene tras reiniciar. *Apagado (sin modo de voz)* deja el Wi-Fi y la página web
encendidos con el módem en silencio.

![Menú de la perilla](../assets/screens/tft-mode-menu.png){ width="320" }
![Modo](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**Radio:** el código de color del hotspot (1), **time slot 2**, un contacto de llamada de grupo al
talkgroup (por ejemplo TG 91), los talkgroups en la lista de grupos de recepción. La llamada privada
4000 desconecta; la llamada privada 9990 es el Parrot de BrandMeister.

**Elegir el talkgroup:** transmite en él desde la radio, o pulsa la perilla → *Talkgroups* y enlázalo
desde el hotspot (sin programar la radio). Ver [Talkgroups](talkgroups.md).

## DMR en un reflector XLX { #xlx }

!!! tip "Nuevo, a pedido de los usuarios"
    La lista de reflectores XLX está en el hotspot: elige el número y el módulo, sin buscar ninguna
    dirección.

**Radio:** el canal DMR de arriba, con el contacto **TG 6** (llamada de grupo) en el time slot 2.
Opcional: las llamadas privadas 4001 a 4026 cambian el módulo (de la A a la Z), 4000 desenlaza.

**Elegir el reflector:** en la página web, *DMR Mode → DMR Network → Server → Reflector XLX*. Luego, en
la pantalla, pulsa la perilla → *Talkgroups*: *Reflectores XLX* (la lista, unos 900), *Escribir un
número XLX*, *Módulo* y *Desenlazar*. Consola: `xlx link 950 D`, `xlx module E`, `xlx off` para volver a
tu master.

![Inicio XLX](../assets/screens/tft-xlx-home.png){ width="320" }
![Menú XLX](../assets/screens/tft-xlx-chooser.png){ width="320" }
![Lista XLX](../assets/screens/tft-xlx-list.png){ width="320" }
![Módulo XLX](../assets/screens/tft-xlx-module.png){ width="320" }

Detalles: [Reflectores XLX](networks.md#xlx).

## C4FM: reflectores YSF

**Radio (Yaesu):** un canal en la frecuencia del hotspot, modo digital **DN** o **VW**, DG-ID **00** (o
desactivado). Wires-X no se usa.

**Elegir el reflector:** pulsa la perilla → *Reflectores YSF*: favoritos, por país, todos por nombre, o
escribe el número. Consola: `ysf link 21080`, `ysf unlink`.

![Inicio YSF](../assets/screens/tft-ysf-home.png){ width="320" }
![Reflectores YSF](../assets/screens/tft-ysf-chooser.png){ width="320" }
![Por país](../assets/screens/tft-ysf-groups.png){ width="320" }
![Lista de reflectores](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM: salas FCS { #fcs }

!!! tip "Nuevo, a pedido de los usuarios"
    FCS es la otra red C4FM. En modo YSF el hotspot enlaza un reflector YSF **o** una sala FCS.

**Radio:** el mismo canal C4FM que para YSF.

**Elegir la sala:** pulsa la perilla → *Reflectores YSF* → *Salas FCS*: salas favoritas, *Escribir una
sala* (por ejemplo `00450` para FCS004-50), o un servidor y luego una sala. Consola: `ysf fcs 00450`,
`ysf fcs list 4`.

![Elemento Salas FCS](../assets/screens/tft-ysf-fcs.png){ width="320" }
![Servidores FCS](../assets/screens/tft-fcs-servers.png){ width="320" }
![Salas FCS](../assets/screens/tft-fcs-rooms.png){ width="320" }

Detalles: [Salas FCS](networks.md#fcs-rooms).

## Radio C4FM en un talkgroup DMR { #c4fm-dmr }

!!! tip "Nuevo, a pedido de los usuarios"
    Como YSF2DMR en un Pi-Star: tu Yaesu habla en un talkgroup DMR a través del login DMR que ya
    tienes.

**Radio:** el canal C4FM, pero **solo DN** (VW no se puede convertir; la pantalla te lo avisa).

**Elegir el talkgroup:** primero configura DMR (usa el mismo login). Luego pulsa la perilla → *Modo* →
*C4FM > DMR*, y en el menú *Talkgroup C4FM > DMR*: uno de tus favoritos DMR o escribe un número.
Consola: `xmode tg 91`, `mode ysf2dmr`.

![C4FM > DMR durante una llamada](../assets/screens/tft-x2d-home.png){ width="320" }
![Menú](../assets/screens/tft-x2d-menu.png){ width="320" }
![Talkgroup](../assets/screens/tft-x2d-tg.png){ width="320" }

Detalles: [Radio C4FM en talkgroups DMR](crossmode.md).

## D-Star

**Radio:** un canal en modo DR en la frecuencia del hotspot:

| Campo | Valor |
|---|---|
| MY | tu indicativo |
| RPT1 | indicativo del hotspot, letra del módulo en la 8.ª posición (`PA1ABC B`) |
| RPT2 | indicativo del hotspot, `G` en la 8.ª posición (`PA1ABC G`) |
| UR | `CQCQCQ` |

**Elegir el reflector:** pulsa la perilla → *Reflectores D-Star*: favoritos, XLX / DCS, XRF o escribe
un número XLX, y luego el módulo. Desde la radio: UR `XLX123BL` enlaza, `       U` desenlaza. Consola:
`dstar link XLX123 B`. Los reflectores REF (DPlus) no están soportados.

![Inicio D-Star](../assets/screens/tft-ds-home.png){ width="320" }
![Reflectores D-Star](../assets/screens/tft-ds-chooser.png){ width="320" }
![Lista de reflectores](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**Radio:** un canal M17 en la frecuencia del hotspot, origen = tu indicativo, CAN 0. El destino puede
ser cualquiera: las llamadas van al reflector enlazado.

**Elegir el reflector:** pulsa la perilla → *Reflectores M17* → *Lista de reflectores*, y luego el
módulo. Desde la radio: destino `M17-XOR C` enlaza, `UNLINK` desenlaza, `ECHO` es la prueba de eco.
Consola: `m17 link M17-XOR C`.

Detalles: [M17](m17.md).

## P25

**Radio:** un canal P25 convencional en la frecuencia del hotspot, **NAC 293**, el talkgroup del
reflector (por ejemplo 10200). El ID de tu radio es tu DMR ID.

**Elegir el talkgroup:** pulsa la perilla → *Talkgroups P25*, o llama a otro talkgroup de la lista
desde la radio (el TG 9999 desenlaza). Consola: `p25 link 10200`.

![Inicio P25](../assets/screens/tft-p25-home.png){ width="320" }
![Talkgroups P25](../assets/screens/tft-p25-chooser.png){ width="320" }
![Lista P25](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**Radio:** un canal NXDN convencional en la frecuencia del hotspot, **NXDN 4800 (6,25 kHz)**, **RAN 1**,
una llamada de grupo al talkgroup del reflector (por ejemplo 65000).

**Elegir el talkgroup:** pulsa la perilla → *Talkgroups NXDN*, o llámalo desde la radio (el TG 9999
desenlaza). Consola: `nxdn link 65000`.

![Inicio NXDN](../assets/screens/tft-nxdn-home.png){ width="320" }
![Talkgroups NXDN](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## Escuchar en el navegador { #player }

El botón 🔊 de la barra superior de la página web abre el **reproductor**: una ventanita que reproduce la
llamada que pasa por el hotspot, en el navegador, con medio segundo de retraso. Reproduce los siete modos de voz:
**DMR**, **M17**, **P25**, **D-Star**, **NXDN** y **YSF** en modo ancho (VW) y normal (DN), del reflector y
de tu radio. Las llamadas cifradas quedan en silencio. Para un talkgroup de BrandMeister, la página Live
también tiene el enlace **Escuchar en Hoseline**.

La primera vez, el navegador carga el decodificador de voz (unos 200 KB) desde GitHub y entrega una copia
al hotspot, que la guarda en LittleFS. El reproductor y sus decodificadores son obra de PD2EMC en el
firmware original; los decodificadores son Codec 2 y los decodificadores IMBE y D-Star de RadioFoundry
y el dmr-vocoder de VA3BPF para AMBE+2, usado con su permiso para radioaficionados (créditos en la página License).

### Hablar desde el reproductor (M17) { #talk }

En modo **M17**, enlazado a un reflector, el reproductor muestra también un botón **Mantén para hablar**.
Mantenlo (o la barra espaciadora) y habla; suéltalo para terminar. Con **Toca para empezar, toca para
terminar** marcado, un toque empieza y el siguiente termina, y el botón de play/pausa de unos auriculares hace
lo mismo mientras el reproductor suena. El navegador graba el micrófono y codifica Codec 2 él mismo; el hotspot
lo envía al reflector como una llamada de tu indicativo, solo por la red (no lo transmite por RF). Con una
llamada en el aire el botón responde "ocupado", y la llamada se corta a los 3 minutos.

- **El micrófono necesita HTTPS.** Los navegadores solo abren el micrófono en páginas seguras, y el hotspot
  sirve HTTP. Ponlo detrás de un proxy inverso con HTTPS en tu red (Traefik, Caddy, nginx) o, en Chrome o Edge
  (también en Android), añade la dirección del hotspot en
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure`. En iPhone o iPad solo funciona HTTPS.
- **Auriculares Bluetooth:** emparéjalos con el teléfono o el ordenador. El ESP32-S3 solo tiene Bluetooth LE,
  sin los perfiles Classic que usan los auriculares (A2DP, HFP), así que el hotspot no puede emparejarlos.
- Por ahora solo M17. Los otros modos necesitan un codificador de voz en el navegador; DMR espera el permiso
  del autor para usar su codificador.

## Qué se probó en el aire

La parte de red de cada modo se probó con reflectores y talkgroups reales. Las llamadas desde una radio
real se probaron en DMR. En los demás modos la parte de radio sigue el software de referencia
(MMDVMHost y los gateways de G4KLX) y los vectores de prueba, pero todavía no se ha probado con una
radio real. Si usas alguno de ellos, cuéntanos cómo fue en [Ayuda](help.md): le sirve a todos.
