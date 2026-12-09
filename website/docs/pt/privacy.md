---
title: Telemetria e privacidade
---

# Telemetria e privacidade

A partir da versão **v2026.12.08.7** o firmware envia um pequeno relatório anônimo para
`hotspot.moretes.com`. Esta página diz exatamente o que vai nele, o que nunca vai e como desligar.

## Para quê

- Contar quantos hotspots estão em uso.
- Ver quais versões, placas e redes o pessoal usa, para testar o que importa.
- Encontrar travamentos e corrigir.
- Contar quantas instalações e atualizações cada versão teve, para acompanhar a evolução da comunidade.

## Quando

Cerca de **um minuto depois que o hotspot liga** (logo depois de instalar ou atualizar o firmware) e depois
**a cada 6 horas**.

## O que é enviado

- Um **ID aleatório do aparelho**, criado no próprio hotspot (não é o endereço MAC).
- **Versão do firmware** e **placa**.
- **Tempo ligado** (uptime).
- Os **modos de voz** ativados.
- Os **nomes das redes** em uso, por exemplo BrandMeister.
- **Sinal do Wi-Fi**.
- **Memória livre**.
- O **idioma da tela** e o **nível da bateria** (placas com tela).
- O **motivo do último reinício** e **contadores de erro**.

## O que não é enviado

- Seu **indicativo** (a não ser que você ligue *Mostrar no mapa*, abaixo).
- Seu **ID DMR**.
- **Nomes ou senhas de redes Wi-Fi.**
- O **endereço IP** não é guardado. O servidor guarda só o que a CDN deduz dele: **país, estado, cidade** (com as
  coordenadas do centro da cidade) e a **operadora** de internet. Nada disso chega à pessoa.

## O mapa da comunidade

Todo hotspot com a telemetria ligada entra nos totais do [mapa da comunidade](map.md) e aparece lá
como um ponto anônimo, sem indicativo, no centro da **cidade** da conexão de internet, junto com os
outros hotspots da mesma cidade. Uma cidade é grande demais para dizer de quem é um hotspot, e por
isso esse nível dispensa pedir consentimento. As listas mostram também as **cidades** e as
**operadoras** mais usadas.

**Mostrar no mapa** é uma opção extra, **desligada de fábrica**. Ligada, ela acrescenta o seu
indicativo, e o hotspot passa a ficar na localização definida nas configurações do hotspot,
arredondada para cerca de **10 km** (ou na cidade da conexão, se nenhuma localização estiver
definida).

## Instalações e atualizações

O servidor conta, só como números:

- **instalações**: a primeira vez que um ID de aparelho aparece;
- **atualizações**: quando um ID já conhecido volta com outra versão do firmware;
- por **versão**, **país**, **operadora**, **placa** e **dia**.

Esses contadores não guardam o ID, e por isso continuam depois que um aparelho é esquecido. Eles
aparecem no [mapa da comunidade](map.md).

## Por que vem ligada

A comunidade do projeto combinou deixar a telemetria **ligada de fábrica**: ela só conta números,
não identifica ninguém e ajuda a decidir o que testar e corrigir. Quem preferir pode desligar a
qualquer momento, como explicado abaixo.

## Por quanto tempo os dados ficam guardados

**90 dias** depois do último relatório. Desligar a telemetria envia um último pedido de "esquecer",
e o servidor apaga o registro do aparelho.

## Como desligar

A telemetria vem **ligada de fábrica**. Desligue em qualquer um destes lugares:

- na página web do hotspot: **System > Network**, card **Statistics and map**;
- no console serial: `set telemetry 0`;
- no menu da tela, pelo knob: **Estatísticas: ligado/desligado** (e **Mostrar no mapa** logo abaixo).

## Ver o que seria enviado

No [console serial](console.md), o comando `telemetry` mostra exatamente o que o hotspot enviaria.

```
telemetry
```

## Dúvidas

Abra uma [issue no GitHub](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).
