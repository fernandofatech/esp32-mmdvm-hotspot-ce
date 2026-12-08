# Primeros pasos

De un hotspot nuevo a tu primera llamada, paso a paso. Lleva unos 20 minutos. Cada paso enlaza a la
página con todos los detalles, por si los necesitas.

## Lo que necesitas

* El hotspot: un ESP32 con un hat MMDVM_HS y una pantalla (ver [Arma el tuyo](hardware.md)), o un
  hotspot de bolsillo ya armado.
* Una **radio digital** en la banda de 70 cm: DMR (la mayoría de los portátiles económicos), Yaesu C4FM,
  D-Star, P25 o NXDN.
* Una **licencia de radioaficionado** y tu indicativo. Los hotspots transmiten, así que la licencia es
  obligatoria.
* Un **DMR ID** para DMR, P25 y NXDN: gratis en [RadioID.net](https://radioid.net). Puede tardar un día
  en llegar. YSF, FCS y D-Star solo necesitan tu indicativo.
* Una computadora con Chrome o Edge (para instalar) y una red Wi-Fi (la de casa o la de tu teléfono).

## 1. Instala el firmware

Conecta el hotspot a la computadora con un cable USB y abre el
[Instalador en línea](web-installer.md). Elige el firmware, pulsa **Install** y espera más o menos un
minuto. No hay nada que descargar ni compilar.

Otras formas (línea de comandos, conservar el firmware de fábrica): [Instalar](install.md).

## 2. Conéctalo al Wi-Fi

Si no hay ninguna red conocida al alcance, el hotspot abre su propio Wi-Fi, **`MMDVM-Setup`** (contraseña
`mmdvm1234`). Conéctate a él con el teléfono: la página de configuración se abre sola. Entra con
**admin / pi-star**, **cambia esa contraseña de inmediato** y luego agrega tu Wi-Fi en *WiFi Config*.
Puedes guardar hasta 6 redes, por ejemplo la de casa y el punto de acceso de tu teléfono.

El instalador en línea también puede enviar el Wi-Fi y los demás ajustes justo después de instalar: ver
[Primera configuración](setup.md).

## 3. Tu indicativo, ID y frecuencia

En la página web del hotspot (`http://esp32-mmdvm.local`, o la dirección IP que aparece en la pantalla):

* **Indicativo** y **DMR ID** (*DMR Mode*).
* **Frecuencia**: una sola frecuencia para RX y TX (símplex), dentro de la parte de hotspots o digital
  del plan de banda de 70 cm de tu país. Mantente lejos de las entradas de repetidores y de 435 a
  438 MHz (satélites). Ante la duda, pregunta en tu radioclub.
* **Código de color 1** está bien para empezar.

## 4. Elige una red

DMR es el modo por defecto. Elige un master en *DMR Mode → DMR Network*: el puerto y la contraseña
pública se completan solos.

* **BrandMeister** (la más grande): elige el master de tu país y define una contraseña de hotspot en
  [SelfCare](https://brandmeister.network) (*Hotspot Security*); luego escribe la misma contraseña en el
  hotspot.
* **TGIF, FreeDMR, ADN, DMR+, SystemX** o un **reflector XLX**: ver [Redes](networks.md).

Guarda. Después del reinicio la pantalla dice **CONNECTED** y las barras se ponen verdes.

## 5. Programa tu radio

Para DMR, crea un canal:

| Campo | Valor |
|---|---|
| Frecuencia de RX y TX | la frecuencia del hotspot (la misma para las dos) |
| Código de color | 1 (el del hotspot) |
| Time slot | **2** |
| Contacto | TG 91 (mundial) o el talkgroup de tu país, como llamada de grupo |
| Lista de grupos de recepción | los talkgroups que quieres escuchar |

La mayoría de los usuarios de hotspot agregan también un contacto de llamada privada **9990** (Parrot, la
prueba de eco de BrandMeister) y una llamada privada **4000** (desconectar).

Para los otros modos (C4FM, D-Star, P25, NXDN) ver [Modos de voz](voice-modes.md): cada uno tiene su
propia tabla corta.

## 6. Haz tu primera llamada

1. Selecciona el contacto Parrot (llamada privada 9990) y transmite unos segundos: di tu indicativo.
2. Suelta. Un momento después la red te devuelve tu voz. Si te escuchas, la radio, el hotspot y la red
   funcionan.
3. Ahora selecciona un talkgroup y escucha primero. Transmite, espera medio segundo y habla.

La pantalla muestra quién habla, el nombre y el país según RadioID, y el talkgroup:

![Llamada](../assets/screens/tft-call.png){ width="480" }

## 7. Usa la perilla

Pulsa la perilla para abrir el menú; gírala para moverte; mantenla pulsada para volver.

* **Talkgroups**: favoritos, todos los talkgroups de BrandMeister por región, o escribe un número.
  Enlazar desde aquí no requiere programar la radio.
* **Disconnect TG (4000)**: suelta los talkgroups dinámicos, sin marcar 4000 en la radio.
* **Modo**: DMR, YSF, P25, NXDN, D-Star, C4FM > DMR o apagado.

Todas las pantallas están en [Pantallas](screens.md).

## Siguientes pasos

* Prueba otro modo: [Modos de voz](voice-modes.md).
* Mantén tus talkgroups en BrandMeister: [Talkgroups](talkgroups.md).
* Algo no funciona: [Solución de problemas](troubleshooting.md) y [Ayuda](help.md).
