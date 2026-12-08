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
* **Página web:** *Modes, C4FM to DMR* e depois *Make C4FM to DMR the active mode*. O seletor *Modo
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

## Créditos

A ideia e o fluxo das chamadas seguem o **YSF2DMR** de Jonathan Naylor G4KLX e Andy Uribe CA6JAU
(MMDVM_CM). O código deste firmware é novo; o MMDVM_CM foi usado para conferir a disposição dos bits e
para gerar os vetores de teste.
