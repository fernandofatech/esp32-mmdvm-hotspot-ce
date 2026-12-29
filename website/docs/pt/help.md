# Ajuda e perguntas frequentes

## Onde perguntar

| Você quer | Vá para |
|---|---|
| Fazer uma pergunta, compartilhar uma dica | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| Relatar algo que não funciona | [Novo issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| Sugerir um recurso | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| Mostrar a sua montagem | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| Relatar um problema de segurança | [Aviso privado](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

Qualquer idioma é bem-vindo. Anexar a saída do `diag` (console USB, ou **Run diag** no
[instalador online](web-installer.md)) responde à maioria das dúvidas de uma só vez.

Para relatar um problema, anexe o arquivo de suporte: **Informações → Status do sistema → Diagnóstico → Baixar arquivo de suporte** (ou `support` no console). Ele tem a versão, `diag`, `stats`, as configurações e o log recente, sem nenhuma senha ([Diagnóstico](diagnostics.md)).

## Perguntas frequentes

??? question "Quais redes DMR são suportadas?"
    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX (FreeSTAR) e refletores XLX:
    todas falam o mesmo protocolo Homebrew. A BrandMeister é a mais testada no ar até agora;
    relatos das outras redes são muito bem-vindos. Veja [Redes](networks.md).

??? question "Este é o firmware oficial?"
    Não. É uma edição da comunidade construída sobre o trabalho de PD2EMC e PD8JO, que não são
    responsáveis por ela. Problemas desta edição vão para os nossos issues, não para eles.

??? question "Como abro o painel web sem saber o endereço IP?"
    Aperte o knob → *Web page (QR code)* e aponte a câmera do celular para a tela. O endereço também
    está na página Status (gire o knob) e em `http://<hostname>.local/`.

??? question "A tela está escura depois de ligar"
    Gire ou aperte o knob: a tela pode estar apagada (menu → *Screen off*) ou em repouso (*Screen timeout*).
    As versões anteriores à atualização do knob também podiam ficar escuras depois de uma partida a frio
    até o próximo ciclo de energia: atualize o firmware. Se a tela ficar preta com o hotspot
    funcionando, veja [Solução de problemas](troubleshooting.md) (corrigido na v2026.12.07.3).

??? question "Como atualizo o firmware?"
    Pelo próprio hotspot, sem computador: aperte o knob → *Firmware update*, ou a página web
    *Firmware*, ou `update install` no console. Veja [Atualização](update.md).

??? question "A página web pode ficar no meu idioma?"
    Pode: inglês, espanhol, português, italiano, francês, japonês, holandês e chinês simplificado. Use o seletor no canto superior
    direito de cada página; por padrão ela segue o idioma do navegador.

??? question "Como troco entre o Wi-Fi de casa e o do celular?"
    Salve os dois (web *WiFi Config*, `wifi add` no console ou o instalador). Na rua o hotspot
    acha sozinho o que estiver ao alcance; para forçar um, aperte o knob → *Wi-Fi networks* e
    aperte a rede.

??? question "Vai funcionar com o meu rádio?"
    Com qualquer rádio DMR (Tier II). Programe um canal simplex com a frequência do hotspot, o
    mesmo color code e o **time slot 2**.

??? question "Simplex ou duplex? Qual time slot?"
    As placas suportadas são simplex (MMDVM_HS com um ADF7021), então o hotspot trabalha no time
    slot 2.

??? question "E D-Star, YSF, P25 e NXDN?"
    YSF (System Fusion), D-Star, P25 e NXDN funcionam: escolha um como modo ativo na tela, na página web
    ou no console, e escolha um refletor ou talkgroup (veja [YSF](networks.md#ysf-system-fusion),
    [D-Star](networks.md#d-star), [P25](networks.md#p25) e [NXDN](networks.md#nxdn)). Um modo fica ativo
    por vez e a troca não precisa reiniciar.
    A parte de rede dos quatro modos foi testada; chamadas de um rádio YSF, D-Star, P25 ou NXDN ainda
    não foram testadas no ar, então relatos são bem-vindos.

??? question "Como troco os talkgroups sem o rádio?"
    Na tela (página TALKGROUPS), na página web, ou com `tg 91` no console. Para soltar tudo,
    aperte o knob → *Disconnect TG (4000)*. Veja [Talkgroups](talkgroups.md).

??? question "Vinculei um talkgroup e ele ficou mudo depois de um tempo"
    Talkgroups dinâmicos expiram depois de um tempo sem você transmitir neles (a rede decide
    quanto). Vincule de novo, ou torne-o estático na página de autogestão da rede.

??? question "Posso voltar ao firmware de fábrica?"
    Sim: [instalador online](web-installer.md) → *Factory firmware*. Ou mantenha os dois
    instalados e alterne com `tools/slot.py` ([Instalação](install.md#3-keep-the-factory-firmware-dual-boot)).

??? question "Perco as minhas configurações ao atualizar?"
    Não, desde que você não escolha *Erase device*. A atualização web (*Firmware*) e o
    `write_flash 0x10000 <board>-app.bin` mantêm as configurações.

??? question "Ele pode usar o hotspot do meu celular?"
    Pode: salve-o como uma das seis redes Wi-Fi. No iPhone, ative *Maximise Compatibility*
    (2,4 GHz). O hotspot tenta as redes salvas em ordem.

??? question "Tenho dois hotspots com o mesmo DMR ID"
    Dê um ESSID diferente a cada um (`set essid 1`, `set essid 2`); caso contrário, a rede derruba
    um deles.

??? question "Qual frequência devo usar?"
    Uma permitida para hotspots pelo plano de bandas do seu país, longe das entradas de
    repetidoras e dos segmentos de satélite. Pergunte à sua sociedade nacional se tiver dúvida.

??? question "Quanto dura a bateria?"
    Depende da bateria e do uso. O perfil `balanced` (padrão) e uma tela mais fraca ajudam;
    veja [Energia e bateria](power.md).

??? question "Posso vender hotspots com este firmware?"
    Não sem o consentimento por escrito de PD2EMC e PD8JO: a licença é não comercial. Veja
    [Créditos e licença](credits.md).

Ainda travado? Veja [Solução de problemas](troubleshooting.md) e [Diagnóstico](diagnostics.md), depois
pergunte em [Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a).
