---
description: "Modos cruzados no ESP32 MMDVM Hotspot CE: um rádio Yaesu C4FM em DN num talkgroup DMR (C4FM > DMR), como funciona, o que não dá para fazer, e passo a passo."
---

# Modos cruzados

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-pt.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-pt.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajuste rápido</p>
<div class="ce-quick__item"><span>Frequência</span><strong>434,000 MHz</strong><small>simplex, padrão do hotspot</small></div>
<div class="ce-quick__item"><span>Acesso do rádio</span><strong>DN · DG-ID 00</strong><small>só modo DN, não VW</small></div>
<div class="ce-quick__item"><span>Sua identidade</span><strong>DMR ID</strong><small>a do hotspot, do DMR Mode</small></div>
<div class="ce-quick__item"><span>Onde falar</span><strong>DMR TG</strong><small>um talkgroup DMR, por exemplo TG 91</small></div>
</div>

Um modo cruzado deixa um rádio de um modo falar na rede de outro. Este hotspot tem um:
**C4FM > DMR**, um rádio Yaesu System Fusion num talkgroup DMR. O guia completo, com solução de
problemas e contadores, é [Rádio C4FM em talkgroups DMR](../crossmode.md); esta página é a visão geral.

## O que é { #what-it-is }

Num Pi-Star o mesmo trabalho é feito pelo YSF2DMR, um programa de Jonathan Naylor G4KLX e Andy Uribe
CA6JAU (a coleção MMDVM_CM). Ele funciona porque o C4FM em modo **DN** (modo V/D 2) e o DMR levam o
mesmo codec de voz, o AMBE+2, com correção de erros e estrutura de quadros diferentes. O hotspot passa
os bits de voz de um formato para o outro: o áudio nunca é decodificado, então não há perda de qualidade
e não precisa de chip vocoder. O código deste firmware é novo; o MMDVM_CM foi usado para conferir a
disposição dos bits e para gerar os vetores de teste.

Modos com codecs diferentes não podem ser ligados desse jeito. O C4FM **VW** (full rate, IMBE)
precisaria de um chip vocoder para virar DMR, então o hotspot não converte, e também não liga ao DMR o
D-STAR (AMBE), o P25 (IMBE) nem o M17 (Codec 2).

| Modo cruzado | Neste hotspot | Observações |
|---|---|---|
| C4FM (DN) > talkgroup DMR | **Sim** | Um talkgroup por vez, TS2, chamadas de grupo, o login DMR do hotspot |
| C4FM (VW) > DMR | Não | Codec diferente: a tela pede para colocar o rádio em DN |
| Rádio DMR > refletor YSF (DMR2YSF) | Não | Não está neste firmware |
| DMR > NXDN, YSF > NXDN, DMR > P25 e outros | Não | Não estão neste firmware |
| D-STAR ou DMR num refletor XLX | Não é um modo cruzado | Cada rádio usa o próprio modo. Alguns refletores XLX juntam usuários D-STAR, DMR e YSF do lado deles; isso é trabalho do refletor, não do hotspot |

## Compatibilidade { #compatibility }

* **Rádios:** qualquer rádio Yaesu System Fusion que transmita em **DN**. Veja a lista de rádios na
  [página do C4FM](c4fm.md#compatibility).
* **Redes:** a rede DMR em que o hotspot já entra: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ (veja
  [Redes](../networks.md)). Não suportado: o *relé ESP-NOW* (um segundo hotspot sem login próprio).
* **O que chega ao rádio:** as chamadas no talkgroup escolhido. Chamadas em outros talkgroups e chamadas
  privadas não passam para o rádio. O rádio mostra o indicativo da estação DMR (pela consulta ao
  RadioID), ou o DMR ID dela enquanto o nome ainda não é conhecido.
* **Identidade:** as suas chamadas saem com o DMR ID do hotspot (o de *Modo DMR*).

!!! warning "Testado no ar só pela metade"
    DMR para C4FM foi testado no ar (TG 91 do BrandMeister para um rádio C4FM). C4FM para DMR a partir
    de um rádio Yaesu de verdade ainda não foi testado no ar. Se você experimentar, conte na
    [Ajuda](../help.md).

## Usando no hotspot { #using-it-on-the-hotspot }

Primeiro faça o DMR funcionar: o modo cruzado usa o DMR ID, a rede, a senha e o color code de *Modo
DMR*. A tela precisa dizer *CONECTADO* no DMR antes de você seguir.

**Na tela**

1. Aperte o knob → *Modo: ...* → *C4FM > DMR*.
2. Aperte o knob → *Talkgroup C4FM > DMR*: escolha um dos seus favoritos do DMR ou *Digitar um número*.
   A página passa a mostrar *Talkgroup 91 - rádio em DN* (com o seu número), e o hotspot conecta o
   talkgroup na hora.

**Na página web**

1. *Modos → C4FM para DMR* → *Tornar C4FM para DMR o modo ativo*.
2. *Talkgroup DMR*: digite o número e aperte *Usar este talkgroup*, ou *Use* ao lado de um favorito.
3. O cartão *Estado do modo cruzado* mostra o talkgroup, a rede DMR e os contadores.

**No console serial**

```text
xmode tg 91        talkgroup 91 (salvo, conectado na hora quando o modo está ativo)
mode ysf2dmr       muda para C4FM > DMR (ou: xmode on)
xmode              talkgroup, estado da rede DMR e contadores
mode dmr           volta para o DMR, o login DMR continua de pé
```

Nível de TX, tempo de espera e desvio baixo vêm de *Modo YSF → Ajustes do YSF*, porque neste modo o
modem trabalha em C4FM.

## Configurando o rádio { #setting-up-the-radio }

Qualquer rádio Yaesu C4FM, com este exemplo completo para os padrões do hotspot:

| Ajuste | Valor |
|---|---|
| Frequência | 434,000 MHz, simplex (sem shift) |
| Modo | **DN** (aperte a tecla D/X ou MODE até o display mostrar DN; nem VW, nem FM) |
| DG-ID | 00 para TX e RX (ou DG-ID desligado) |
| Potência | o nível mais baixo |
| Wires-X | não é usado |

Depois aperte o PTT: a tela mostra o seu indicativo, *TG 91* e RX. Quando você solta o PTT, a chamada
DMR termina no mesmo instante. Os passos detalhados no rádio para FT5D, FT3D e FTM-300D estão na
[página do C4FM](c4fm.md#setting-up-the-radio).

## Para ir mais fundo { #go-deeper }

* [Rádio C4FM em talkgroups DMR](../crossmode.md): o guia completo, solução de problemas e contadores.
* [MMDVM_CM (YSF2DMR e os outros programas de modo cruzado)](https://github.com/juribeparada/MMDVM_CM)
  de CA6JAU e G4KLX.
* [Modos de voz](../voice-modes.md) e [Redes](../networks.md) neste site.
