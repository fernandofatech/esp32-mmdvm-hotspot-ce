# Talkgroups

Con una radio de un solo canal, cambiar de talkgroup significaba marcar 4000 para soltar el anterior y
luego transmitir en el nuevo. Esta edición permite que lo haga el **hotspot**.

## Enlazar un talkgroup

| Dónde | Cómo |
|---|---|
| Pantalla | **Pulsa la perilla** → *Talkgroups* → *Favoritos* (u otra opción, [más abajo](#en-la-pantalla-el-menu-talkgroups)), gira hasta el que quieras, **pulsa** para enlazar |
| Página web | *DMR Mode → Talkgroups*: pulsa **Link** en un favorito, escribe un número o explora la lista |
| Consola | `tg 91` |

El hotspot envía una llamada corta (cerca de un segundo, sin audio) al talkgroup, exactamente como transmitir
en él desde la radio, y la red lo agrega como talkgroup dinámico. Otros en ese talkgroup
pueden ver tu indicativo por un momento.

## En la pantalla: el menú Talkgroups

*Pedido por los usuarios.* **Pulsa la perilla** → *Talkgroups* abre un pequeño menú de elección:

| Opción | Qué hace |
|---|---|
| *Favoritos* | Tus favoritos, como antes: gira y **pulsa** para enlazar |
| *Todos los talkgroups de BrandMeister* | La lista completa de BrandMeister por región: primero tu país (los tres primeros dígitos de tu DMR ID), luego *Mundial* (números por debajo de 1000) y luego todos los demás países. Abre uno, gira hasta el talkgroup y **pulsa** para enlazarlo |
| *Escribir un talkgroup* | Un teclado numérico (hasta 7 dígitos). El nombre aparece cuando el número está en la lista de BrandMeister; **OK** lo enlaza |
| *Llamada privada* | Escribe un indicativo o un DMR ID: mira el [modo llamada privada](#modo-llamada-privada-nuevo) más abajo |

**Mantén** la perilla para volver un paso. Girando rápido por una lista larga, la selección avanza cinco filas a la vez.

El hotspot descarga la lista de BrandMeister (unos 45 KB) la primera vez que la abres, la guarda en
memoria y una copia en su flash, así que sigue ahí tras reiniciar; a los siete días se descarga de
nuevo. Sin internet la pantalla lo indica: **pulsa** para reintentar.

| Menú Talkgroups | Todos los talkgroups de BrandMeister | Lista de una región |
|---|---|---|
| ![Menú Talkgroups](../assets/screens/tft-tg-menu.png) | ![Regiones de BrandMeister](../assets/screens/tft-tg-bm-regions.png) | ![Lista de BrandMeister](../assets/screens/tft-tg-bm-list.png) |

En la pantalla el menú dice *Favoritos (3)* (el número es cuántos favoritos guardaste),
*Todos los talkgroups de BrandMeister*, *Escribir un talkgroup* y *Llamada privada*. Las regiones
muestran cuántos talkgroups tiene cada una; dentro de una región la línea de abajo dice
*pulsar: conectar   mantener: volver*.

![Escribir un talkgroup](../assets/screens/tft-tg-type.png){ width="480" }

*Escribir un talkgroup*: gira hasta un dígito y **pulsa** para escribirlo, *del* borra, **OK**
enlaza. El nombre aparece encima del número en cuanto coincide con la lista de BrandMeister (aquí
724, *Brazil Nacional*).

## Modo llamada privada (nuevo)

!!! warning "Aún no probado en el aire"
    *Pedido por los usuarios.* El modo llamada privada es nuevo en la v2026.12.07.3 y todavía no se ha
    probado en el aire. Si lo usas, cuéntanos cómo fue en [Ayuda](help.md).

Llama a una estación en privado desde una radio que solo tiene canales de talkgroup. **Pulsa la
perilla** → *Talkgroups* → *Llamada privada*, escribe el indicativo (o el DMR ID) y elige **OK**: el
hotspot lo busca en radioid.net y muestra el nombre, la ciudad y el ID. **Pulsa** para activarlo,
**mantén** para cancelar.

| Indicativo o DMR ID | PRIV en la pantalla | Cancelar llamada privada |
|---|---|---|
| ![Teclado de llamada privada](../assets/screens/tft-tg-private.png) | ![Marca PRIV](../assets/screens/tft-tg-priv-marker.png) | ![Cancelar llamada privada](../assets/screens/tft-tg-menu-priv.png) |

El teclado dice *Indicativo o DMR ID, OK lo busca*: gira hasta una tecla, **pulsa** para escribirla,
*del* borra, **OK** busca la estación.

Mientras está activo:

- cada llamada de tu radio va a la red como **llamada privada a esa estación**, sea cual sea el
  talkgroup de la radio. Las llamadas a 4000 (desconectar) y 9990 (loro) no cambian;
- la pantalla muestra **PRIV** y el indicativo arriba;
- termina solo tras **10 minutos** sin llamadas de tu radio, o con
  *Cancelar llamada privada …* en el menú de la perilla.

Consola: `private PU2XYZ`, `private 7241234`, `private off`, y `private` para ver el estado.

!!! note
    Tu radio sigue mostrando el talkgroup al que llamó: el hotspot cambia el destino camino de la
    red. La respuesta vuelve como llamada privada a tu propio DMR ID.

## Soltar todos los talkgroups (4000)

| Dónde | Cómo |
|---|---|
| Pantalla | **Pulsa la perilla** → *Disconnect TG (4000)* → **pulsa** |
| Página web | **Disconnect talkgroups (4000)** |
| Consola | `unlink` |

BrandMeister, TGIF y XLX reciben una llamada privada a 4000; FreeDMR, ADN y SystemX una llamada de grupo al
TG 4000, que es lo que espera cada una. Los talkgroups estáticos (definidos en BrandMeister SelfCare o con
opciones RPTO) no se ven afectados.

## Un talkgroup a la vez

Actívalo con el interruptor de la página web o con `set single 1`. Cuando tu radio llama a otro
talkgroup, la llamada pasa como siempre; cuando sueltas el PTT, el hotspot suelta los demás (4000)
y enlaza de nuevo el nuevo. Siempre terminas solo en el último talkgroup que llamaste.

FreeDMR trae la misma idea integrada: `SINGLE=1` en las [opciones](networks.md#options-rpto).

## Favoritos

Hasta 16 talkgroups con nombre, que se muestran en la pantalla TALKGROUPS.

- Página web: **★ Add** junto a un número o a una entrada del catálogo, **✕** para quitar.
- Consola: `fav`, `fav add 91 World-wide`, `fav del 91`.

## El catálogo de BrandMeister

En la página web, abre **Browse BrandMeister talkgroups**: la lista oficial (alrededor de 1.850
talkgroups en 155 países) la carga tu navegador directamente desde
`api.brandmeister.network` (la pantalla tiene su propia copia, mira arriba). Elige un país, o busca por
nombre o número, y luego **Link** o **★**.

!!! note
    Algunos talkgroups regionales no están en la lista pública de BrandMeister. Escribe su número en su lugar.
    Otras redes no tienen lista pública: usa números y favoritos.

## Reflectores XLX

En un reflector XLX, una llamada privada a **4001–4026** selecciona el módulo A–Z y 4000 desconecta;
luego habla en el TG 9, ranura de tiempo 2. `tg 4001` enlaza el módulo A desde el hotspot.
