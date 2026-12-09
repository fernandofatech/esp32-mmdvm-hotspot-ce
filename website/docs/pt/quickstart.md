---
description: "Coloque um hotspot ESP32 MMDVM no ar em poucos minutos: instale o firmware pelo navegador, conecte ao Wi-Fi, informe indicativo e DMR ID e escolha a rede."
---

# Primeiros passos

Do hotspot novo até o primeiro QSO, passo a passo. Leva uns 20 minutos. Cada passo tem o link para a
página com todos os detalhes, caso você precise.

## O que você precisa

* O hotspot: um ESP32 com uma placa MMDVM_HS e uma tela (veja [Monte o seu](hardware.md)), ou um
  hotspot de bolso pronto.
* Um **rádio digital** na faixa de 70 cm: DMR (a maioria dos HTs baratos), Yaesu C4FM, D-Star, P25 ou
  NXDN.
* Uma **licença de radioamador** e o seu indicativo. Hotspot transmite, então a licença é obrigatória.
* Um **DMR ID** para DMR, P25 e NXDN: é grátis no [RadioID.net](https://radioid.net). Pode levar um dia
  para chegar. YSF, FCS e D-Star só precisam do indicativo.
* Um computador com Chrome ou Edge (para instalar) e uma rede Wi-Fi (a de casa ou a do celular).

## 1. Instale o firmware

Ligue o hotspot no computador com um cabo USB e abra o
[Instalador online](web-installer.md). Escolha o firmware, aperte **Install** e espere cerca de um
minuto. Não tem nada para baixar nem compilar.

Outros jeitos (linha de comando, manter o firmware de fábrica): [Instalar](install.md).

## 2. Conecte no Wi-Fi

Sem nenhuma rede conhecida por perto, o hotspot abre o próprio Wi-Fi, **`MMDVM-Setup`** (senha
`mmdvm1234`). Entre nele pelo celular: a página de configuração abre sozinha. Faça login com
**admin / pi-star**, **troque essa senha na hora** e depois adicione o seu Wi-Fi em *WiFi Config*. Dá
para guardar até 6 redes, por exemplo a de casa e a do roteador do celular.

O instalador online também pode mandar o Wi-Fi e os outros ajustes logo depois de instalar: veja
[Primeira configuração](setup.md).

## 3. Seu indicativo, ID e frequência

Na página web do hotspot (`http://esp32-mmdvm.local`, ou o endereço IP que aparece na tela):

* **Indicativo** e **DMR ID** (*DMR Mode*).
* **Frequência**: uma só frequência para RX e TX (simplex), dentro da parte de hotspot ou digital do
  plano de faixa de 70 cm do seu país. Fique longe das entradas de repetidoras e de 435 a 438 MHz
  (satélites). Na dúvida, pergunte ao seu radioclube.
* **Color code 1** está ótimo para começar.

## 4. Escolha uma rede

O DMR é o modo padrão. Escolha um master em *DMR Mode → DMR Network*: a porta e a senha pública são
preenchidas para você.

* **BrandMeister** (a maior): escolha o master do seu país e defina uma senha de hotspot no
  [SelfCare](https://brandmeister.network) (*Hotspot Security*); depois digite a mesma senha no
  hotspot.
* **TGIF, FreeDMR, ADN, DMR+, SystemX** ou um **refletor XLX**: veja [Redes](networks.md).

Salve. Depois de reiniciar, a tela mostra **CONECTADO** e as barras ficam verdes.

## 5. Programe o seu rádio

Para DMR, crie um canal:

| Campo | Valor |
|---|---|
| Frequência de RX e TX | a frequência do hotspot (a mesma nas duas) |
| Color code | 1 (o do hotspot) |
| Time slot | **2** |
| Contato | TG 91 (mundial) ou o talkgroup do seu país, como chamada de grupo |
| Lista de grupos de recepção | os talkgroups que você quer ouvir |

Quase todo mundo que usa hotspot também cria um contato de chamada privada **9990** (Parrot, o teste de
eco do BrandMeister) e uma chamada privada **4000** (desconectar).

Para os outros modos (C4FM, D-Star, P25, NXDN) veja [Modos de voz](voice-modes.md): cada um tem a sua
tabelinha.

## 6. Faça a primeira chamada

1. Escolha o contato do Parrot (chamada privada 9990) e aperte o PTT por alguns segundos: fale o seu
   indicativo.
2. Solte. Um instante depois a rede toca a sua voz de volta. Se você se ouviu, o rádio, o hotspot e a
   rede estão funcionando.
3. Agora escolha um talkgroup e escute primeiro. Aperte o PTT, espere meio segundo e fale.

A tela mostra quem está falando, o nome e o país pelo RadioID, e o talkgroup:

![Chamada](../assets/screens/tft-call.png){ width="480" }

## 7. Use o knob

Aperte o knob para abrir o menu; gire para mover; segure para voltar.

* **Talkgroups**: favoritos, todos os talkgroups do BrandMeister por região, ou digite um número.
  Conectar por aqui não precisa programar nada no rádio.
* **Desconectar TG (4000)**: derruba os talkgroups dinâmicos, sem discar 4000 no rádio.
* **Modo**: DMR, YSF, P25, NXDN, D-Star, C4FM > DMR ou desligado.

Todas as telas estão em [Telas](screens.md).

## E agora

* Experimente outro modo: [Modos de voz](voice-modes.md).
* Cuide dos seus talkgroups no BrandMeister: [Talkgroups](talkgroups.md).
* Alguma coisa não funciona: [Solução de problemas](troubleshooting.md) e [Ajuda](help.md).
