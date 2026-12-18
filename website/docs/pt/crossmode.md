# Rádio C4FM em talkgroups DMR

!!! tip "A pedido dos usuários"
    O modo cruzado **C4FM > DMR** deixa um rádio Yaesu C4FM (System Fusion) falar num talkgroup DMR,
    como o programa YSF2DMR do Pi-Star. O hotspot usa a rede DMR que você já configurou: BrandMeister,
    TGIF, FreeDMR ou qualquer outro master de [Redes](networks.md). Não tem segundo login.

!!! warning "Testado no ar só pela metade"
    A conversão foi testada no computador contra o programa de referência, bit a bit, nos dois
    sentidos. No ar, **DMR para C4FM** funciona: chamadas do TG 91 do BrandMeister saíram do hotspot em
    C4FM sem erros de codec. **C4FM para DMR** (um rádio Yaesu de verdade falando) ainda não foi
    testado no ar. Se você usar, conte como foi na [Ajuda](help.md).

## Como funciona

O DMR e o C4FM em **DN** (digital narrow, modo V/D 2) usam o mesmo codec de voz (AMBE+2). O hotspot só
passa os bits de voz de um formato de rádio para o outro, então o áudio não é decodificado e codificado
de novo e não há perda de qualidade.

O **VW** (voice wide, também chamado de FR) usa outro codec. Ele não pode virar DMR sem um chip
vocoder, que o hotspot não tem. Quando o rádio manda VW, nada vai para a rede, e a tela, o log e a
página web avisam: *coloque o rádio em DN*.

* As suas chamadas vão para **um talkgroup** no **time slot 2**, como chamada de grupo, com o
  **DMR ID do hotspot** (o de *DMR Mode*).
* As chamadas nesse talkgroup voltam para o rádio. O rádio mostra o indicativo da estação DMR (pela
  consulta ao RadioID), ou o DMR ID dela enquanto o nome ainda não é conhecido.
* Um talkgroup por vez. Chamadas em outros talkgroups e chamadas privadas não passam para o rádio.

## Passo a passo

### 1. Configure o DMR primeiro

O modo cruzado usa os ajustes do DMR: DMR ID, rede, senha e a frequência do hotspot. Confira se o
hotspot entra na rede DMR em *DMR Mode* antes de seguir (a tela mostra *CONECTADO*).

!!! note
    O modo *relé ESP-NOW* (um segundo hotspot sem login próprio) não é suportado: o modo cruzado precisa
    do seu próprio login na rede DMR.

### 2. Coloque o rádio em DN

No rádio Yaesu:

* sintonize um canal na **frequência do hotspot** (a mesma frequência de RX e TX, simplex);
* aperte a tecla **D/X** ou **MODE** até o display mostrar **DN** (nem VW, nem FM);
* coloque o **DG-ID em 00** (ou desligue o DG-ID).

O GPS do rádio pode ficar ligado. O Wires-X não é usado.

### 3. Escolha o modo

* **Tela:** aperte o knob, escolha *Modo* e depois *C4FM > DMR*.
* **Página web:** *Modos cruzados, C4FM to DMR* e depois *Make C4FM to DMR the active mode*. O seletor *Modo
  ativo* do painel também funciona.
* **Console:** `mode ysf2dmr` (ou `xmode on`).

A escolha fica salva depois de reiniciar. Voltar para o DMR (`mode dmr`) mantém o login DMR; qualquer
outro modo sai da rede DMR, como antes.

### 4. Escolha o talkgroup

* **Tela:** aperte o knob, escolha *Talkgroup C4FM > DMR* e depois um dos seus talkgroups favoritos do
  DMR ou *Digitar um número*.
* **Página web:** *C4FM to DMR, DMR talkgroup*: digite o número e aperte *Use this talkgroup*, ou *Use*
  ao lado de um dos seus favoritos.
* **Console:** `xmode tg 91`.

O talkgroup fica salvo. Com o modo ativo, o hotspot conecta o talkgroup na rede na hora (uma chamada
curta, igual ao item *Conectar TG* do menu), então você já ouve antes de falar. Ele é conectado de novo
a cada novo login na rede.

### 5. Fale

Aperte o PTT em DN. A tela mostra o seu indicativo, *TG 91* e RX. Solte o PTT: a chamada termina no DMR
ao mesmo tempo. As chamadas do talkgroup são enviadas para o rádio (TX na tela).

## Ajustes

Nível de TX, tempo de espera e desvio baixo são os de *YSF Mode, YSF Settings*: neste modo o modem
trabalha em C4FM. O color code, o DMR ID e a rede são os de *DMR Mode*.

