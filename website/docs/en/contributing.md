# Contributing

This edition exists because hams shared what they learned. You can help in many ways, and none of
them needs you to be a programmer.

## Report a problem

[Open an issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) and
choose the kind: bug, new network, translation, new board, idea. For bugs, the output of `status`,
`diag`, `stats` and `logs 100` (see [Diagnostics](diagnostics.md)) saves a lot of guessing.

## Good first contributions

- **Test on your network** (TGIF, FreeDMR, ADN, DMR+, SystemX, XLX) and tell us what works.
- **Translations**: the site is in `website/docs/<language>/`. Fix a sentence or add a language.
- **Masters**: a host missing or outdated in `src/web/include/bm_servers.h`.
- **Screenshots and photos** of other boards and cases.
- **Documentation**: anything that confused you is worth a line here.

## Pull requests

1. Fork, branch from `main`, keep one topic per pull request.
2. `pio run -e tdisplay-s3 -e eth-elite` and `make -C test` must pass (GitHub Actions checks it).
3. Explain what you tested and on which hardware.
4. Keep the license header and the credits to PD2EMC & PD8JO in every file you touch.

Fixes that also apply to the [original project](https://github.com/javastraat/esp32_mmdvm_hotspot)
are offered to it first, so everyone benefits.

## Code style

Follow what is around you: 2 spaces, comments that say *why*, English in code and logs, no secrets
in logs or on the console. Keep internal RAM in mind: large buffers go to PSRAM.
