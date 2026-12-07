# Histórico de alterações

Os números de versão seguem a data do firmware original (`YYYYMMDD`); as versões desta edição são
marcadas como `vYYYY.MM.DD` no GitHub.

## Community Edition, v2026.12.07.3 (dezembro de 2026): primeira versão oficial

- **Novo, a pedido dos usuários:** sua própria tela de inicialização pela interface web (*Configurações → Configurações de hardware → Tela de inicialização*): uma imagem ou seu indicativo, com prévia ao vivo; a versão e os créditos ficam embaixo. Veja [Telas](screens.md).
- O idioma da tela segue o idioma do navegador usado na primeira configuração, até você escolher um no botão giratório ou no console.
- **Novo, a pedido dos usuários:** *Menu → Talkgroups* chega a qualquer talkgroup: seus favoritos, todos os talkgroups da BrandMeister por região (a lista oficial, baixada pelo hotspot) ou digite um número na tela. Veja [Talkgroups](talkgroups.md).
- **Novo, a pedido dos usuários:** modo de chamada privada. Digite um indicativo ou DMR ID na tela (buscado no radioid.net) e o que você falar no rádio vai para essa estação como chamada privada, até cancelar ou depois de 10 minutos sem chamada. Também `private <indicativo>` no console serial. Ainda não testado no ar.
- A versão ficou fácil de achar, para relatar bugs: em letra grande ao ligar, no rodapé dos menus, em *Menu → Créditos*, no rodapé da página web e com o comando `version` do console.
- **Correção:** a tela podia ficar preta ao acaso enquanto o hotspot continuava funcionando. Agora o hotspot renova o painel a cada poucos segundos e depois de cada chamada, e o primeiro giro do knob depois de um minuto parado reinicia o painel.
- *Menu → Créditos*: quem fez o firmware e a homenagem ao Gustavo, [PU4BLA](in-memory.md).

## Community Edition, v2026.12.07.2 (dezembro de 2026)

- **Novo, a pedido dos usuários:** a tela em seis idiomas. *Menu → Language* troca entre inglês, espanhol, português, italiano, francês e japonês (letras com acento e caracteres japoneses desenhados na tela) e guarda a escolha; também `set lang` no console serial. Como funciona: [Telas](screens.md).
- O modem responde depois de qualquer reinício: o hotspot agora reinicia o modem pelo pino RESET em todo boot. Antes, reiniciar só o ESP32 (atualização, reinício pelo knob) podia deixar o modem mudo até desligar e ligar.
- **Novo, a pedido dos usuários:** a página [Monte o seu](hardware.md), com como o hotspot funciona, o diagrama de ligação e a lista de compras.

## Community Edition, v2026.12.07.1 (dezembro de 2026)

- **Novo, conforme a solicitação dos usuários:** conectar numa rede Wi-Fi nova só com o knob.
  *Wi-Fi networks → Search for networks...* lista as redes ao alcance; aperte uma, digite a senha no
  teclado da tela e o hotspot conecta e salva num slot livre. Senha errada traz o teclado de volta
  com o que você digitou. Como funciona: [Telas](screens.md).
- A tela acende no primeiro liga: depois de ligar a frio, o painel às vezes perdia a configuração e
  ficava escuro até desligar e ligar o hotspot de novo. Agora o painel é configurado de novo alguns
  segundos depois de ligar, no primeiro giro ou aperto do knob e sempre que a tela acorda.

## Community Edition, v2026.12.06.9 (dezembro de 2026)

- Girar o knob funciona em todos os hotspots: o perfil da placa não tinha os pinos do knob, então ao salvar os ajustes ficava "nenhum" e o knob só clicava. Os pinos da placa comercial (A = GPIO 2, B = GPIO 1) agora são o padrão, e os hotspots que salvaram "nenhum" são corrigidos no boot.

## Community Edition, v2026.12.06.8 (dezembro de 2026)