## Solução de problemas

| O que você vê | Por quê, e o que fazer |
|---|---|
| *O rádio não está em DN* | O rádio está mandando VW (FR) ou modo V/D 1. Coloque em DN. |
| Nada vai para a rede, aviso *nenhum talkgroup escolhido* | Escolha um talkgroup (passo 4). |
| Aviso *rede DMR não conectada* | O login DMR caiu: veja [Problemas de login](networks.md#login-problems). |
| Você não ouve nada do talkgroup | Confira se o talkgroup tem tráfego. No BrandMeister um talkgroup dinâmico cai depois de 15 minutos sem chamada do hotspot: escolha de novo, ou deixe ele estático no SelfCare. |
| As outras estações ouvem a chamada cortada no começo | O primeiro meio segundo pode se perder enquanto a rede conecta o talkgroup. Espere um pouco depois de escolher. |

A página web *C4FM to DMR* e o comando `xmode` no console mostram os contadores: chamadas em cada
sentido, quadros que não eram DN, chamadas em outros talkgroups e descartes da fila.

## Mais três modos cruzados: DMR para YSF, NXDN para DMR e DMR para NXDN

!!! tip "Por PD2EMC"
    Estes três modos cruzados foram escritos por Einstein **PD2EMC** para o firmware original, em cima do
    código C4FM para DMR desta edição, e trazidos para a Community Edition com agradecimento. Eles não estão
    na BrandMeister Edition. Foram conferidos bit a bit num computador com 65 câmbios gravados; nesta edição
    ainda não foram testados no ar. Se você experimentar um, conte para nós em [Ajuda](help.md).

Os três funcionam como o C4FM para DMR: os bits de voz passam de um formato para o outro (DMR, YSF DN e
NXDN usam todos AMBE+2), sem vocoder e sem perda de qualidade. Escolha no menu web *Modos cruzados*, na tela
em *Modo* ou no console (`mode dmr2ysf`, `mode nxdn2dmr`, `mode dmr2nxdn`). A memória deles vem da PSRAM na
primeira vez que o modo começa; desligados, não ocupam memória interna.

| Modo cruzado | Seu rádio | Rede | O que você ajusta |
|---|---|---|---|
| **DMR para YSF** | DMR, slot 2 | O refletor YSF do *Modo YSF* | O refletor (a mesma lista da página YSF) |
| **NXDN para DMR** | NXDN | O seu login na rede DMR (como no C4FM para DMR) | O talkgroup DMR (lista de talkgroups do BrandMeister com *Usar*) |
| **DMR para NXDN** | DMR, slot 2 | O refletor NXDN do *Modo NXDN* | O refletor e o seu ID NXDN |

**DMR para YSF.** Chame qualquer talkgroup no slot 2: a chamada vai para o refletor YSF com o seu
indicativo. As chamadas do refletor voltam para o seu rádio como chamada de grupo no último talkgroup que
você chamou (TG 9 até lá). O hotspot não faz login na rede DMR enquanto este modo roda. Quem fala no
refletor em VW (FR) não pode ser repassado: a página conta como *Quadros do refletor fora do DN*.

**NXDN para DMR.** O rádio NXDN fala no talkgroup DMR escolhido na página, com o seu ID DMR, no slot 2. O
talkgroup que o seu rádio NXDN chama é aquele em que ele ouve as chamadas DMR. As estações DMR chegam ao
rádio com o ID DMR delas como ID NXDN quando cabe (1 a 65519), senão 65519. Precisa de login direto na rede
DMR: não funciona num hotspot que recebe o DMR pela UniversalMesh.

**DMR para NXDN.** Escolha o refletor NXDN na página e chame qualquer talkgroup no slot 2: a chamada vai
para o refletor com o seu ID NXDN (por padrão o seu ID DMR quando cabe, senão 65519; dá para trocar na
página). O refletor volta no último talkgroup que você chamou (TG 9 até lá). Sem login DMR enquanto roda.

O player web toca todos eles, nos dois sentidos.

## Créditos

A ideia e o fluxo das chamadas seguem o **YSF2DMR** de Jonathan Naylor G4KLX e Andy Uribe CA6JAU
(MMDVM_CM). O código deste firmware é novo; o MMDVM_CM foi usado para conferir a disposição dos bits e
para gerar os vetores de teste.

DMR para YSF, NXDN para DMR e DMR para NXDN são de Einstein **PD2EMC** (upstream edbaef6, bae398a e cf0e119).
