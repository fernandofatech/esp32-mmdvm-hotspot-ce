# Contributing

Thank you for helping! Hams of every level are welcome: testing on your network, a translation or
a better sentence in the docs are as valuable as code.

- **Questions and ideas:** [Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions).
- **Bugs, new networks, boards, translations:** [open an issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose).
  For bugs, attach the output of `status`, `diag`, `stats` and `logs 100` from the serial console.
  They contain no passwords.

## Pull requests

1. Fork and branch from `main`. One topic per pull request.
2. Build both boards and run the tests:
   ```bash
   pio run -e tdisplay-s3 -e eth-elite
   make -C test
   ```
3. Say what you tested and on which hardware and network.
4. Keep the license header and the credits to PD2EMC & PD8JO in every file you touch.
5. Never commit passwords, your Wi-Fi, your hotspot password or private addresses.

Fixes that also apply to the [original project](https://github.com/javastraat/esp32_mmdvm_hotspot)
are offered there too, so everyone benefits.

## Documentation and translations

The site lives in `website/docs/<language>/` (`en` is the reference; `es`, `pt`, `it`, `fr`, `ja`).
Preview it with:

```bash
pip install -r website/requirements.txt
mkdocs serve -f website/mkdocs.yml
```

## Code style

Follow the surrounding code: 2 spaces, comments that explain *why*, English in code and logs.
Internal RAM is the scarce resource on the ESP32: large buffers go to PSRAM.

By contributing you agree that your work is published under the project [license](LICENSE).