- Áudio limpo no rádio: o modem transmitia com quase o dobro do desvio normal (nível de TX 255 em vez de 128), então os rádios decodificavam mal o hotspot, com áudio picotado e sem mostrar quem fala. Agora vale o nível de TX dos ajustes do modem (128 por padrão, igual ao firmware de fábrica).

## Community Edition, v2026.12.06.7 (dezembro de 2026)

- De novo em dia com o firmware original: o novo assistente de configuração (indicativo, busca do DMR ID, local e fuso horário numa página só), uma lista de fusos nos ajustes de hora com horário de verão automático, a página de chamadas recentes com linhas maiores e o nome de quem fala, e a correção das listas de chamadas com caracteres de controle.
- Os textos do assistente de configuração estão traduzidos nas seis línguas.

## Community Edition, v2026.12.06.6 (dezembro de 2026)

- O brilho escolhido no painel web também fica salvo (antes só pelo knob).
- Nova página [Vídeos](videos.md): novidades e um vídeo curto por função.
- Todos os vídeos (novidades, tutorial completo e os oito clipes) agora são narrados em inglês, espanhol, português, italiano, francês e japonês, com legendas na mesma língua. O README mostra as telas e o painel web.

## Community Edition, v2026.12.06.5 (dezembro de 2026)

- O hotspot não trava mais quando fica ligado num computador sem terminal aberto (ele saía da rede e do BrandMeister até alguém abrir a porta serial). O log na porta USB agora pula linhas em vez de esperar.
- Página web de firmware: o estado da atualização também é traduzido.

## Community Edition, v2026.12.06.4 (dezembro de 2026)

**Correção**

- *No modem* desde a atualização do knob (v2026.12.06.2 e v2026.12.06.3): a correção da tela
  escura impedia a linha de despertar do modem de subir, então o lado do rádio não funcionava.
  Atualize para esta versão.
- A página de atualização não corta mais a nota sobre o outro slot.

## Community Edition, v2026.12.06.3 (dezembro de 2026)

**Tela (menu do knob)**

- *Link TG n (callsign)*: enquanto uma estação fala em um talkgroup ao qual você não está
  conectado, um aperto conecta.
- *Wi-Fi networks*: sinal de cada rede salva, aperte para trocar.
- *Today*: chamadas, tempo no ar, chamada mais longa e talkgroups mais movimentados desde a
  meia-noite.
- *Radio setup*: frequência, color code, time slot e ID em letras grandes.
- *Firmware update*: consulta a última versão e instala.
- O brilho fica salvo; *Battery saver* escurece a tela na bateria.

**Atualização**

- Atualização online pelo próprio hotspot (knob, página web *Firmware*, `update` no console), com
  verificação da placa e progresso na tela. Cada build leva a sua versão.

**Bateria**

- Estimativa do tempo restante na bateria; avisos em 15 % e 5 % (tela, log, MQTT).

**Interface web**

- Em inglês, espanhol, português, italiano, francês e japonês: seletor no canto superior direito,
  ou o idioma do navegador.

**Configuração**

- Improv Wi-Fi pelo USB: o instalador online pede o Wi-Fi logo depois de gravar.

**Console**

- `today`, `update [check|install]`, `wifi use <slot>`; a lista de Wi-Fi fica oculta no modo
  privacidade.

## Community Edition, atualização do knob (dezembro de 2026)

**Tela**

- Tudo funciona só com o knob (o hotspot de bolso não tem outro botão): girar muda de
  página, apertar abre o menu, segurar volta.
- Menu: Talkgroups, Disconnect TG, Web page QR code, Brightness, Screen off, Screen timeout,
  Rotate screen, Send CW ID, Restart. Ele rola e lembra o último item.
- QR code com o endereço do painel web: sem digitar o IP no celular.
- As bolinhas na parte de baixo mostram em que página você está.
- Correção: a tela ficava escura depois de uma partida a frio até o próximo ciclo de energia (o pino
  de alimentação do display ficava flutuando até a serial de despertar do modem começar).
- Painel web: a tela ao vivo ganha um botão *hold* (voltar); console `screen hold`.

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
