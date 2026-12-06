# Diagnóstico

## `diag`: a verificação rápida

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` marca algo que merece atenção. Cada linha:

| Linha | O que observar |
|---|---|
| Wi-Fi | Sinal: melhor que −60 dBm é bom; abaixo de −72 dBm espere falhas no áudio |
| DNS | Se o nome do master é resolvido. Uma falha aqui é problema da sua internet ou do DNS, não da rede |
| Network | Estado do login, e a etapa e a idade da última recusa (veja [Redes](networks.md#login-problems)) |
| Latency | Tempo de ping até o master. Acima de 250 ms a rede está longe ou a internet está ocupada |
| Audio | *Underruns*: o modem ficou sem quadros de voz no meio de uma chamada (áudio picotado). *Dropped*: nossa fila estourou. *Overlapping*: um segundo fluxo chegou enquanto outro tocava e foi ignorado |
| Modem | A versão do firmware MMDVM_HS. "no answer" significa que o hat não está conversando com o ESP32 |
| Memory | Menor quantidade de RAM interna livre desde o boot. Abaixo de 20 KB as coisas começam a falhar |
| Security | Pacotes de endereços diferentes do master foram ignorados |

## `stats`: os contadores

`stats` mostra um JSON com tudo desde o boot:

| Campo | Significado |
|---|---|
| `server`, `master_ip`, `connected_s` | Onde, em qual endereço e há quanto tempo conectado |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | Histórico de login |
| `dns_failures` | Consultas de nome do master que falharam |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | Keep-alive e tempo de ida e volta |
| `rx_packets`, `tx_packets`, `tx_errors` | Pacotes vindos do master e enviados a ele |
| `foreign_packets` | Pacotes de outros endereços (ignorados) |
| `net_calls`, `net_frames` | Chamadas e quadros de voz recebidos da rede |
| `net_queue_drops`, `net_contention` | Quadros perdidos por fila cheia, fluxos sobrepostos ignorados |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | Falhas de áudio no rádio, respostas de status do modem que nunca vieram, tamanho da fila do modem |

## Logs

- Console: `log on` para o log ao vivo, `logs 100` para as últimas linhas.
- Página web: *Serial Monitor*.
- MQTT: cada chamada e evento é publicado quando o MQTT está configurado.

## Como relatar um problema

Anexe à [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) a saída
de `status`, `diag` e `stats`, e `logs 100` do momento em que aconteceu.
Elas não contêm senhas. Remova seus endereços IP se preferir.
