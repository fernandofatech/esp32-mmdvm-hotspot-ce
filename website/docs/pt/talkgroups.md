# Talkgroups

Com um rádio de canal único, trocar de talkgroup significava discar 4000 para derrubar o antigo e
só então transmitir no novo. Esta edição deixa o **hotspot** fazer isso.

## Conectar um talkgroup

| Onde | Como |
|---|---|
| Tela | Vá em **TALKGROUPS** (botão 2 / girar o knob), **aperte** para escolher, gire para mover, **aperte** de novo para conectar |
| Página web | *DMR Mode → Talkgroups*: aperte **Link** em um favorito, digite um número ou navegue pela lista |
| Console | `tg 91` |

O hotspot envia uma chamada curta (cerca de um segundo, sem áudio) para o talkgroup, exatamente como
transmitir nele pelo rádio, e a rede o adiciona como talkgroup dinâmico. Outras pessoas nesse
talkgroup podem ver seu indicativo por um instante.

## Desconectar todos os talkgroups (4000)

| Onde | Como |
|---|---|
| Tela | **Segure o botão 2** em qualquer tela |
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
`api.brandmeister.network`, então o hotspot não guarda cópia na memória. Escolha um país, ou busque
por nome ou número, e depois **Link** ou **★**.

!!! note "Nota"
    Alguns talkgroups regionais não estão na lista pública da BrandMeister. Digite o número deles.
    Outras redes não têm lista pública: use números e favoritos.

## Refletores XLX

Em um refletor XLX, uma chamada privada para **4001–4026** seleciona o módulo A–Z e 4000 desconecta;
depois fale no TG 9, time slot 2. `tg 4001` conecta o módulo A pelo hotspot.
