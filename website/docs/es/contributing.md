# Contribuir

Esta edición existe porque los radioaficionados compartieron lo que aprendieron. Puedes ayudar de muchas maneras y ninguna
requiere que seas programador.

## Reportar un problema

[Abre un issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) y
elige el tipo: error, red nueva, traducción, placa nueva, idea. Para errores, la salida de `status`,
`diag`, `stats` y `logs 100` (ver [Diagnóstico](diagnostics.md)) evita mucha adivinanza.

## Buenas primeras contribuciones

- **Probar en tu red** (TGIF, FreeDMR, ADN, DMR+, SystemX, XLX) y contarnos qué funciona.
- **Traducciones**: el sitio está en `website/docs/<language>/`. Corrige una frase o agrega un idioma.
- **Masters**: un host que falta o está desactualizado en `src/web/include/bm_servers.h`.
- **Capturas de pantalla y fotos** de otras placas y cajas.
- **Documentación**: todo lo que te confundió merece una línea aquí.

## Pull requests

1. Haz un fork, crea una rama desde `main` y mantén un solo tema por pull request.
2. `pio run -e tdisplay-s3 -e eth-elite` y `make -C test` deben pasar (GitHub Actions lo verifica).
3. Explica qué probaste y en qué hardware.
4. Conserva el encabezado de licencia y los créditos a PD2EMC y PD8JO en cada archivo que toques.

Las correcciones que también aplican al [proyecto original](https://github.com/javastraat/esp32_mmdvm_hotspot)
se le ofrecen primero a él, para que todos se beneficien.

## Estilo de código

Sigue lo que tienes alrededor: 2 espacios, comentarios que expliquen el *porqué*, inglés en el código y en los registros, sin secretos
en los registros ni en la consola. Ten presente la RAM interna: los búferes grandes van a la PSRAM.
