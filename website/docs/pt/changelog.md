# Histórico de alterações

Os números de versão seguem a data do firmware original (`YYYYMMDD`); as versões desta edição são
marcadas como `vYYYY.MM.DD` no GitHub.

## Community Edition, primeira versão (dezembro de 2026)

Baseada no firmware original `20261206_ESP32_BETA`.

**Redes**

- Todas as redes Homebrew: BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX,
  com porta e senha pública por rede.
- Opções RPTO, master de reserva, endereço do master resolvido uma vez por login (sem consulta DNS
  a cada pacote de voz), pacotes de outros endereços ignorados.
- Recusas de login explicadas por etapa; tempo de ida e volta do ping.

**Talkgroups**

- Conectar e desconectar talkgroups pelo próprio hotspot (tela, web, console).
- Favoritos, tela TALKGROUPS, catálogo da BrandMeister por país.
- Um talkgroup de cada vez.

**Áudio**

- Áudio da rede no ritmo da fila do modem (GET_STATUS), um fluxo de rede de cada vez.

**Sistema**

- Console serial com `status`, `diag`, `stats`, Wi-Fi e configurações.
- Perfis de energia.
- SQLite apenas nas placas com cartão SD (−390 KB na placa TFT).
- A senha da rede guardada não é mais enviada ao navegador.
- As configurações de hora da página web passam a ser usadas pelo NTP.

**Ferramentas e projeto**

- Gravação no app1 e troca de slots de boot, capturas de tela por USB, testes no computador, CI, este site.
