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

## Um talkgroup de cada vez

Ative com a chave na página web ou `set single 1`. Quando o seu rádio chama um talkgroup diferente,
a chamada passa normalmente; quando você solta o PTT, o hotspot desconecta os outros (4000)
e conecta o novo de novo. Você sempre fica só no talkgroup que chamou por último.

A FreeDMR tem a mesma ideia embutida: `SINGLE=1` nas [opções](networks.md#options-rpto).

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

## Refletores XLX

Em um refletor XLX, uma chamada privada para **4001–4026** seleciona o módulo A–Z e 4000 desconecta;
depois fale no TG 9, time slot 2. `tg 4001` conecta o módulo A pelo hotspot.
