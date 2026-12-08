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

## Teste de jitter da rede

!!! tip "Pedido dos usuários"
    A sua internet é boa o bastante para DMR? O hotspot faz ping no master DMR uma vez por segundo
    durante 30 segundos e responde em palavras simples.

Comece pela página web (**Informações → Status do sistema**, cartão **Diagnóstico**, *Executar teste
de jitter*) ou com `jitter` no console serial: o resultado aparece depois de uns 30 segundos, e
`jitter result` mostra de novo mais tarde.

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| Resultado | Quando |
|---|---|
| Boa para voz | Menos de 2 % perdido, média abaixo de 200 ms e jitter abaixo de 40 ms |
| Pode soar robotizada | Até 10 % perdido, média até 400 ms ou jitter até 100 ms |
| Ruim | Pior que isso, ou nenhuma resposta |

*Jitter* é o quanto o tempo de ida e volta muda de um ping para o seguinte. O hotspot guarda um pouco
de áudio em buffer, então um caminho estável importa mais que um caminho rápido. Rode o teste quando
ninguém estiver falando. Ele precisa de conexão com um master Homebrew (não funciona num relay ESP-NOW).

## Arquivo de suporte

!!! tip "Pedido dos usuários"
    Um arquivo só, com tudo o que é preciso para ajudar você, seguro para compartilhar.

**Informações → Status do sistema → Diagnóstico → Baixar arquivo de suporte** baixa
`support-<indicativo>-<versão>-<data>.txt` com a versão, a placa, o tempo ligado e o motivo do último
reinício, a saída de `status`, `diag` e `stats`, o último teste de jitter, o estado do APRS, todas as
configurações e o log recente. Toda senha, chave e token (Wi-Fi, web, DMR, MQTT, Telegram, DAPNET,
WireGuard, OTA) é trocado por *(set, redacted)*: pelo padrão do nome e por uma lista fixa, então uma
configuração nova também fica coberta. O arquivo ainda tem seu indicativo, ID DMR, nomes das redes
Wi-Fi, localização e endereços IP: leia antes de publicar e remova o que preferir. `support` no
console imprime o mesmo texto.

## Como relatar um problema

Anexe à [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) a saída
de `status`, `diag` e `stats`, e `logs 100` do momento em que aconteceu.
Elas não contêm senhas. Remova seus endereços IP se preferir.
O jeito mais fácil: anexe o [arquivo de suporte](diagnostics.md) descrito acima, ele tem tudo isso.
