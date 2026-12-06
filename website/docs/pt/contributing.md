# Como contribuir

Esta edição existe porque radioamadores compartilharam o que aprenderam. Você pode ajudar de muitas
formas, e nenhuma delas exige que você seja programador.

## Relate um problema

[Abra uma issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) e
escolha o tipo: bug, nova rede, tradução, nova placa, ideia. Para bugs, a saída de `status`,
`diag`, `stats` e `logs 100` (veja [Diagnóstico](diagnostics.md)) evita muito palpite.

## Boas primeiras contribuições

- **Teste na sua rede** (TGIF, FreeDMR, ADN, DMR+, SystemX, XLX) e conte o que funciona.
- **Traduções**: o site fica em `website/docs/<language>/`. Corrija uma frase ou adicione um idioma.
- **Masters**: um host que falta ou está desatualizado em `src/web/include/bm_servers.h`.
- **Capturas de tela e fotos** de outras placas e caixas.
- **Documentação**: tudo que confundiu você merece uma linha aqui.

## Pull requests

1. Faça um fork, crie um branch a partir da `main` e mantenha um assunto por pull request.
2. `pio run -e tdisplay-s3 -e eth-elite` e `make -C test` precisam passar (o GitHub Actions verifica).
3. Explique o que você testou e em qual hardware.
4. Mantenha o cabeçalho de licença e os créditos a PD2EMC e PD8JO em todo arquivo que você tocar.

Correções que também valem para o [projeto original](https://github.com/javastraat/esp32_mmdvm_hotspot)
são oferecidas a ele primeiro, para que todos se beneficiem.

## Estilo de código

Siga o que estiver ao redor: 2 espaços, comentários que dizem *por quê*, inglês no código e nos logs,
nenhum segredo nos logs ou no console. Tenha a RAM interna em mente: buffers grandes vão para a PSRAM.
