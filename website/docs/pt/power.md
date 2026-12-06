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

## Mais bateria

- Tela: menu do knob → *Brightness* (alto, médio, baixo), *Screen off* (gire ou aperte o knob para acordar) ou *Screen timeout* (também no painel web).
- Serviços que você não usa (MQTT, DAPNET, Telegram, WireGuard): deixe desligados.
- Potência de RF: o menor valor que alcança o seu rádio é mais que suficiente para um hotspot de bolso.
