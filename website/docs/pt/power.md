# Energia e bateria

O hotspot dura bastante na bateria quando não está trabalhando pesado. Três perfis:

| Perfil | CPU | Wi-Fi | Use quando |
|---|---|---|---|
| `performance` | 240 MHz sempre | nunca dorme | Ligado na tomada, menor latência |
| `balanced` (padrão) | 240 MHz quando ocupado, 80 MHz em repouso | repouso leve do modem | Uso do dia a dia |
| `saver` | igual ao balanced | repouso profundo quando parado | Dias longos na bateria. Os primeiros pacotes de uma chamada podem chegar atrasados: nos nossos testes o áudio da rede teve mais falhas |

*Ocupado* significa uma chamada no rádio ou vinda da rede, alguém usando a página web ou o console,
ou uma atualização. Depois de 20 segundos sem nada disso, o hotspot fica em *repouso*.

Mude com `power saver` no console. O `status` mostra o perfil, o clock da CPU e se o hotspot
está em repouso.

## Bateria

A página *System* mostra a tensão, a carga e, depois de cerca de 10 minutos na bateria, uma
estimativa do tempo restante (*~3h20 left*). O console também tem: `status` → `battery.remaining_min`.

- **Battery saver** (menu do knob, ligado por padrão): na bateria, o brilho *alto* vira *médio*;
  ele volta a alto quando você liga o cabo.
- **Avisos** em 15 % e 5 %: uma mensagem na tela, uma linha no log e, com o MQTT ligado, um
  evento.

### Calibração

A carga é calculada pela tensão da célula, e cada aparelho lê essa tensão de um jeito um pouco
diferente: o ADC do ESP32 e o divisor de tensão têm tolerância. Um aparelho recém-carregado podia
mostrar *86 %*. Por isso cada aparelho guarda um fator de correção, e há três jeitos de obtê-lo:

- **Sozinho:** depois de 3 horas ou mais no USB a carga terminou. Quando você tira o cabo, o hotspot
  espera 2 minutos, tira a média de um minuto de leituras e usa como cheio. Ele faz isso a cada carga
  longa e tira a média com o valor anterior, então acompanha o envelhecimento da célula.
- **Bateria cheia:** para fazer agora, carregue até o fim, tire o USB e escolha *Bateria cheia
  (calibrar)* no menu do knob, o botão na página *System* da web ou `set batcal full` no
  [console](console.md). Leva uns 3 minutos; deixe o USB fora.
- **Com multímetro (o mais exato):** na bateria, meça a célula e digite `set batcal 4.07` (a sua
  leitura) no console. A calibração automática nunca passa por cima dela.

As leituras feitas enquanto o hotspot transmite ficam de fora: a tensão cai com a corrente maior, e a
carga caía alguns % a cada chamada. `get batcal`, a página *System* e `status` → `battery.cal` /
`battery.cal_src` mostram o fator e de onde ele veio. `set batcal default` (ou *Reset to default* na
página web) volta a não corrigir nada. O fator fica junto dos ajustes de hardware (NVS `hwcal`, o
mesmo do firmware original), então o reset de fábrica não apaga.

### Bateria vazia

Quando a célula fica em 3,30 V (0 %) por 20 segundos na bateria, o hotspot mostra "Vazia, desligando", registra no log, manda `battery_shutdown` pelo MQTT e entra em sono profundo, com o modem segurado em reset. Ir até a bateria morrer só acabaria numa sequência de reinícios. Para voltar, ligue o USB e aperte qualquer um dos botões.

Sem bateria (placa sozinha no USB), o hotspot mostra **USB** e não dá avisos de bateria. Numa porta de computador, o USB é detectado pela própria porta, então uma célula cheia no computador sempre mostra USB. No carregador de parede, quem decide continua sendo a tensão.

## Mais bateria

- Tela: menu do knob → *Brightness* (alto, médio, baixo; fica salvo), *Battery saver*, *Screen off* (gire ou aperte o knob para acordar) ou *Screen timeout* (também no painel web).
- Serviços que você não usa (MQTT, DAPNET, Telegram, WireGuard): deixe desligados.
- Potência de RF: o menor valor que alcança o seu rádio é mais que suficiente para um hotspot de bolso.
