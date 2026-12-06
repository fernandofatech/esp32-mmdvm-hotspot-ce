# Redes

Todas las redes de abajo hablan el mismo protocolo **Homebrew (MMDVM)**, así que el hotspot se conecta a
todas de la misma manera: solo cambian el host, el puerto, la contraseña y las opciones. En la página web
(*DMR Mode → DMR Network*) elige un master de la lista y el puerto y la contraseña pública se completan
por ti.

| Red | Puerto | Contraseña | Opciones (RPTO) | Notas |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personal: *SelfCare → Hotspot Security* | No se usan: define los talkgroups estáticos en SelfCare | Elige el master de tu país (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personal: *tgif.network → User Security* | No se usan | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italia: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Las opciones están totalmente soportadas. |
| **ADN Systems** | 62031 | `passw0rd` | Misma sintaxis que FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Los masters se indican como direcciones IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Reflectores XLX** | **62030** | `passw0rd` | No se usan | Ingresa la IP del reflector como servidor personalizado. |

Fuentes: la [lista de hosts DMR de Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), los sitios
web de las redes y el código fuente de [DMRGateway](https://github.com/g4klx/DMRGateway). Los hosts cambian: si un
master deja de responder, consulta la página de la propia red.

## Master de respaldo

*Fallback server* recibe un segundo master **de la misma red**. Cuando los reintentos de inicio de sesión
en el primero fallan, el hotspot pasa al segundo y lo registra. Déjalo vacío para quedarte en uno solo.

## Opciones (RPTO) { #options-rpto }

El campo *Options* se envía después del inicio de sesión, exactamente como lo escribes (como máximo 255 caracteres). Así
FreeDMR, ADN, DMR+ y SystemX definen talkgroups estáticos, el reflector por defecto, el idioma de
los anuncios de voz y más. BrandMeister y TGIF lo ignoran.

Ejemplo para FreeDMR, TG 91 estático en la ranura 2, un solo talkgroup a la vez, temporizador de 10 minutos:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problemas de inicio de sesión { #login-problems }

Cuando el master rechaza al hotspot responde *NAK*; la consola (`diag`) y el registro indican en qué
paso y qué suele significar:

| Rechazado en | Causa habitual |
|---|---|
| Login | El DMR ID (o ID + ESSID) no es conocido o no está permitido en esta red |
| Password | Contraseña del hotspot incorrecta. BrandMeister y TGIF usan la personal de su página de self-care, no la contraseña de tu cuenta |
| Configuration | Este ID ya está conectado desde otro hotspot: dale a cada hotspot su propio ESSID |
| Running | El master cerró la sesión: a menudo el mismo ID inició sesión en otro lugar |
| No answer | El host es incorrecto, está caído o tu internet lo bloquea: no es un problema de contraseña |
