# Fonts for the screen languages

`tools/tft_i18n_build.py` takes from these fonts only the characters the screen texts use
and writes them into `src/display/tft_i18n.h`.

- `misaki_gothic_2nd.bdf`: Misaki Gothic 2nd, 8×8 Japanese pixel font by Num Kadoma
  (https://littlelimit.net/misaki.htm, version 2021-05-05). Free software: unlimited permission
  to use, copy and distribute it, with or without modification, commercially or not. Provided
  "as is", without warranty.
- Latin letters with accents are drawn from the 5×7 font of GFX Library for Arduino (Adafruit
  GFX classic font, BSD), which PlatformIO installs with the build.
