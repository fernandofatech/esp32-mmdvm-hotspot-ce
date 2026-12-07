# Primera configuración

El hotspot necesita cuatro cosas: una red Wi-Fi, tu indicativo y DMR ID, una frecuencia, y una red
DMR con su contraseña. Elige la forma que más te guste.

=== "Teléfono (red de configuración)"

    1. Sin ninguna red Wi-Fi conocida al alcance, el hotspot abre su propia red **`MMDVM-Setup`**
       (contraseña `mmdvm1234`).
    2. Únete a ella con tu teléfono: la página de configuración se abre sola (o ve a `http://192.168.4.1`).
    3. Inicia sesión con **admin / pi-star** y cambia esa contraseña de inmediato
       (*Administration*).
    4. Agrega tu Wi-Fi en *WiFi Config*: hasta 6 redes, por ejemplo la de casa y el hotspot de tu teléfono.
       El hotspot las prueba en orden (primero la ranura 0) y vuelve a abrir `MMDVM-Setup` solo
       cuando ninguna responde.

=== "Computadora (consola USB)"

    Abre cualquier terminal serie a **115200 baudios** (Arduino Serial Monitor, `screen`, PuTTY,
    `tools/console.py`) y escribe:

    ```text
    wifi add "Home WiFi" homepassword
    wifi add "My Phone" phonepassword
    set callsign N0CALL
    set id 1234567
    set essid 1
    set rx 433050000
    set tx 433050000
    set cc 1
    set server 2001.master.brandmeister.network
    set password your-hotspot-password
    reboot
    ```

    Nada secreto se imprime de vuelta: `get password` solo indica si hay una definida.

=== "Interfaz web"

    Una vez que el hotspot esté en tu Wi-Fi, abre `http://esp32-mmdvm.local` (o su dirección IP,
    que se muestra en la pantalla) y ve a *Hotspot Config* y *DMR Mode*.

## Los ajustes, uno por uno

| Ajuste | Qué ingresar |
|---|---|
| Indicativo | Tu indicativo con licencia |
| DMR ID | Tu ID de 7 dígitos de [radioid.net](https://radioid.net) |
| ESSID | `0` para ninguno, o `1`–`99`: la red ve `ID × 100 + ESSID` (9 dígitos). Usa un ESSID distinto para cada hotspot que tengas. |
| Frecuencia RX / TX | En Hz, p. ej. `433050000`. Un hotspot simplex usa el mismo valor para ambas. Usa una frecuencia de hotspot permitida en tu país y alejada de las entradas de repetidoras y de los satélites. |
| Código de color | Normalmente `1`. Debe coincidir con el canal de tu radio. |
| Servidor | Un master de tu red: ver [Redes](networks.md) |
| Contraseña | BrandMeister y TGIF: tu **contraseña de hotspot** personal de su página de self-care. Otras redes: la contraseña pública, que se completa por ti en la página web. |

## La radio

Programa un canal en tu radio con: la misma frecuencia (simplex), el mismo código de color,
**ranura de tiempo 2**, y un contacto para el talkgroup que quieras (por ejemplo TG 91, mundial). Agrega un
contacto de llamada privada **4000** si también quieres soltar talkgroups desde la radio. Con esta
edición también puedes hacerlo desde el hotspot: ver [Talkgroups](talkgroups.md).

## La pantalla está al revés

Las cajas comerciales montan la pantalla de ambas maneras. Gírala desde el menú de la perilla
(*Rotate screen*), con `set flip 1` en la consola o *Rotate screen 180°* en el panel web. Cambia al instante y se conserva después de reiniciar.

## Idioma de la pantalla y versión

Hasta que elijas un idioma (menú de la perilla → *Language*, o `set lang` en la consola), la
pantalla usa el idioma del navegador con el que hiciste la primera configuración. La versión del
firmware aparece en letra grande cada vez que arranca el hotspot; los otros lugares donde verla
están en [Actualización](update.md#que-version-tengo).
