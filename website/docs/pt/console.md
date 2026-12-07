# Console serial

Conecte o hotspot por USB e abra qualquer terminal serial a **115200 baud**. Digite `help`. O console
não pede senha: o acesso físico à porta USB é a autorização. Segredos nunca são exibidos.

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## Comandos

| Comando | O que faz |
|---|---|
| `help` | Lista de comandos |
| `version` | A versão da Community Edition deste firmware (informe ao relatar um bug) |
| `status` | Uma linha de JSON: firmware, memória, Wi-Fi, rede, frequências, bateria |
| `stats` | Contadores de rede e áudio em JSON (veja [Diagnóstico](diagnostics.md)) |
| `diag` | Verificação legível: Wi-Fi, DNS, master, latência, áudio, modem, memória |
| `log on` / `log off` | Mostra ou oculta o log ao vivo nesta porta |
| `logs [n]` | As últimas *n* linhas do log (padrão 40) |
| `wifi list` | Redes salvas (sem senhas); `*` marca a que está em uso |
| `wifi use <slot>` | Conecta agora à rede salva nesse slot |
| `wifi scan` | Redes ao alcance, com sinal e canal |
| `wifi add <ssid> [password]` | Salva uma rede no primeiro slot livre. Use aspas em nomes com espaços |
| `wifi del <slot>` | Limpa o slot 0–5 |
| `get <key>` / `set <key> <value>` | Lê ou altera uma configuração (salva na hora) |
| `reconnect` | Faz login na rede DMR novamente |
| `tg <number>` | Conecta um talkgroup |
| `private <call>` · `private <id>` · `private off` | Modo chamada privada: as chamadas do seu rádio vão para essa estação ([Talkgroups](talkgroups.md)) |
| `unlink` | Desconecta os talkgroups dinâmicos (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroups favoritos |
| `power [performance\|balanced\|saver]` | Perfil de energia |
| `today` | Chamadas, tempo no ar e talkgroups mais movimentados de hoje, em JSON |
| `update [check\|install]` | Atualização online: estado, consulta o GitHub, instala a última versão ([Atualização](update.md)) |
| `txtest` | Transmissão de teste de 2 s (seu ID para o TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Percorre as páginas da tela igual ao knob: girar para a direita, girar para a esquerda, apertar, segurar |
| `screenshot` | A tela em RGB565 base64 (`tools/screenshot.py` gera um PNG) |
| `demo [0-3]` | Mostra uma chamada de exemplo na tela (estações fictícias), para fotos |
| `bootlogo reset` | Remove a sua tela de inicialização e volta à padrão ([Telas](screens.md#tela-de-inicializacao-personalizada)) |
| `reboot` | Reinicia |
| `about` | Projeto, autores e licença |

### Chaves para `get` e `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (potência de RF 0–255), `server`, `server2`, `port`,
`password` (somente escrita), `options`, `single` (0/1), `flip` (0/1), `lang` (en, es, pt, it, fr, ja), `lat`, `lon`, `location`,
`description`, `url` e `privacy` (0/1: a tela mostra um indicativo, nome de Wi-Fi e endereços de
exemplo, e apenas chamadas do `demo`, até o próximo reinício). Use aspas em valores com espaços:
`set location "My Town"`.

As configurações de rádio (`rx`, `tx`, `cc`, `power`) valem após o `reboot`; as de rede, após o `reconnect`.

## Linhas legíveis por máquina

Linhas que começam com `@` são JSON (`@status {...}`, `@stats {...}`), fáceis de processar em scripts.
`tools/console.py --json stats` mostra apenas essas.

## Capturas de tela

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
