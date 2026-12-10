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
diferente: o ADC e o divisor de tensão têm tolerância, e uma célula cheia cai abaixo de 4,2 V assim
que o hotspot puxa corrente dela. Por isso um aparelho recém-carregado podia mostrar *86 %*.

- **Sozinho:** depois de 3 horas ou mais no USB a carga terminou. Quando você tira o cabo, o hotspot
  espera 2 minutos e usa a tensão em que ela se estabiliza como o 100 % dele. Ele aprende de novo a
  cada carga longa, então acompanha o envelhecimento da célula. O log mostra *[Battery] Full charge learned*.
- **Com multímetro (opcional):** na bateria, meça a célula e digite `set batcal 4.07` (a sua leitura)
  no [console](console.md). Isso corrige o ADC desta placa.
- `get batcal` mostra os dois; `status` → `battery.full_v` é o ponto de 100 % em uso; `set batcal default`
  apaga a calibração.

## Mais bateria

- Tela: menu do knob → *Brightness* (alto, médio, baixo; fica salvo), *Battery saver*, *Screen off* (gire ou aperte o knob para acordar) ou *Screen timeout* (também no painel web).
- Serviços que você não usa (MQTT, DAPNET, Telegram, WireGuard): deixe desligados.
- Potência de RF: o menor valor que alcança o seu rádio é mais que suficiente para um hotspot de bolso.
