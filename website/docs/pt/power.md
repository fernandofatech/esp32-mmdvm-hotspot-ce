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

## Mais bateria

- Tela: menu do knob → *Brightness* (alto, médio, baixo; fica salvo), *Battery saver*, *Screen off* (gire ou aperte o knob para acordar) ou *Screen timeout* (também no painel web).
- Serviços que você não usa (MQTT, DAPNET, Telegram, WireGuard): deixe desligados.
- Potência de RF: o menor valor que alcança o seu rádio é mais que suficiente para um hotspot de bolso.
