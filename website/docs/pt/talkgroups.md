# Talkgroups

Com um rádio de canal único, trocar de talkgroup significava discar 4000 para derrubar o antigo e
só então transmitir no novo. Esta edição deixa o **hotspot** fazer isso.

## Conectar um talkgroup

| Onde | Como |
|---|---|
| Tela | **Aperte o knob** → *Talkgroups* → *Favoritos* (ou outra opção, [abaixo](#na-tela-o-menu-talkgroups)), gire até o que quiser, **aperte** para conectar |
| Página web | *DMR Mode → Talkgroups*: aperte **Link** em um favorito, digite um número ou navegue pela lista |
| Console | `tg 91` |

O hotspot envia uma chamada curta (cerca de um segundo, sem áudio) para o talkgroup, exatamente como
transmitir nele pelo rádio, e a rede o adiciona como talkgroup dinâmico. Outras pessoas nesse
talkgroup podem ver seu indicativo por um instante.

## Na tela: o menu Talkgroups

*Pedido pelos usuários.* **Aperte o knob** → *Talkgroups* abre um pequeno menu de escolha:

| Opção | O que faz |
|---|---|
| *Favoritos* | Os seus favoritos, como antes: gire e **aperte** para conectar |
| *Todos os talkgroups do BrandMeister* | A lista inteira do BrandMeister por região: primeiro o seu país (os três primeiros dígitos do seu DMR ID), depois *Mundial* (números abaixo de 1000) e depois todos os outros países. Abra um, gire até o talkgroup e **aperte** para conectar |
| *Digitar um talkgroup* | Um teclado numérico (até 7 dígitos). O nome aparece quando o número está na lista do BrandMeister; **OK** conecta |
| *Chamada privada* | Digite um indicativo ou um DMR ID: veja o [modo chamada privada](#modo-chamada-privada-novo) abaixo |
| *Talkgroups estáticos (BM)* | Só com uma chave de API salva: os talkgroups estáticos do hotspot no BrandMeister ou no TGIF, veja o [gerenciador BrandMeister](#bm-manager) |

**Segure** o knob para voltar um passo. Girando rápido por uma lista longa, a seleção anda cinco linhas por vez.

O hotspot baixa a lista do BrandMeister (cerca de 45 KB) na primeira vez que você a abre, guarda na
memória e salva uma cópia na flash, então ela continua lá depois de reiniciar; depois de sete dias
ela é baixada de novo. Sem internet a tela avisa: **aperte** para tentar de novo.

| Menu Talkgroups | Todos da BrandMeister | Digitar um talkgroup | Chamada privada |
|---|---|---|---|
| ![Menu Talkgroups](../assets/screens/tft-tg-menu-pt.png) | ![Lista da BrandMeister](../assets/screens/tft-tg-bm-list-pt.png) | ![Digitar um talkgroup](../assets/screens/tft-tg-type-pt.png) | ![Chamada privada](../assets/screens/tft-tg-private-pt.png) |

Na tela o menu mostra *Favoritos (3)* (o número é quantos favoritos você salvou), *Todos os
talkgroups do BrandMeister*, *Digitar um talkgroup* e *Chamada privada*. Dentro de uma região a
linha de baixo diz *apertar: conectar   segurar: voltar*.

![Regiões do BrandMeister](../assets/screens/tft-tg-bm-regions-pt.png){ width="480" }

As regiões mostram quantos talkgroups cada uma tem: primeiro o seu país, depois *Mundial*, depois
os outros países em ordem alfabética.

Em *Digitar um talkgroup*, gire até um dígito e **aperte** para digitar, *del* apaga, **OK**
conecta. O nome aparece acima do número assim que ele bate com a lista do BrandMeister (por exemplo
724, *Brazil Nacional*).

## Modo chamada privada (novo)

!!! warning "Ainda não testado no ar"
    *Pedido pelos usuários.* O modo chamada privada é novo na v2026.12.07.3 e ainda não foi testado
    no ar. Se você usar, conte como foi na [Ajuda](help.md).

Chame uma estação em privado com um rádio que só tem canais de talkgroup. **Aperte o knob** →
*Talkgroups* → *Chamada privada*, digite o indicativo (ou o DMR ID) e escolha **OK**: o hotspot
procura no radioid.net e mostra o nome, a cidade e o ID. **Aperte** para ativar, **segure** para cancelar.

O teclado diz *Indicativo ou DMR ID, OK procura*: gire até uma tecla, **aperte** para digitar,
*del* apaga, **OK** procura a estação.

| PRIV na tela | Cancelar pelo menu |
|---|---|
| ![Marca PRIV](../assets/screens/tft-tg-priv-marker-pt.png) | ![Cancelar chamada privada](../assets/screens/tft-tg-menu-priv-pt.png) |

Enquanto estiver ativo:

- toda chamada do seu rádio vai para a rede como **chamada privada para essa estação**, seja qual
  for o talkgroup do rádio. Chamadas para 4000 (desconectar) e 9990 (papagaio) não mudam;
- a tela mostra **PRIV** e o indicativo no alto;
- ele termina sozinho depois de **10 minutos** sem chamada do seu rádio, ou com
  *Cancelar chamada privada …* no menu do knob.

Console: `private PU2XYZ`, `private 7241234`, `private off`, e `private` para ver o estado.

!!! note "Nota"
    O seu rádio continua mostrando o talkgroup que chamou: o hotspot troca o destino no caminho
    para a rede. A resposta volta como chamada privada para o seu próprio DMR ID.

## Desconectar todos os talkgroups (4000)

| Onde | Como |
|---|---|
| Tela | **Aperte o knob** → *Disconnect TG (4000)* → **aperte** |
| Página web | **Disconnect talkgroups (4000)** |
| Console | `unlink` |

BrandMeister, TGIF e XLX recebem uma chamada privada para 4000; FreeDMR, ADN e SystemX uma chamada de
grupo para o TG 4000, que é o que cada uma delas espera. Talkgroups estáticos (definidos no SelfCare
da BrandMeister ou com opções RPTO) não são afetados.

## Gerenciador BrandMeister e TGIF { #bm-manager }

!!! tip "Pedido pelos usuários"
    Como o BM Manager do Pi-Star e do WPSD: ver, adicionar e remover os talkgroups **estáticos** do seu
    hotspot no BrandMeister ou no TGIF, e derrubar os dinâmicos, pelo próprio hotspot.

!!! warning "Ainda não testado no ar"
    O gerenciador BrandMeister e o do TGIF são novos e ainda não foram testados no ar (precisam da sua
    própria chave de API). Se você usar, conte como foi na [Ajuda](help.md).

Talkgroups estáticos ficam ligados na rede o tempo todo, inclusive depois de reiniciar, até você
removê-los. Os dinâmicos (ligados ao transmitir) caem depois de um tempo ou com 4000.

O gerenciador aparece quando o master DMR é BrandMeister (`*.brandmeister.network`) ou TGIF
(`tgif.network`). Ele usa o ID com que o hotspot entra na rede: o DMR ID, ou o DMR ID seguido dos dois
dígitos do ESSID (`724123401`). O cartão da página web mostra esse ID.

### A chave de API

Para mudar alguma coisa é preciso uma chave pessoal. O hotspot guarda a chave nos ajustes e nunca
mais a mostra: a página web e o console só dizem se há uma salva, e ela fica fora da exportação da
configuração.

**BrandMeister**

1. Entre no [BrandMeister SelfCare](https://brandmeister.network/).
2. Abra *Profile settings* (o seu indicativo, no canto de cima à direita) → *API keys* → *Add*.
3. Dê um nome, crie e **copie a chave inteira** na hora: ela é longa e o BrandMeister mostra só uma
   vez.
4. Cole no hotspot: *DMR Mode → Gerenciador BrandMeister → Chave de API* → **Salvar chave**, ou
   `set bmkey <chave>` no [console](console.md).

Ver a lista funciona sem chave; adicionar, remover e derrubar precisam dela. A chave tem de ser da
conta dona do DMR ID do hotspot.

**TGIF**

1. Entre no [TGIF Self Care](https://tgif.network/).
2. Abra *Static Talkgroups & API Tokens*, digite o ID exato do hotspot (com o ESSID, como o cartão
   mostra), um rótulo se quiser, e crie o token.
3. Copie na hora: o TGIF mostra uma vez só e ele vale só para esse ID. Não é a senha do hotspot.
4. Cole no hotspot: *DMR Mode → Gerenciador TGIF → Chave de API*, ou `set tgifkey <token>`.

O TGIF pede que os clientes não fiquem consultando sem parar: o hotspot lê a lista uma vez ao abrir a
página e depois de cada mudança; **Refresh** lê de novo. O TGIF não tem API para talkgroups
dinâmicos: para eles use **Disconnect talkgroups (4000)**. Os timeslots oferecidos seguem o que o
TGIF informa (hotspots simplex: TS2), assim como o limite por timeslot.

### Na página web

*DMR Mode*, abaixo de *Talkgroups*: os talkgroups estáticos com **✕** para remover um, um número e um
timeslot com **Adicionar estático** (TS2 por padrão), os talkgroups dinâmicos com **Derrubar
talkgroups dinâmicos** (só BrandMeister) e **Refresh**. Os problemas aparecem explicados no cartão:
sem chave, chave recusada (401), chave que não vale para este ID (403), a rede ainda não conhece o
hotspot, sem internet.

!!! note "Qual timeslot?"
    Um hotspot simplex trabalha no TS2, por isso o TS2 é o padrão. Configurações antigas do
    BrandMeister usavam TS0 para hotspots simplex: se um talkgroup estático não chegar no TS2, tente o
    TS0. **Derrubar talkgroups dinâmicos** limpa TS0, TS1 e TS2.

### Na tela

Com uma chave salva para a rede atual, **Aperte o knob** → *Talkgroups* ganha mais uma opção,
*Talkgroups estáticos (BM)* (ou *(TGIF)*). Ela lê a lista na rede:

- a primeira linha, *+ Tornar o TG 91 estático*, torna estático o talkgroup em que você está ligado
  (TS2). Ela só aparece quando esse talkgroup ainda não é estático;
- gire até um talkgroup estático e **aperte**: *Remover da lista de estáticos?* **Aperte** para
  remover, **segure** para cancelar.

A linha embaixo da lista mostra *Consultando a rede...*, *Feito* ou o que deu errado. A chave em si se
põe pela página web ou pelo console.

### No console

| Comando | O que faz |
|---|---|
| `bm static` | Os talkgroups estáticos (e, no BrandMeister, os dinâmicos) do hotspot |
| `bm add <tg> [slot]` | Adiciona um talkgroup estático (slot 2 se não informar) |
| `bm del <tg> [slot]` | Remove um talkgroup estático |
| `bm drop` | Derruba os talkgroups dinâmicos (BrandMeister) |
| `set bmkey <chave>` · `set tgifkey <token>` | Salva a chave; a resposta é só *saved*. `set bmkey -` apaga |
| `get bmkey` · `get tgifkey` | *set* ou *not set* (a chave nunca é impressa) |


## Um talkgroup de cada vez

Ative com a chave na página web ou `set single 1`. Quando o seu rádio chama um talkgroup diferente,
a chamada passa normalmente; quando você solta o PTT, o hotspot desconecta os outros (4000)
e conecta o novo de novo. Você sempre fica só no talkgroup que chamou por último.

A FreeDMR tem a mesma ideia embutida: `SINGLE=1` nas [opções](networks.md#options-rpto).

## Comandos remotos pelo seu rádio { #remote-commands }

!!! tip "A pedido dos usuários"
    Como o RemoteCommand do Pi-Star: comande o hotspot pelo rádio, útil quando a tela e a página web
    estão fora de alcance.

!!! warning "Ainda não testado no ar"
    Os comandos remotos pelo rádio ainda não foram testados no ar. Se você usar, conte como foi na
    [Ajuda](help.md).

Ligue com a chave **Remote commands from my radio** na página DMR da interface web, ou com
`set rfcmd 1` no console (vem desligado). Aí uma **chamada privada** do seu rádio para um destes IDs
executa um comando:

| Chamada privada para | O que acontece |
|---|---|
| 999001 | Reinicia o hotspot (3 segundos depois) |
| 999002 | Carrega o próximo perfil salvo (a tela diz *Sem perfis* quando não há nenhum) |
| 999003 | Entra de novo na rede DMR |
| 999004 | Envia o seu indicativo e o endereço IP do hotspot em CW na frequência do hotspot: ouça no rádio quando não houver tela |
| 999005 | Liga ou desliga "um talkgroup de cada vez" |

Programe no rádio um contato de chamada privada para cada comando. As regras:

- só valem chamadas do **seu próprio DMR ID** (o das configurações do hotspot). Outros rádios por
  perto chamando o mesmo número são ignorados, assim como tudo o que vem da rede;
- a chamada **não vai para a rede**, e não conecta nem derruba nenhum talkgroup;
- a tela mostra *COMANDO REMOTO* com o que foi feito, e o log uma linha `[RFCMD]`.

## SMS e GPS pelo seu rádio (BrandMeister) { #sms-gps }

Mensagens de texto e posições de GPS de um rádio DMR agora passam pelo hotspot nos dois sentidos,
como num hotspot Pi-Star: os preâmbulos de dados, o cabeçalho de dados e os blocos vão para a rede, e
as mensagens que chegam da rede (um SMS para você) são transmitidas para o rádio. O hotspot não lê o
texto; a tela mostra *SMS / dados* com a origem e o destino, e o log uma linha `[DMR] SMS/data`.
`stats` e `diag` contam as chamadas de dados nos dois sentidos.

**Envie um SMS de teste.** Na BrandMeister, o serviço de SMS **262993** responde mensagens. No rádio,
escreva uma mensagem de texto com a palavra `help`, envie como mensagem **privada** para o ID 262993
no canal do hotspot (TS2) e espere alguns segundos: a resposta, com a lista de comandos, volta como
SMS no rádio. O formato de SMS do rádio precisa bater com a **Brand** escolhida no BrandMeister
SelfCare; se a resposta não vier, tente o outro formato de SMS do rádio (no AnyTone: *Motorola*,
*Hytera* ou *DMR standard*). No painel da BrandMeister (*Last Heard*) a mensagem aparece como uma
chamada de dados do seu ID para 262993.

**GPS para o APRS.** Rádios com GPS mandam a posição como chamada de dados privada para o gateway APRS
da BrandMeister, ID **MCC + 999**: os três primeiros dígitos são o código do país do seu master
BrandMeister (310999 nos EUA, 262999 na Alemanha, 724999 no Brasil). No rádio, crie um contato privado
para esse ID, escolha-o como destino do GPS e defina um intervalo. No BrandMeister SelfCare, informe
seu indicativo APRS, SSID, ícone e **Brand**. Alguns minutos depois o rádio aparece no
[aprs.fi](https://aprs.fi) com esse indicativo.

!!! note "Serviços da BrandMeister"
    262993 e o gateway APRS são serviços da BrandMeister. Em outras redes as chamadas de dados passam
    pelo hotspot do mesmo jeito, mas só têm resposta onde essa rede oferece o serviço.

## Limite de tempo de transmissão { #tot }

Uma transmissão do seu rádio mais longa que o limite (**180 segundos** por padrão) deixa de ir para a
rede até você soltar o PTT. É o `Timeout` do MMDVMHost: um rádio com o PTT travado, ou ligado com a
tecla apertada, não bloqueia um talkgroup nem um refletor para todo mundo. Vale para todos os modos
(DMR, YSF, D-Star, P25, NXDN, M17 e C4FM > DMR). Quando acontece, a tela mostra *Limite de TX* e o log
avisa; a próxima transmissão começa do zero.

Ajuste na página web (**Settings → Modem Settings**, cartão *RF Settings*, campo *TX time limit*) ou
no console com `set tot 300`. `set tot 0` desliga. `status` mostra o valor (`tot_s`) e quantas
transmissões foram cortadas desde a partida (`tot_hits`).

## Favoritos

Até 16 talkgroups com nome, mostrados na tela TALKGROUPS.

- Página web: **★ Add** ao lado de um número ou de uma entrada do catálogo, **✕** para remover.
- Console: `fav`, `fav add 91 World-wide`, `fav del 91`.

## O catálogo da BrandMeister

Na página web, abra **Browse BrandMeister talkgroups**: a lista oficial (cerca de 1.850
talkgroups em 155 países) é carregada pelo seu navegador direto de
`api.brandmeister.network` (a tela tem a sua própria cópia, veja acima). Escolha um país, ou busque
por nome ou número, e depois **Link** ou **★**.

!!! note "Nota"
    Alguns talkgroups regionais não estão na lista pública da BrandMeister. Digite o número deles.
    Outras redes não têm lista pública: use números e favoritos.

Para ver quais talkgroups estão em uso agora antes de conectar um, gire o knob até a página
**BM AGORA** ([Telas](screens.md#bm-live)) ou clique em **Acompanhar** no card do painel
*Talkgroups ativos (BrandMeister)*: aperte numa linha (ou **Vincular**) para conectar.

## Refletores XLX

Em um refletor XLX, uma chamada privada para **4001–4026** seleciona o módulo A–Z e 4000 desconecta;
depois fale no TG 9, time slot 2. `tg 4001` conecta o módulo A pelo hotspot.
