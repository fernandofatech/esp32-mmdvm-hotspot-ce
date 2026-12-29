# Histórico de alterações

Os números de versão seguem a data do firmware original (`YYYYMMDD`); as versões desta edição são
marcadas como `vYYYY.MM.DD` no GitHub.

## Community Edition, v2026.12.29.1 (dezembro de 2026): chinês nítido, fila do pager mais justa, mais memória livre

- **Novo:** o chinês simplificado na tela usa uma fonte 12×12, bem mais fácil de ler (pedido em [#75](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/75)). Mais textos revisados por [@snjesus](https://github.com/snjesus).
- **Novo:** as mensagens de pager que você envia passam na frente das do DAPNET, e uma hora nova do DAPNET substitui a antiga que ainda espera. Do firmware original, por PD2EMC.
- **Melhorado:** relógio, LED, DAPNET, Telegram e busca do mesh usam a memória extra (PSRAM), o que deixa mais memória interna para o Wi-Fi e as páginas web. A tarefa do LED estava quase sem memória. Por PD2EMC.
- **Melhorado:** com dois coordenadores de mesh por perto, o hotspot fica com um só e troca apenas quando ele some. Por PD2EMC.
- **Alterado:** DMR > C4FM preenche os campos do rádio que um Yaesu espera, como faz o YSF2DMR. Voltado ao indicativo no visor do rádio ([#76](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/76)); ainda não confirmado em um Yaesu.

## Community Edition, v2026.12.28.3 (dezembro de 2026): o botão gira com qualquer predefinição

- **Corrigido:** no hotspot de bolso T-Display-S3, escolher *LilyGO T-Display-S3 + JumboSPOT* na configuração desligava o botão giratório: ele clicava mas não girava, e a página *Hardware* mostrava *Rotary encoder: none*. Volta a funcionar com a atualização, sem configurar nada. Relatado por llbxl.

## Community Edition, v2026.12.28.2 (dezembro de 2026): tudo em chinês

- **Novo:** a tela fala chinês simplificado (menu, **Idioma**, ou `set lang zh` no console). As páginas web já tinham desde a versão anterior.
- **Novo:** este site e o manual inteiro em chinês simplificado. A página inicial abre no idioma do seu navegador na primeira visita; em inglês quando não temos o seu.

## Community Edition, v2026.12.28.1 (dezembro de 2026): fim dos reinícios em sequência, páginas em chinês

- **Novo:** páginas web em chinês simplificado: escolha **ZH** no menu de idioma. Tradução de BD4TWO.
- **Corrigido:** o hotspot podia reiniciar, às vezes a cada boot, quando a rede subia ou mudava no meio da busca de um nome. Relatado por M7GLB.
- **Corrigido:** depois de se desligar com a bateria vazia, um hotspot com tela podia acordar apagado e sem modem até cortar a energia. Por PD2EMC.
- **Corrigido:** em listas com mais de 200 itens o botão pulava dez linhas por clique. Um clique volta a ser uma linha; gire rápido para pular dez. Por PD2EMC.
- **Corrigido:** Manitoba, Alberta e Colúmbia Britânica não mudam mais o relógio. **Se você mora lá, escolha de novo o fuso na página Network.** Por PD2EMC.

## Community Edition, v2026.12.27.2 (dezembro de 2026): correções no pager, página web não trava mais no USB

- **Corrigido:** a página web podia travar ao enviar uma mensagem de pager (POCSAG) com o hotspot ligado no USB de um computador e nada lendo a porta.
- **Corrigido:** mensagens longas chegavam cortadas. Agora a mensagem usa quantos blocos precisar, até 80 caracteres; antes, em alguns números de pager cabiam só 2.
- **Corrigido:** mensagens numéricas podiam mostrar zeros a mais no fim. Também dá para enviar `U`, `*`, `(` e `)`.
- **Corrigido:** o número do pager (RIC) vai de 1 a 2097151, e a página agora avisa. Ela sugeria o DMR ID de 7 dígitos, número que nenhum pager pode ter. **Se você usava o DMR ID, coloque o número configurado no seu pager.**
- **Corrigido:** depois de uma mensagem, o modo ativo recebe de volta os próprios níveis e tempo de espera. Eles ficavam no padrão até a próxima troca de modo.
- **Corrigido:** a mensagem espera a chamada acabar em todos os modos: 3 s depois de uma chamada da rede, 10 s depois do seu rádio. Em talkgroup que nunca para, ela sai na primeira pausa curta depois de 60 s. Ideia de PD2EMC.
- **Corrigido:** o DAPNET percebe uma conexão que morreu em silêncio e conecta de novo, e uma quebra de linha na mensagem não estraga mais a lista.
- **Corrigido:** com a rede de configuração ligada, um endereço inexistente aberto pela rede de casa era mandado para 192.168.4.1.
- **Alterado:** UniversalMesh atualizado para a versão do firmware original. Funciona com hotspots na versão anterior.

## Community Edition, v2026.12.27.1 (dezembro de 2026): modem ao ligar, talkgroups estáticos em simplex

- **Corrigido:** na placa comercial com TFT de 1,9" a tela podia mostrar SEM MODEM ao ligar. O GPIO 15 serve ao mesmo tempo para acordar o modem e alimentar a tela, e ficava solto durante o reset do modem. Agora as linhas sobem antes do reset, a configuração só é enviada depois que o modem responde (no máximo 12 s) e um modem ainda mudo após 4 s recebe um segundo reset. Enquanto isso a tela mostra INICIANDO. Achado e corrigido por PD2EMC.
- **Corrigido:** talkgroups estáticos em hotspot simplex no BrandMeister. Eles só passam tráfego no slot 0, então a página DMR oferece o **TS0** primeiro e marca um estático no TS1/TS2 como não usado, e o menu do botão usa o TS0. Se o seu está no TS2, remova e adicione no TS0. Achado por PD2EMC.
- **Corrigido:** as listas (refletores, talkgroups, servidores) podiam ser baixadas no meio de uma chamada, em vez de esperar o rádio ficar livre, por um erro de contagem de tempo.
- **Corrigido:** a tarefa do UniversalMesh tem o dobro de memória (8 KB), depois de um travamento visto no firmware original, e espera até 20 s pelo Wi-Fi. De PD2EMC.

## Community Edition, v2026.12.22.2 (dezembro de 2026): modem achado no boot com bateria

- **Corrigido:** em hotspot ligado na bateria o modem às vezes não era reconhecido no boot (versão "Unknown"), principalmente quando o Wi-Fi conectava na hora. As cinco perguntas de versão ao modem nunca rodavam por um erro de condição, e a detecção dependia de uma tentativa só. Agora elas rodam, o Wi-Fi só liga depois que o modem termina de iniciar (cerca de 4 s, no máximo 10 s) e um modem que responde sem dar a versão é iniciado de novo algumas vezes. Conforme a solicitação dos usuários (#63).

## Community Edition, v2026.12.22.1 (dezembro de 2026): pager chinês no POCSAG

- **Novo:** opção **Codificação de pager chinês (YD/T 1053)** no cartão de configuração do POCSAG, desligada por padrão. Ligada, toda página alfanumérica que o hotspot transmite (DAPNET, mensagem de teste, `/api/send-pocsag`) sai no padrão dos pagers chineses: trechos em ASCII com SI (0x0F) na frente, trechos em chinês com SO (0x0E) e GB2312 sem o bit alto, e `?` para o que o GB2312 não tem. Mensagem já codificada (começando com 0x0E ou 0x0F) vai sem mudança. Pedido e validado no pager por BD4TWO (#60).

## Community Edition, v2026.12.20.1 (dezembro de 2026): som no player, ouvir no VLC, o setup escolhe o modo

- **Novo:** o player web tem o menu **Som**: *Plano*, *Voz de rádio* (300 a 3000 Hz, menos zumbido e chiado), *Clara* (um pouco mais de presença, boa com fone) e *Personalizado*, quatro controles de ±12 dB (Graves, Médios, Presença, Agudos) guardados no navegador. Embaixo de quem fala, uma **cascata** de 0 a 4 kHz mostra o que você ouve; clique para barras ou desligar. Quem fala aparece como "tocando agora" na tela de bloqueio, nas notificações e no painel do carro ou do fone. De PD2EMC, trazido do firmware original.
- **Novo:** **ouvir no VLC** com `tools/hotspot-listen` (Node.js 18 ou mais novo, nada para instalar): toca o hotspot como stream WAV em `http://localhost:8000/`, com quem fala no título. Nesta edição ele entra com o login web e o navegador continua logado. De PD2EMC.
- **Novo:** o setup pergunta **o seu rádio** (DMR, Yaesu C4FM, NXDN, P25, D-Star, M17) e **onde você quer falar** (talkgroups DMR ou um refletor) e deixa isso como modo ativo, modos cruzados incluídos; pares que precisam de vocoder ficam cinza. Antes o setup sempre deixava DMR no BrandMeister. A BrandMeister Edition continua só DMR. De PD2EMC.
- **Melhorado:** o cartão **Modos** da página inicial mostra o modo ativo com o estado no topo e os outros modos como botões agrupados por rádio; a lista Modo ativo é agrupada do mesmo jeito. De PD2EMC.
- **Melhorado:** um pacote DMR perdido na rede vira uma pausa curta no player web, como no rádio, em vez de um salto. De PD2EMC.
- **Mudou:** o UniversalMesh de PD8JO agora é a **v2.0.0-beta.5**, baixada na compilação no lugar da cópia antiga v1. O mesh usa a PSRAM e o hotspot se registra com o indicativo. v1 e v2 não conversam na mesma malha: atualize todos os hotspots e receptores de um relay. Port do upstream (PD2EMC).

## Community Edition, v2026.12.18.2 (dezembro de 2026): mais três modos cruzados, falar pelo player

- **Novo:** falar pelo player web no **M17**. Ligado a um refletor, o player mostra *Segure para falar*: o navegador grava o microfone, codifica em Codec 2 e o hotspot manda ao refletor como chamada do seu indicativo, só pela rede (nada em RF). Segure o botão, toque para começar e parar, use a barra de espaço ou o botão play/pause do fone. O navegador só abre o microfone em página segura, então use HTTPS (um proxy reverso) ou libere o endereço no Chrome. O hotspot não pareia fone Bluetooth sozinho (o ESP32-S3 não tem Bluetooth clássico); pareie com o celular. DMR espera a permissão do codificador. Ver [Modos de voz](voice-modes.md#talk).
- **Corrigido:** nas placas sem OLED (T-Display-S3 e as outras TFT) o reinício depois de atualizar o firmware pela página web dava pane antes (motivo panic, core dump). O firmware novo já estava gravado; agora o reinício é limpo. Enviado também ao firmware original.
- **Novo:** três modos cruzados de PD2EMC, trazidos do firmware original: **DMR para YSF** (rádio DMR num refletor YSF), **NXDN para DMR** (rádio NXDN num talkgroup DMR) e **DMR para NXDN** (rádio DMR num refletor NXDN). Como o C4FM para DMR, movem os bits de voz AMBE+2 sem vocoder. A memória deles vem da PSRAM quando o modo começa pela primeira vez. Não estão na BrandMeister Edition; ainda não testados no ar nesta edição. Veja [Modo cruzado](crossmode.md).
- **Novo:** o menu web tem o submenu **Modos cruzados** com os quatro modos cruzados (o C4FM para DMR saiu de *Modos* e foi para lá). O painel, a tela e o console conhecem os modos novos; a lista de modos da tela rola quando é maior que a tela. Port do upstream (PD2EMC).
- **Melhorado:** a página C4FM para DMR mostra *Standby* com o modo desligado, o que está acontecendo agora e a lista inteira de talkgroups do BrandMeister com o botão *Usar*. Os buffers dela também ficam na PSRAM agora, e o player web ouve os dois sentidos. Port do upstream (PD2EMC).
- **Melhorado:** numa frequência movimentada as listas de refletores podiam ficar em "Carregando..." por minutos, porque o download esperava 5 s de rádio quieto. Nas placas com PSRAM um download que esperou 60 s agora roda durante a chamada (a memória continua sendo conferida). Ideia do upstream (PD2EMC).
- **Melhorado:** as rotas do servidor web ficam na PSRAM, o que deixa mais memória interna para o Wi-Fi e o áudio da rede. Port do upstream (PD2EMC).

## Community Edition, v2026.12.18.1 (dezembro de 2026): DMR, YSF DN e NXDN no player do navegador

- **Novo:** o player do navegador agora toca também **DMR**, **YSF no modo normal (DN)** e **NXDN**, ou seja, os sete modos de voz do hotspot dão para ouvir no navegador. O DMR funciona vindo do seu rádio e da rede; chamadas criptografadas ficam de fora. A voz do YSF DN e do NXDN é reempacotada como quadros DMR no próprio hotspot (com o código de C4FM para DMR e de NXDN desta edição), então um decodificador só toca os três. Feito pelo PD2EMC, trazido do firmware original.
- **Novo:** o decodificador AMBE+2 é o **dmr-vocoder** do Junqiang Shi VA3BPF (OpenDMR), usado com a permissão por escrito dele para o radioamadorismo, que vale também para esta Community Edition. Uso comercial dessa parte, inclusive hardware vendido com este firmware gravado, precisa de permissão separada dele; não há direito de patente (AMBE+2 é tecnologia da DVSI). Obrigado, Junqiang! Detalhes na página Licença e no THIRD_PARTY_NOTICES.md.
- **Melhorado:** um navegador ou hotspot que ainda tenha um decodificador antigo (o cache do GitHub pode entregar o arquivo velho por horas depois de uma versão) pula esse arquivo e troca a cópia do hotspot pela completa. O decodificador agora tem uns 200 KB. Port do upstream (PD2EMC).

## Community Edition, v2026.12.16.1 (dezembro de 2026): player no navegador, chamadas P25/NXDN inteiras e link da Hoseline

- **Novo:** player no navegador. O botão 🔊 na barra de cima abre uma janelinha que toca a chamada que está passando pelo hotspot, direto no navegador: **M17**, **P25**, **D-Star** e **YSF no modo largo (VW)**. O hotspot só entrega a voz codificada; quem decodifica é o navegador (WebAssembly), com cerca de meio segundo de atraso. O volume automático deixa estações baixas e altas no mesmo nível. O decodificador (uns 170 KB) fica guardado no hotspot depois do primeiro uso; até lá ele vem do GitHub. DMR e YSF DN (AMBE+2) ainda não têm som. Feito pelo PD2EMC, trazido do firmware original.
- **Corrigido:** chamadas P25 e NXDN vindas de refletor chegavam picotadas. O vigia da rede comparava um horário mais antigo com o do pacote recém-lido, a conta dava a volta e a chamada "expirava" depois de quase todo pacote. O mesmo padrão estava no C4FM para DMR e também foi corrigido. As chamadas do rádio, em todos os modos, também não expiram mais por engano. Achado e corrigido pelo PD2EMC.
- **Corrigido:** escolher uma rede salva na tela com o hotspot em modo de configuração podia reiniciá-lo (a busca de redes da tela e a conexão usavam o Wi-Fi ao mesmo tempo). Port do upstream (PD2EMC).
- **Novo:** a página Live mostra **Ouvir na Hoseline** durante uma chamada de grupo no BrandMeister (TG 91 para cima): abre a Hoseline do BrandMeister naquele talkgroup. Ideia do PD2EMC.
- **Melhorado:** a página inicial e a aba do navegador mostram qual hotspot é: indicativo, ESSID e localização (por exemplo `PU2TQF (02) - Shack`), em vez do nome de rede, que era igual em todo hotspot. Port do upstream (PD2EMC).

## Community Edition, v2026.12.13.3 (dezembro de 2026): nomes dos talkgroups, formatação do SD e sem reinício ao reconectar

- **Corrigido:** o hotspot podia reiniciar (motivo "panic") ao reconectar na rede DMR, quando o acerto do relógio estava procurando o servidor dele no mesmo instante. A busca de nomes do Arduino limpava o cache de DNS a partir da tarefa do DMR sem a trava da pilha de rede; agora o firmware resolve nomes de um jeito seguro em qualquer tarefa. Achado num core dump do hotspot CE.
- **Corrigido:** o fim de uma chamada da rede podia ser cortado, porque o TX STOP chegava ao modem com voz ainda na fila. Agora ele espera o modem tocar a fila toda (no máximo 5 s). O reinício do modem travado também funciona quando o modem não aceita nada logo no começo da chamada. Port do upstream (PD2EMC).
- **Novo:** a lista de chamadas da página inicial mostra o nome do talkgroup no BrandMeister ao lado do número (nome completo ao passar o mouse). Port do upstream (PD2EMC).
- **Novo:** o indicativo no quadro NO AR e na lista de chamadas abre a página dele no QRZ.com. Port do upstream (PD2EMC).
- **Novo:** System > SD Card formata o cartão em FAT32, inclusive um cartão que o hotspot não consegue ler (cartão de Raspberry Pi ou exFAT). É preciso digitar FORMAT para confirmar, e tudo no cartão é apagado. Port do upstream (PD2EMC).

## Community Edition, v2026.12.12.1 (dezembro de 2026): firme por horas em talkgroups movimentados

- **Corrigido:** depois de muito tráfego seguido, o modem podia continuar "transmitindo" sem áudio e sem nome até uma troca de modo. Agora, como no MMDVMHost, o modem volta ao repouso entre as chamadas (3 s depois de uma chamada da rede, 10 s depois de uma do seu rádio), e o chip de rádio é configurado de novo a cada chamada. Se mesmo assim ele parar de aceitar áudio, o hotspot percebe em 3 s e reinicia o modem sozinho (`[MODEM] TX stalled` no log). Relatado pelo PD2EMC.
- **Melhorado:** 2000 chamadores guardados (eram 100), na PSRAM em vez da memória interna que o Wi-Fi usa. Num talkgroup movimentado, quem fala sempre é consultado uma vez só, e não de novo no meio da chamada. Port do upstream (PD2EMC).
- **Melhorado:** os downloads das listas de servidores esperam o rádio ficar 5 s quieto e haver memória livre, para nunca tirar a memória do áudio da rede. Port do upstream (PD2EMC).
- **Corrigido:** o ping anônimo nunca saía na T-Display-S3: ele esperava 24 KB de memória interna livre, mais do que essa placa tem em uso normal. Agora segue a mesma regra dos downloads.
- **Novo:** quando a rede DMR para de responder e o Wi-Fi ainda diz conectado, o hotspot testa o roteador. Sem resposta, o Wi-Fi reconecta; depois de duas tentativas sem resultado, o hotspot reinicia (nunca nos primeiros 10 minutos, e só se a rede funcionou desde que ligou, para uma queda da internet não virar reinícios). Port do upstream (PD2EMC).
- **Corrigido (CE Lite, CE Max):** cada gravação pela USB apagava parte das configurações salvas, porque o seletor de boot era escrito em cima delas. O `tools/slot.py` agora lê do próprio aparelho onde ele fica. Relatado pelo PD2EMC.
- **Corrigido:** o contador de esvaziamentos da fila do modem (`stats`) somava um por chamada depois do último quadro; agora conta só falhas reais no áudio.

## Community Edition, v2026.12.11.16 (dezembro de 2026): lista de servidores DMR sempre atualizada

- **Novo:** a lista de servidores da página DMR agora vem do `DMR_Hosts.txt` do pistar.uk, com uns 340 servidores: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ e outros Homebrew, agrupados por rede. Ela fica guardada no aparelho e se renova sozinha a cada 7 dias, então servidor novo aparece sem precisar de firmware novo. Sem internet, vale a lista embutida de 58 servidores. O assistente de primeira configuração mostra só BrandMeister e TGIF. Port do upstream (PD2EMC).

## Community Edition, v2026.12.11.15 (dezembro de 2026): CE reconhecível no BrandMeister

- **Novo:** na lista de aparelhos do BrandMeister a coluna *Hardware* mostra `ESP32_Hotspot_CE (MMDVM)`, e a CE fica separada do firmware original na lista.

## Community Edition, v2026.12.11.14 (dezembro de 2026): versão real no BrandMeister

- **Corrigido:** a lista de aparelhos do BrandMeister (coluna *Firmware*) mostrava `20261206_ESP32_BETA` em todo hotspot da CE, uma constante que veio do upstream. Agora mostra a versão instalada, por exemplo `20261211_ESP32_CE_13` (BrandMeister Edition: `_CE_BM_`), e dá para ver quem já atualizou. A versão precisa começar pela data, senão o BrandMeister recusa a configuração.

## Community Edition, v2026.12.11.13 (dezembro de 2026): coluna de perda de pacotes

- **Novo:** coluna *Perda* na lista de chamadas para as chamadas da rede: quantos pacotes de voz não chegaram, como o MMDVMHost, também no log ao fim da chamada. O BER das chamadas do rádio agora é medido pelos erros AMBE de cada burst, igual ao da rede e ao que vai para a rede. Port do upstream (PD2EMC).

## Community Edition, v2026.12.11.12 (dezembro de 2026): modem estável em chamadas longas, só o meu ID e BER

- **Corrigido:** o modem MMDVM_HS sai do modo DMR se passar 2 s sem receber GET_STATUS. A CE só perguntava durante o áudio da rede, então chamadas longas do rádio e o tempo parado caíam no watchdog: LED DMR piscando e quadros perdidos no meio da chamada. Agora o hotspot pergunta a cada 250 ms, como o MMDVMHost. Port do upstream (PD2EMC), relatado por BI7JTA.
- **Corrigido:** as versões v2026.12.11.10 e v2026.12.11.11 não apareciam em *Atualizar firmware*. A lista de versões era montada com as 12 primeiras do GitHub, que ordena as tags como texto, e a .9 vinha antes da .10. Agora a lista é ordenada pela data de publicação.
- **Novo:** *Só o meu ID DMR (self only)* na página DMR (ou `set self 1` no console), como o SelfOnly do MMDVMHost: só chamadas do seu próprio ID vão do rádio para a rede, os outros rádios ficam locais e aparecem como recusados. Vem desligado. Port do upstream (PD2EMC).
- **Novo:** o BER da sua voz vai para a rede (byte 53 do DMRD, erros de bit do AMBE de cada burst, como o MMDVMHost), e as chamadas da rede também mostram BER na lista de chamadas e no log. Port do upstream (PD2EMC), que usa o layout AMBE da CE.

## Community Edition, v2026.12.11.11 (dezembro de 2026): trocar de rede pela web aplica na hora

- **Corrigido:** salvar a rede DMR na página web só gravava a configuração, e a reconexão seguinte voltava para o servidor antigo. Quem trocava BrandMeister por TGIF continuava na BrandMeister. Agora salvar desconecta do servidor antigo e entra no novo na hora, sem reiniciar. O mesmo vale para `reconnect` no console.
- **Melhorado:** quando a rede recusa a senha do hotspot, a tela mostra *SENHA ERRADA* em vermelho em vez de ficar em *conectando*. O caso mais comum é usar a senha da BrandMeister no TGIF: cada rede tem a sua.

## Community Edition, v2026.12.11.10 (dezembro de 2026): áudio da rede sem cortes e Talker Alias

- **Corrigido:** em chamadas da rede, o áudio podia cortar e voltar com a chamada ainda aberta no rádio. O modem desliga o transmissor quando a fila esvazia, então um pacote atrasado derrubava a portadora. Agora, como no MMDVMHost, toda chamada começa com 360 ms de folga, pacotes perdidos viram silêncio e uma pausa sem pacote mantém o transmissor por até 1,4 s. Port do upstream (PD2EMC).
- **Novo:** *Enviar nome como Talker Alias* (modo DMR, card dos talkgroups, ou `set ta 1` no console) manda o indicativo e o nome de quem fala para rádios que mostram Talker Alias, como o AnyTone. Vem desligado, como no MMDVMHost, e para sozinho quando quem fala já manda o próprio alias. Port do upstream (PD2EMC).
- Na BrandMeister, o hotspot aparece como *ESP32_Hotspot (MMDVM)* na coluna Hardware. Port do upstream (PD2EMC).
- **Melhorado:** o card *Perfis* mostra a rede que vai ser salva e explica que o nome não escolhe a rede. Se o nome fala de outra rede (por exemplo "TGIF" com a BrandMeister em uso), ele avisa antes de salvar. Era o motivo de perfis que "não trocavam".

## Community Edition, v2026.12.11.9 (dezembro de 2026): mais fácil voltar para a versão completa

- **Melhorado:** na BrandMeister Edition, a página web (*System → Firmware*) avisa que esta é a versão só com DMR na BrandMeister e tem o botão *Install the Community Edition (complete)*, que instala a versão completa mais nova numa vez só, com as configurações mantidas. Antes ela mostrava "Community Edition" na linha da versão mesmo na BrandMeister Edition.
- **Melhorado:** no [instalador online](web-installer.md), a Community Edition aparece como a versão completa e recomendada, e a BrandMeister Edition como a versão reduzida, para ninguém escolher a errada sem querer.
- O ping anônimo agora diz a edição (completa ou BrandMeister), para sabermos quantos aparelhos estão em cada uma.

## Community Edition, v2026.12.11.8 (dezembro de 2026): espaço para novidades, atualização online mais firme

- **Corrigido:** depois de muitas trocas de modo ou horas de tráfego, a verificação de atualizações podia falhar com "Release list unavailable (site -1, GitHub -1)" até reiniciar. As chamadas ouvidas (indicativo, nome, cidade, país) não ocupam mais pedaços pequenos da memória interna de que o HTTPS precisa, e uma verificação sem resposta é repetida antes de desistir.
- **Melhorado:** o firmware ficou cerca de 300 KB menor com as mesmas funções, então o T-Display-S3 tem espaço para o que vem a seguir. Os hotspots já instalados mantêm as partições e atualizam online como sempre.
- **Novo:** o comando de console `heap` mostra como a memória interna está dividida, para relatos de bug.

## Community Edition, v2026.12.11.7 (dezembro de 2026): áudio da rede em rádios exigentes

- **Corrigido:** os bursts de voz que chegam da rede agora vão ao rádio com o sync de estação móvel (MS), como no MMDVMHost. Rádios exigentes, como o TYT MD380, ignoravam o sync de repetidora (BS) num canal simplex e não tocavam o áudio da rede.
- **Corrigido:** o hotspot lê todos os pacotes da rede que estão esperando a cada passada, e não um só; assim a fila UDP não transborda quando a tarefa demora um instante.
- Correções do firmware original de PD2EMC (Einstein), a partir do relato de BI7JTA (issue #22 do upstream).

## Community Edition, v2026.12.11.6 (dezembro de 2026): SMS e GPS pelo DMR, limite de tempo de transmissão

- **Novo:** [SMS e GPS de um rádio DMR](talkgroups.md#sms-gps) passam pelo hotspot: preâmbulos de dados, cabeçalhos e blocos de dados vão para a rede e voltam para o rádio, como no Pi-Star. O SMS da BrandMeister (teste `help` para 262993) e o GPS para o APRS (aprs.fi) agora funcionam pelo hotspot. A tela mostra *SMS / dados*, `stats` e `diag` contam as chamadas de dados.
- **Novo:** [limite de tempo de transmissão](talkgroups.md#tot): uma transmissão do rádio com mais de 180 s (ajustável, 0 = desligado) deixa de ir para a rede até soltar o PTT, em todos os modos. Página web *Settings → Modem Settings*, console `set tot`, aparece no `status`.
- As chamadas de dados precisam de teste no ar; relatos são bem-vindos em [Ajuda](help.md).

## Community Edition, v2026.12.11.5 (dezembro de 2026): M17

- **Novo:** [M17](m17.md), o modo de voz digital aberto, pelos refletores M17 (mrefd): a lista de refletores do pistar.uk ou um host digitado à mão, módulos de A a Z, conectar e desconectar pelo destino do rádio, um teste de eco e um teste do papagaio sem rádio, reconexão automática. Na tela, na página web (*Modos → Modo M17*) e no console (`m17`). Só na Community Edition. Testado com refletor e com o eco de ida e volta; relatos de quem tem rádio M17 são bem-vindos.
- **Corrigido:** o *C4FM > DMR* não liga mais o bit de habilitação do M17 no modem quando troca de modo.
- **Melhorado:** os ícones do app web ocupam 18 KB a menos de flash, com a mesma aparência.
- **Corrigido:** depois de trocar de modo, a tela principal não mostra mais a última chamada do modo anterior com o cabeçalho do modo novo.
- **Créditos:** a tela Sobre cita PD2EMC (Einstein).

## Community Edition, v2026.12.11.4 (dezembro de 2026): correção da calibração da bateria

- **Corrigido:** *Bateria cheia (calibrar)* travava em 62 s enquanto o hotspot transmitia (as leituras só contam com o transmissor desligado). Agora as chamadas novas da rede esperam esse minuto de leituras, e a tela avisa quando está esperando o transmissor. A calibração automática depois de uma carga nunca interrompe o rádio.

## Community Edition, v2026.12.11.3 (dezembro de 2026): troca de edição pelo próprio hotspot

- **Novo:** no hotspot de bolso com tela, *Atualizar firmware* tem a linha **Edição** abaixo do canal: aperte para escolher a BrandMeister Edition (ou, na BrandMeister Edition, a Community Edition), escolha uma versão e o hotspot reinicia nela. As configurações ficam. Também na página web (Firmware, *Edição*) e no console (`update edition bm|ce`).

## Community Edition, v2026.12.11.2 (dezembro de 2026): holandês, a abertura de aniversário da BrandMeister

- **Novo:** holandês (Nederlands) na tela, na página web e neste site: agora são sete idiomas.
- **Novo:** a [BrandMeister Edition](bm-edition.md) liga com uma abertura de aniversário: 12 anos de BrandMeister, a rede pelo mundo e uma curiosidade da BrandMeister. Homenagem não oficial da comunidade.
- **Melhorado:** um texto longo do menu espera 2 s antes de rolar, rola um pouco mais devagar e recomeça do início quando você volta a ele.
- **Corrigido:** a BrandMeister Edition não mostra mais o selo YSF na tela de status.

## Community Edition, v2026.12.11.1 (dezembro de 2026): letras maiores no menu, BrandMeister Edition

- **Melhorado:** o menu, as páginas de Wi-Fi e a página de atualização usam a letra grande, legível no sol e sem óculos. Quatro linhas por página; um texto longo é cortado com ".." e rola devagar quando você o seleciona, então nada se perde.
- **Novo:** [BrandMeister Edition](bm-edition.md), a versão mais simples e leve: só DMR na BrandMeister, com Wi-Fi, página web, atualização online e todos os serviços. Escolha no [instalador online](web-installer.md) (hotspot de bolso com TFT).
- **Melhorado:** antes do sono por bateria vazia os pinos dos botões ganham pull-up, então uma placa com botão sem fio não acorda na hora.

## Community Edition, v2026.12.11 (dezembro de 2026): desligamento com bateria vazia, USB pela porta, motivo do reinício

- **Novo:** com a célula vazia (3,30 V por 20 s na bateria), o hotspot desliga direito, em sono profundo e com o modem segurado em reset, em vez de entrar numa sequência de reinícios. Um botão acorda.
- **Melhorado:** no computador, o USB é detectado pela própria porta, então uma célula cheia numa porta de computador nunca é confundida com bateria. Placa sem bateria mostra USB e não dá avisos de bateria.
- **Novo:** o log diz por que o hotspot reiniciou da última vez ("brownout", "task watchdog"...), também no `status` como `reset`, e registra a memória livre a cada 30 minutos.
- Ideias do código de energia do Meshtastic.

## Community Edition, v2026.12.10.2 (dezembro de 2026): bateria segurada em qualquer transmissão

- **Melhorado:** a leitura da bateria agora fica parada enquanto o modem está no ar em qualquer modo, inclusive páginas POCSAG e o CW ID, e por 3 s depois. Antes só as chamadas de voz vindas da rede ficavam de fora. A calibração junta 30 leituras fora das transmissões. Mesma regra do firmware original, então os dois leem a bateria do mesmo jeito.

## Community Edition, v2026.12.10.1 (dezembro de 2026): uma calibração de bateria só, junto com o firmware original

- **Melhorado:** a calibração da bateria agora usa o mesmo modelo e o mesmo lugar do firmware original (um fator de correção na NVS `hwcal`), então o aparelho não perde a calibração ao trocar entre os dois. Três jeitos de obter: sozinho depois de uma carga longa, **Bateria cheia** (menu do knob, página *System* da web, `set batcal full`) ou a leitura de um multímetro (`set batcal 4.07`), que a automática nunca sobrescreve. A página web, o console e o `status` mostram de onde veio.
- **Melhorado:** as leituras feitas durante a transmissão ficam de fora, então a carga não cai mais alguns % a cada chamada.
- `/api/battery-cal` funciona como no firmware original, mais `action=measured&volts=`. Detalhes em [Energia e bateria](power.md).

## Community Edition, v2026.12.10 (dezembro de 2026): calibração da bateria

- **Corrigido:** um hotspot com a bateria cheia podia mostrar *86 %*. Agora cada aparelho aprende o próprio 100 % depois de uma carga longa (3 h ou mais no USB, medido 2 minutos depois de tirar o cabo), e `set batcal <volts>` no console corrige o ADC com a leitura de um multímetro. Detalhes em [Energia e bateria](power.md).

## Community Edition, v2026.12.09.7 (dezembro de 2026): mapa por cidade, instalações e atualizações

- **Melhorado:** no [mapa da comunidade](map.md) o hotspot anônimo aparece no centro da cidade da conexão de internet, e as listas mostram as cidades e as operadoras mais usadas. O endereço IP continua sem ser guardado. Quem liga *Mostrar no mapa* continua com o indicativo a cerca de 10 km.
- **Novo:** o mapa mostra quantas **instalações** e **atualizações** o firmware já teve, por versão, por país e por dia. São só contadores, sem dizer de quem.
- **Corrigido:** o relatório anônimo podia nunca sair num hotspot ligado há horas, porque esperava 60 KB de memória interna livre sem avisar. Agora ele sai cerca de um minuto depois de ligar, quando a memória ainda está livre, e o comando `telemetry` mostra quando está esperando memória.
- A telemetria segue **ligada de fábrica**, como a comunidade combinou. Detalhes em [Telemetria e privacidade](privacy.md).

## Community Edition, v2026.12.09.6 (dezembro de 2026): CE Max, tela de 4" com toque

- **Novo:** [CE Max](ce-max.md), um hotspot de mesa sem placa nenhuma para fabricar: YD-ESP32-S3 N16R8, tela SPI de 4" (480 x 320, ST7796S) com toque XPT2046 e modem MMDVM_HS, ligados com jumpers numa caixa impressa em 3D. A interface aparece ampliada em cima e embaixo fica uma barra de toque com `<`, `OK`, `>` e `MENU`. No instalador: **CE Max (4" touch)**. Ainda é um projeto: ninguém montou uma.
- **Novo:** no console, `touch`, `set touchcal` e `get touchcal` para calibrar o toque (só na CE Max).
- **Novo:** a [CE Lite](ce-lite.md) ganhou página própria, caixa impressa em 3D que fica em pé na mesa e vídeo narrado.
- **Melhorado:** na página *Ao vivo*, o mapa fica mais nítido quando aproxima num país. O mapa detalhado vem da internet pelo navegador de quem assiste, depois que o mapa embutido já apareceu; sem internet, fica o de sempre. `?lowres` desliga.

## Community Edition, v2026.12.09.5 (dezembro de 2026): CE Lite, a versão mais barata

- **Novo:** placa [CE Lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite), de 98 x 74 mm e só com peças de furo, que recebe três módulos prontos: ESP32-S3 DevKit N16R8, modem MMDVM_HS e tela SPI de 1,9" (o mesmo vidro da T-Display-S3). Custa por volta de US$ 24 a 45 por hotspot. Ainda é um projeto: nenhuma placa foi feita.
- **Novo:** firmware `ce-lite` com a tela por SPI, já com slots de 6 MB. Aparece no instalador como **CE Lite**.

## Community Edition, v2026.12.09.4 (dezembro de 2026): fronteiras e país aceso na tela

- **Novo:** o mapinha da tela do aparelho agora mostra a divisão dos países, num tom mais escuro da terra (sem linha preta, para não sumir com os países pequenos).
- **Novo:** na tela, o país de quem está falando acende: laranja pela rede, verde pelo rádio e num tom apagado depois que a chamada termina. Quando o país acende, o ponto vira um pontinho branco para não cobri-lo. Nos países menores que um ponto da tela fica o ponto laranja de sempre.
- Custo: 1,7 KB a mais no firmware e nenhum gasto de bateria a mais, a tela só redesenha quando a chamada muda.

## Community Edition, v2026.12.09.3 (dezembro de 2026): fronteiras e país aceso no Ao vivo

- **Melhorado:** o zoom da chamada agora mostra o país inteiro de quem fala (os Estados Unidos com o Alasca, a Rússia toda, o Canadá até o norte). Pedaços pequenos e longe, como o Havaí, ficam de fora para o mapa não se afastar demais.
- **Melhorado:** o mapa da página *Ao vivo* agora desenha a fronteira de cada país. Antes era só o contorno da terra, e países vizinhos (na Europa principalmente) viravam uma mancha só. Valeu pela dica, Einstein.
- **Novo:** durante a chamada, o país de quem está falando acende na cor da chamada (laranja pela rede, verde pelo rádio).
- **Corrigido:** com `?view=card` (cartão para o OBS) a página enchia o console do navegador de erros do mapa escondido.

## Community Edition, v2026.12.09.2 (dezembro de 2026): bandeiras no Windows, botão Ao vivo

- **Corrigido:** no Windows as bandeiras apareciam como duas letras ("US", "ID"), porque o sistema não tem bandeiras coloridas. A página percebe isso sozinha e desenha as bandeiras com a fonte Twemoji (só bandeiras, 78 KB, baixada uma vez da jsDelivr e guardada no navegador). Sem internet continuam as letras.
- **Melhorado:** *Ao vivo* virou um botão vermelho no lado direito da barra, perto do idioma. Antes ficava embaixo de *Início* e quebrava o menu.

## Community Edition, v2026.12.09.1 (dezembro de 2026): página Ao vivo com mapa-múndi

**Ao vivo**

- **Novo:** a página [Ao vivo](screens.md#live) (`/live`) ganhou um mapa-múndi. Uma linha animada sai do país de quem fala e chega à sua estação pelo caminho mais curto do globo, e o mapa se aproxima das duas pontas. A ideia veio do projeto original (PD2EMC e PD8JO) e foi refeita aqui mais leve.
- Pontos no mapa para as últimas estações ouvidas, chamadas e minutos de hoje no topo, distância aproximada de cada chamada, tempo de transmissão de cada estação na lista, bip opcional no começo da chamada e *Ao vivo* no menu.
- Para live: `?view=card` mostra só o cartão (fonte de navegador no OBS), `?bg=clear` deixa o fundo transparente, `?view=map` tira a lista e `?hideme` tira a sua posição.
- A sua posição aparece só como o quadrado do locator (4 caracteres), nunca a coordenada dos ajustes.
- Leve para o hotspot: mapa e script ficam no cache do navegador (uns 15 KB), o JSON é montado no máximo a cada 0,7 s para todas as telas juntas e a página para de consultar com a aba escondida.

## Community Edition, v2026.12.09 (dezembro de 2026): memória

- **Corrigido:** a memória de ajustes (NVS) enchia e ajustes novos deixavam de ser gravados. O driver de Wi-Fi guardava uma cópia própria da rede, e chaves antigas que não são mais usadas continuavam lá. As duas coisas são limpas ao ligar.
- **Corrigido:** com o hotspot ligado por horas a memória interna acabava, e a página web e a busca de atualização falhavam. Pedidos de memória acima de 128 bytes agora vão para a PSRAM.
- A correção também foi enviada ao projeto original.

## Community Edition, v2026.12.08.7 (dezembro de 2026): site novo, mapa da comunidade, estatísticas anônimas

**Site**

- **Novo, a pedido dos usuários:** a documentação foi para [hotspot.moretes.com](https://hotspot.moretes.com/) com layout novo: abas por assunto (Começar, Usar, Hardware, Referência, Comunidade), página inicial nova e uma barra com a última versão. O endereço do GitHub Pages continua funcionando.
- **Novo:** o [mapa da comunidade](map.md): quantos hotspots estão no ar, em quais países, com quais versões, placas, modos e redes.

**Estatísticas**

- **Novo:** mais ou menos a cada 6 horas o hotspot manda um relatório anônimo: um ID aleatório criado no próprio hotspot, versão, placa, modo de voz, nome da rede, sinal do Wi-Fi, memória livre, motivo do último reinício e contadores de erro. Indicativo, ID DMR, nomes de Wi-Fi, senhas e endereço IP não são guardados. Isso alimenta o mapa e mostra onde trabalhar (travamentos, redes que falham, versões ainda em uso).
- Vem ligado e desliga com uma chave: menu do knob *Statistics*, página web *System > Network*, card *Statistics and map*, ou `set telemetry 0` no console. Desligar apaga o registro no servidor. A tela avisa uma vez, depois da atualização.
- **Show on map** (desligado por padrão) põe seu indicativo no mapa, no local dos ajustes arredondado em uns 10 km.
- `telemetry` no console mostra exatamente o que é enviado. Tudo está descrito em [Telemetria e privacidade](privacy.md).

## Community Edition, v2026.12.08.6 (dezembro de 2026): esquecer rede salva pelo knob, Wi-Fi do celular

**Wi-Fi**

- **Novo, a pedido dos usuários:** esquecer uma rede salva pelo próprio aparelho. Na lista de redes, apertar abre *Conectar*, *Esquecer esta rede* e *Voltar*; esquecer pede um segundo aperto e apaga nome e senha. Veja [Telas](screens.md#wi-fi-networks).
- **Corrigido:** o hotspot de celular, principalmente iPhone, falhava ao conectar porque o hotspot desistia em 15 s. Agora espera 30 s numa rede nova e até 45 s quando já entrou e só falta o endereço IP.
- Quando não conecta, a tela diz o motivo: senha recusada, rede não encontrada (5 GHz?), sem IP ou sem resposta. Antes sempre dizia *confira a senha*. O log grava o código da falha.
- Rede aberta (sem senha) na lista pede dois apertos, para um clique a mais não levar o hotspot para a rede aberta de alguém. Um aperto logo que a lista aparece é ignorado.

## Community Edition, v2026.12.08.2 (dezembro de 2026): canais estável e beta, voltar versão

**Atualizações**

- **Corrigido:** *Download failed (HTTP -5)* na atualização online. Um hotspot ligado havia algum tempo ficava sem memória interna para o HTTPS. Agora a atualização reinicia antes e baixa logo depois de ligar, e então reinicia na versão nova.
- **Novo:** canais de atualização. **Estável** (padrão) recebe versões testadas; **beta** recebe as versões de teste primeiro. As betas levam `-beta` na tag e saem como pré-lançamento, então firmwares antigos continuam recebendo só as estáveis.
- **Novo:** escolher e instalar qualquer versão publicada, inclusive as antigas (voltar versão), no knob, na página web, no console (`update list`, `update install <versão>`) e no instalador online (*Versão*). Veja [Atualização](update.md).
- O `diag` mostra quanto da memória de ajustes (NVS) está ocupada.

## Community Edition, v2026.12.08.1 (dezembro de 2026): FCS, XLX no DMR, C4FM > DMR

**Novas redes**

- **Novo, a pedido dos usuários:** salas FCS no modo YSF, ao lado dos refletores YSF. Umas 1400 salas com nome da lista do xreflector.net, por servidor ou por número (`00450` = FCS004-50), salas favoritas, na tela (*Refletores YSF → Salas FCS*), na página web (*Modo YSF → Salas FCS*) e no console (`ysf fcs`). A conexão e a lista de salas foram testadas em salas de verdade. Veja [Salas FCS](networks.md#fcs-rooms).
- **Novo, a pedido dos usuários:** refletores XLX como rede DMR: escolha o refletor numa lista de uns 900 (número, país, módulo inicial) e o módulo de A a Z, sem precisar procurar endereço. O rádio fala no TG 6, time slot 2; as chamadas privadas 4001 a 4026 trocam o módulo. O seu master do BrandMeister (ou de outra rede) continua salvo e volta com `xlx off`. O login e a conexão do módulo foram testados num refletor de verdade. Veja [Refletores XLX](networks.md#xlx).
- **Novo, a pedido dos usuários:** modo cruzado C4FM > DMR, igual ao YSF2DMR do Pi-Star: um rádio Yaesu em DN fala num talkgroup DMR pelo login DMR do hotspot, sem vocoder e sem perda de qualidade (os bits de voz são só repassados, não decodificados). DMR para C4FM foi testado no ar no TG 91; um rádio Yaesu de verdade falando para o DMR ainda precisa ser testado. Veja [Rádio C4FM em talkgroups DMR](crossmode.md).

**Guias**

- Novo [Primeiros passos](quickstart.md): do hotspot novo até o primeiro QSO, passo a passo.
- Novo [Modos de voz](voice-modes.md): uma seção curta por modo, com a programação do rádio e as telas.
- Fotos de todas as telas novas em inglês e em português.

**Correções**

- A página *Modo* cabe sete modos acima da linha de ajuda, e a mensagem de troca não cai mais em cima da lista.
- Títulos longos na tela (por exemplo em português) usam a fonte pequena em vez de serem cortados.
- O I maiúsculo com acento (Í) não se junta mais com o acento na tela.
- Os contadores das listas (salas FCS, refletores XLX) foram para o título, longe da linha de ajuda.
- C4FM > DMR: uma pausa de até 3 s no áudio da rede não corta mais uma chamada em duas, como já era no DMR, P25 e NXDN.
- A tela não pisca mais em branco quando você gira o knob depois de uma pausa (relatado por um usuário): o painel não é mais reiniciado nessa hora, e quando precisa ser, a luz de fundo fica apagada até a imagem voltar.

## Community Edition, v2026.12.07.4 (dezembro de 2026): DMR, YSF, D-Star, P25 e NXDN

**Novos modos de voz**

- **Novo, a pedido dos usuários:** o hotspot também fala YSF (System Fusion), D-Star, P25 e NXDN. Um modo de voz fica ativo por vez: DMR, YSF, D-Star, P25 ou NXDN, trocado pelo knob (*Menu → Modo*), pela página web ou pelo console (`mode ysf`) sem reiniciar; a escolha fica salva. O painel tem um seletor de modo ativo, e o painel e as chamadas recentes mostram o modo de cada chamada. Veja [Redes](networks.md#ysf-system-fusion).
- Refletores YSF: favoritos, por país, por nome ou por número na tela; busca, filtro, favoritos ou o seu próprio host na página web; `ysf` no console.
- D-Star: conecte refletores DCS, XLX e XRF e seus módulos pela tela, pela página web ou pelo console (`dstar link XLX123 B`). Pelo rádio, o campo UR conecta (`XLX123BL`), desconecta (`       U`), diz qual refletor está conectado (`       I`) e faz um teste de eco (`       E`); o hotspot responde com uma mensagem curta de texto. A tela mostra o texto que o rádio envia. Refletores REF (DPlus) não são suportados: use o refletor XLX ou DCS ligado a eles. Veja [D-Star](networks.md#d-star).
- P25 (fase 1) e NXDN: o número do refletor é o talkgroup. Conecte pela tela, pela página web ou pelo console (`p25`, `nxdn`), com favoritos e a lista do Pi-Star. NAC do P25 (293 por padrão) e RAN do NXDN (1 por padrão); com *Seguir o talkgroup do rádio*, chamar um talkgroup pelo rádio conecta ele e o TG 9999 desconecta. Veja [P25](networks.md#p25) e [NXDN](networks.md#nxdn).
- A tela de chamada mostra o indicativo com o nome do RadioID, o refletor ou talkgroup, e RF ou NET.

**BrandMeister**

- **Novo, a pedido dos usuários:** página *BM LIVE* na tela, como o Hoseline da BrandMeister: os talkgroups ativos agora na BrandMeister, primeiro as chamadas em andamento, com quem fala, a bandeira e há quanto tempo. Aperte para escolher e aperte numa linha para conectar; filtro *Meu país* ou *Toda a BrandMeister* (fica salvo). Também o card **Talkgroups ativos (BrandMeister)** no painel e `hose` no console. A conexão com o feed só fica aberta enquanto você está olhando. Veja [Telas](screens.md#bm-live).
- **Novo, a pedido dos usuários:** gerenciador BrandMeister e TGIF: ver, adicionar e remover os talkgroups estáticos do hotspot e derrubar os dinâmicos pela página DMR, pelo knob (*Talkgroups → Talkgroups estáticos (BM)*) ou pelo console (`bm static|add|del|drop`). Precisa da sua chave de API da BrandMeister ou do token do TGIF, que fica no hotspot, nunca é mostrado de novo e não é exportado. Ainda não testado no ar. Veja [Talkgroups](talkgroups.md#bm-manager).

**Ferramentas**

- **Novo, a pedido dos usuários:** perfis de configuração. Até 5 perfis com nome, com a rede DMR, o servidor e o de reserva, porta, senha, opções, ESSID, frequências de RX e TX, color code, potência de RF, favoritos, "um talkgroup de cada vez" e o talkgroup conectado. Carregue um pelo knob (*Menu → Profiles*), pela página DMR ou pelo console (`profile list|save|load|rename|del`): o hotspot entra no novo servidor e resintoniza o modem sem reiniciar. As senhas dos perfis nunca aparecem na página web nem no console. Veja [Redes](networks.md).
- **Novo, a pedido dos usuários:** *Calibrate* no menu do knob: ajuste o desvio de frequência do modem pelo BER das transmissões do seu rádio, ao vivo, com um histórico por passo. O TX acompanha o mesmo valor; apertar salva, segurar cancela. Aplicado entre transmissões, sem reiniciar. *Modem Settings* mostra o BER da última chamada do seu rádio, e os ajustes de RF são aplicados sem reiniciar. Console: `calib`, `set rxoffset`, `set txoffset`, `caltx`. A calibração pelo BER ainda não foi testada no ar. Veja [Telas](screens.md#calibrate).
- **Novo, a pedido dos usuários:** comandos remotos pelo seu rádio (desligados por padrão). Uma chamada privada do seu próprio DMR ID para 999001 reinicia, 999002 carrega o próximo perfil, 999003 entra de novo na rede, 999004 envia o seu indicativo e o endereço IP em CW, 999005 liga ou desliga "um talkgroup de cada vez". Nunca vai para a rede; outros rádios são ignorados. Console `rfcmd`. Ainda não testado no ar. Veja [Talkgroups](talkgroups.md#remote-commands).
- **Novo, a pedido dos usuários:** teste de jitter da rede: 30 pings para o servidor DMR dão a latência, o jitter, os pings perdidos e um veredito claro ("bom para voz", "pode soar robótico", "ruim"). No cartão **Diagnóstico** do *Status do sistema* e com `jitter` no console. Veja [Diagnóstico](diagnostics.md).
- **Novo, a pedido dos usuários:** arquivo de suporte: um só arquivo de texto com a versão, o status, o diagnóstico, os contadores, as configurações e o log recente, sem nenhuma senha, chave ou token. Baixe pelo cartão **Diagnóstico** ou com `support` no console; o formulário de relato de bug pede esse arquivo.
- **Novo, a pedido dos usuários:** página *Chamada ao vivo* (`/live`): a chamada atual em tela cheia (indicativo, bandeira, nome, localização, talkgroup e o nome dele, slot, duração, RF ou rede, talker alias) e as últimas 10 estações ouvidas, para um tablet ou um celular. Tem link no painel. Veja [Telas](screens.md).
- **Novo, a pedido dos usuários:** relatório de posição no APRS-IS (desligado por padrão): só pela internet, nunca por RF. **Mensagens → Posição APRS** na página web, `aprs` e `aprs now` no console. Veja [Redes](networks.md).

**Correções**

- Voz em qualquer modo, não só em DMR, mantém a CPU em velocidade máxima nos perfis de energia *balanced* e *saver*.
- Chamadas P25 e NXDN de refletores distantes não se quebram mais em várias chamadas curtas: até 3 s de jitter da rede são tolerados.
- A busca de Wi-Fi não achava nenhuma rede quando o hotspot estava desconectado (relatado por um usuário): as tentativas de reconexão cancelavam a busca. Agora a busca pausa as tentativas, e uma busca que falha é refeita.
- A BM AGORA guarda a pilha na PSRAM: cerca de 9 KB a mais de RAM interna com a página aberta, junto com o DMR e o TLS.

**O que foi testado**

- Testado num hotspot T-Display-S3: perfis, as telas *Calibrate* e *Profiles*, o teste de jitter, o arquivo de suporte (sem segredos dentro), o status do APRS-IS, o BM LIVE com o filtro de país, YSF (lista e conexão a dois refletores), D-Star (conexões DCS e XRF), chamadas P25 e NXDN da rede tocadas no rádio, e a troca entre DMR e cada modo sem reiniciar.
- Ainda não testado no ar, porque precisa de um rádio desse modo ou da sua própria chave de API: chamadas de um rádio YSF, D-Star, P25 ou NXDN, os comandos UR e o teste de eco do D-Star, a calibração pelo BER, os comandos remotos pelo rádio e o gerenciador BrandMeister / TGIF. Se você usar, conte como foi na [Ajuda](help.md).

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
