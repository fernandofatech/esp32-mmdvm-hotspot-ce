# Solução de problemas

??? question "O rádio não ouve nada da rede"
    - `diag`: *Network* está OK? Se não, veja a linha de login e os [problemas de login](networks.md#login-problems).
    - Frequência e color code no rádio exatamente iguais aos do hotspot, **time slot 2**.
    - Há um talkgroup conectado? A BrandMeister só envia o que você assinou: use `tg 91` para testar.
    - `txtest`: seu rádio deve mostrar seu indicativo e o TG 9. Se não mostrar, o problema é o lado
      de RF (frequência, color code ou a lista de RX do rádio).

??? question "A rede não me ouve"
    - O log deve mostrar `RF→Net` quando você transmite. Se não aparecer nada: o hotspot não decodifica
      o seu rádio. Confira frequência, color code, slot 2 e tente outra frequência.
    - `RS FAILED` no log: o sinal está fraco ou fora de frequência. Chegue mais perto, ou ajuste o
      offset de RX do modem (*Modem Settings*).

??? question "O áudio está picotado ou robótico"
    - `diag` → *Audio underruns* e *Latency*. Underruns com latência alta ou sinal de Wi-Fi fraco:
      chegue mais perto do ponto de acesso ou use o perfil de energia `performance`.
    - Underruns com boa conexão: abra uma issue com o `stats`.

??? question "Login recusado"
    Veja [problemas de login](networks.md#login-problems). Os mais comuns: BrandMeister ou TGIF com
    a senha da conta em vez da senha do **hotspot**, e dois hotspots com o mesmo ID
    sem ESSIDs diferentes.

??? question "Fica abrindo o MMDVM-Setup"
    Nenhuma das redes Wi-Fi salvas respondeu. `wifi scan` mostra o que está ao alcance; `wifi list`
    mostra o que está salvo. Hotspots de celular: ative *Maximise compatibility* (iPhone), somente 2,4 GHz.

??? question "A tela ficou escura depois de uma atualização"
    O firmware das placas OLED foi instalado em uma placa TFT. Instale o build `tdisplay-s3`
    pela [página de instalação](install.md).

??? question "A tela está de cabeça para baixo"
    `set flip 1` no console, ou *Rotate screen 180°* no painel web.

??? question "Esqueci a senha da web"
    Use o console: tudo pode ser configurado por lá, sem o login da web. Como último recurso,
    aperte o botão 1 três vezes durante a tela de boot e confirme com mais três apertos:
    isso **apaga todas as configurações** (volta para admin / pi-star, sem Wi-Fi).

??? question "Voltar ao firmware de fábrica"
    Se você instalou com `tools/flash-app1.sh`: `tools/slot.py app0`. Se você apagou o dispositivo:
    grave seu backup (`esptool write_flash 0 backup-16MB.bin`). Sem backup, veja o
    [arquivo de firmwares de fábrica](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).
