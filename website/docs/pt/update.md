# Atualização

O hotspot se atualiza sozinho a partir das [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
deste projeto: sem computador e sem arquivo para baixar. Ele precisa de internet no Wi-Fi.

## Canais: estável e beta {#canais-estavel-e-beta}

| Canal | O que você recebe | Formato da versão |
|---|---|---|
| **Estável** (padrão) | Versões já testadas no ar por mais gente. Recomendado para todos. | `v2026.12.08.2` |
| **Beta** | Versões de teste com as novidades, publicadas antes de virarem estáveis. Versões estáveis mais novas também aparecem aqui. | `v2026.12.09.1-beta` |

O canal só decide qual versão o hotspot oferece como *a atualização*. Você sempre pode instalar à
mão qualquer versão da lista, de qualquer canal.

Troque o canal no knob (primeira linha da página de atualização), na página web (*Canal de
atualização*) ou no console (`update channel beta`). Um build beta já começa no canal beta.

!!! tip "Achou um problema numa beta?"
    Abra uma [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) com a versão
    (por exemplo *v2026.12.09.1-beta*) e o que aconteceu. Voltar para a estável leva um minuto
    (veja abaixo).

## Pelo knob

Menu → **Atualizar firmware**. A página mostra:

- a versão do hotspot e a situação (*Atualizado*, *Atualização disponível: vX*, ...);
- **Canal: Estável / Beta**, a primeira linha: aperte para trocar;
- as versões que o GitHub tem para esta placa, da mais nova para a mais antiga, cada uma com
  *estável* ou *beta* e *instalada*, *mais nova* ou a data.

Gire até uma versão e aperte: a dica muda para *APERTE DE NOVO PARA INSTALAR vX*. Aperte de novo.
O hotspot reinicia, baixa a versão logo depois de ligar (cerca de um minuto, *não desligue*) e
reinicia de novo já nela.

Quando há uma atualização esperando, o próprio item do menu avisa *Firmware update: vX ready*.

## Voltar para uma versão anterior (rollback) {#rollback}

Escolha uma versão mais antiga na mesma lista (knob, página web ou `update install <versão>`). Ela
é instalada do mesmo jeito que uma atualização. Os ajustes ficam.

!!! note "Versões anteriores à v2026.12.08.2"
    Elas não têm canais nem a lista de versões. Se você voltar para uma delas, a atualização dela
    leva para a versão **estável** mais nova; para uma beta ou outra versão use o
    [instalador online](web-installer.md) sem apagar.

## Pela página web

*Menu → System → Firmware*. O cartão **ESP32 firmware** mostra a versão, o seletor **Canal de
atualização** e a versão mais nova do canal (*Check now* pergunta de novo ao GitHub). *Install the
update and restart* instala. **Escolher uma versão (voltar versão)** lista todas as versões com um
botão *Instalar*. A página acompanha o progresso e recarrega quando o hotspot volta.

*Other update options* mantém os caminhos antigos: enviar um arquivo `.bin`, instalar o firmware
original de PD2EMC & PD8JO ou (ETH-Elite) a imagem de fábrica.

## Pelo console

```text
update                    # situação: este build, canal, mais nova do canal
update check              # perguntar ao GitHub agora
update list               # todas as versões desta placa, estáveis e beta
update channel stable     # ou: update channel beta
update install            # a versão mais nova do canal
update install v2026.12.07.4   # exatamente esta versão (mais nova ou mais antiga)
```

## Pelo navegador

O [instalador online](web-installer.md) tem um seletor de **Versão**: estável mais nova
(recomendada), beta mais nova, versões anteriores e o build de desenvolvimento. Não apague se
quiser manter seus ajustes.

## Qual versão eu tenho?

A versão (por exemplo *v2026.12.08.2*) aparece em letra grande toda vez que o hotspot liga, no
canto inferior esquerdo dos menus do knob, em *Menu → Créditos*, no rodapé de todas as páginas web
e com `version` no console serial. Informe-a quando relatar um problema.

## O que acontece, e o que é seguro

- **Ele reinicia antes.** O HTTPS precisa de memória interna que um hotspot ligado há horas já
  não tem num pedaço só (era o erro *Download failed (HTTP -5)*). Então o hotspot guarda o pedido,
  reinicia e baixa logo depois de ligar, antes de a rede DMR e o modem ocuparem essa memória.
  Depois reinicia na versão nova.
- O firmware é gravado no **outro** slot de aplicação; o que está rodando fica intacto até o novo
  estar completo e conferido. Um download que falha ou é interrompido não muda nada: o hotspot liga
  normalmente com a versão que tinha e mostra o motivo. Tente de novo.
- Um arquivo feito para outra placa é recusado antes de gravar qualquer coisa (*Wrong firmware*).
- Os ajustes (Wi-Fi, indicativo, rede, favoritos) ficam.
- Builds feitos do seu próprio código mostram `dev` e veem qualquer release como mais nova.

!!! warning "Dual boot com o firmware de fábrica"
    Se você mantém o firmware do vendedor no primeiro slot e roda este no segundo
    ([Instalação → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), uma atualização
    grava no primeiro slot e **substitui o firmware de fábrica**. Guarde o backup completo
    (`read_flash 0 ALL`): com ele você sempre pode gravar o firmware de fábrica de volta, ou
    restaurá-lo pelo [instalador online](web-installer.md).

## Números de versão

`vANO.MÊS.DIA.N`: a data da release e o número dela no dia. Uma beta acrescenta `-beta` (`-beta.2`
para uma segunda). O mesmo número sem `-beta` é mais novo que a beta: a beta virou estável. As
releases saem com o envio de uma tag; o CI compila as duas placas, publica as betas como
pré-lançamento e atualiza a lista de versões do instalador.

## Outros jeitos

- **Instalador no navegador:** instale de novo e escolha *não* apagar: os ajustes ficam.
- **Arquivos da release:** `esptool write_flash 0x10000 <placa>-app.bin`.
