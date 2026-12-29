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
| `telemetry` · `telemetry send` | Mostra exatamente o que o ping anônimo envia e o último resultado; `send` manda agora. `set telemetry 0` desliga, `set map 1` mostra seu indicativo no mapa ([Telemetria e privacidade](privacy.md)) |
| `diag` | Verificação legível: Wi-Fi, DNS, master, latência, áudio, modem, memória |
| `jitter` · `jitter result` | Teste de ping de 30 s ao master DMR: latência, jitter, pings perdidos e um resultado ([Diagnóstico](diagnostics.md)) |
| `support` | O arquivo de suporte para relatos de problema, sem nenhum segredo ([Diagnóstico](diagnostics.md)) |
| `aprs` · `aprs now` | Relatório de posição APRS-IS: estado e último resultado, ou enviar um agora ([Redes](networks.md)) |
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
| `bm static` | Talkgroups estáticos (e dinâmicos) do hotspot no BrandMeister ou no TGIF ([gerenciador BrandMeister](talkgroups.md#bm-manager)) |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | Adiciona ou remove um talkgroup estático (slot 2 se não informar) |
| `bm drop` | Derruba os talkgroups dinâmicos pela API do BrandMeister |
| `unlink` | Desconecta os talkgroups dinâmicos (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroups favoritos |
| `profile [list]` | Perfis salvos (rede, servidor, frequências, talkgroup); `*` marca o ativo. Senhas só como *set* / *not set* ([Redes](networks.md#perfis)) |
| `profile save <n> [nome]` | Salva os ajustes atuais de rede e rádio como perfil 1–5 |
| `profile load <n>` | Aplica o perfil *n*, salva como ajustes atuais e reconecta (sem reiniciar) |
| `profile rename <n> <nome>` · `profile del <n>` | Renomeia ou apaga um perfil |
| `hose [all\|country]` | Talkgroups da BrandMeister em uso agora (a página BM AGORA), chamadas no ar primeiro; `all` / `country` trocam o filtro. Conecta ao feed por uns 15 s ([Telas](screens.md#bm-live)) |
| `power [performance\|balanced\|saver]` | Perfil de energia |
| `today` | Chamadas, tempo no ar e talkgroups mais movimentados de hoje, em JSON |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|off]` | Mostra ou troca o modo de voz ativo (sem reiniciar), com os contadores do modem |
| `ysf [link <n\|nome\|host:porta>\|unlink\|find <texto>\|fav [<n>]]` | YSF: refletor, estado da conexão, últimas chamadas e pacotes recebidos/enviados; conectar, desconectar, buscar na lista, favoritos ([Redes](networks.md#ysf-system-fusion)) |
| `dstar [link <refl> <módulo>\|unlink\|find <texto>\|fav [<refl> <módulo>]\|module <A-Z>]` | D-Star: refletor, estado da conexão, contadores e últimas chamadas; conectar (`dstar link XLX123 B`), desconectar, buscar na lista, favoritos, módulo deste hotspot ([Redes](networks.md#d-star)) |
| `m17 [link <refl> <módulo>\|host <refl> <host> [porta] <módulo>\|unlink\|parrot\|find <texto>\|suffix <letra>\|txl <n>]` | M17: refletor, estado da conexão, contadores e últimas chamadas; conectar (`m17 link M17-XOR C`), conectar um refletor que não está na lista, desconectar, teste do papagaio, buscar na lista, sufixo do hotspot, nível de TX ([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [host:porta]\|unlink\|find <texto>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN: talkgroup, estado da conexão, últimas chamadas e pacotes recebidos/enviados; conectar, desconectar, buscar na lista, favoritos, seguir o rádio. `p25 nac <hex>` e `nxdn ran <n>` definem o código de acesso do seu rádio ([Redes](networks.md#p25)) |
| `update [check\|install]` | Atualização online: estado, consulta o GitHub, instala a última versão ([Atualização](update.md)) |
| `txtest` | Transmissão de teste de 2 s (seu ID para o TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Percorre as páginas da tela igual ao knob: girar para a direita, girar para a esquerda, apertar, segurar |
| `screenshot` | A tela em RGB565 base64 (`tools/screenshot.py` gera um PNG) |
| `demo [0-3]` | Mostra uma chamada de exemplo na tela (estações fictícias), para fotos |
| `bootlogo reset` | Remove a sua tela de inicialização e volta à padrão ([Telas](screens.md#tela-de-inicializacao-personalizada)) |
| `calib` | Ajustes de RX e TX e o BER da última chamada do seu rádio ([Calibrate](screens.md#calibrate)) |
| `reboot` | Reinicia |
| `about` | Projeto, autores e licença |

### Chaves para `get` e `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (potência de RF 0–255), `server`, `server2`, `port`,
`password` (somente escrita), `options`, `single` (0/1), `flip` (0/1), `batcal` ([calibração da bateria](power.md)), `lang` (en, es, pt, it, fr, ja, nl, zh), `lat`, `lon`, `location`,
`description`, `url` e `privacy` (0/1: a tela mostra um indicativo, nome de Wi-Fi e endereços de
exemplo, e apenas chamadas do `demo`, até o próximo reinício). Use aspas em valores com espaços:
`set location "My Town"`.

`bmkey` e `tgifkey` são as chaves de API do [gerenciador BrandMeister e TGIF](talkgroups.md#bm-manager):
`set bmkey <chave>` responde só *saved*, `get bmkey` diz *set* ou *not set* e `set bmkey -` apaga.

As configurações de rádio (`rx`, `tx`, `cc`, `power`) valem após o `reboot`; as de rede, após o `reconnect`.

`rxoffset` e `txoffset` (correção de frequência em Hz, de -100000 a 100000) vão para o modem na
hora, entre transmissões, sem reiniciar. `caltx` (0/1, padrão 1): na tela *Calibrar* o ajuste de TX
acompanha o de RX. `rfcmd` (0/1, padrão 0): [comandos remotos pelo seu
rádio](talkgroups.md#remote-commands). `tot` (segundos, 0 a 3600, padrão 180, 0 = desligado): [limite de tempo de
transmissão](talkgroups.md#tot) das chamadas do seu rádio, em todos os modos, aplicado na hora.

## Linhas legíveis por máquina

Linhas que começam com `@` são JSON (`@status {...}`, `@stats {...}`), fáceis de processar em scripts.
`tools/console.py --json stats` mostra apenas essas.

## Capturas de tela

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
