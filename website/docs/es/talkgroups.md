# Talkgroups

Con una radio de un solo canal, cambiar de talkgroup significaba marcar 4000 para soltar el anterior y
luego transmitir en el nuevo. Esta edición permite que lo haga el **hotspot**.

## Enlazar un talkgroup

| Dónde | Cómo |
|---|---|
| Pantalla | Ve a **TALKGROUPS** (botón 2 / girar la perilla), **pulsa** para elegir, gira para moverte, **pulsa** de nuevo para enlazar |
| Página web | *DMR Mode → Talkgroups*: pulsa **Link** en un favorito, escribe un número o explora la lista |
| Consola | `tg 91` |

El hotspot envía una llamada corta (cerca de un segundo, sin audio) al talkgroup, exactamente como transmitir
en él desde la radio, y la red lo agrega como talkgroup dinámico. Otros en ese talkgroup
pueden ver tu indicativo por un momento.

## Soltar todos los talkgroups (4000)

| Dónde | Cómo |
|---|---|
| Pantalla | **Mantén pulsado el botón 2** en cualquier pantalla |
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
`api.brandmeister.network`, así que el hotspot no guarda ninguna copia en memoria. Elige un país, o busca por
nombre o número, y luego **Link** o **★**.

!!! note
    Algunos talkgroups regionales no están en la lista pública de BrandMeister. Escribe su número en su lugar.
    Otras redes no tienen lista pública: usa números y favoritos.

## Reflectores XLX

En un reflector XLX, una llamada privada a **4001–4026** selecciona el módulo A–Z y 4000 desconecta;
luego habla en el TG 9, ranura de tiempo 2. `tg 4001` enlaza el módulo A desde el hotspot.
