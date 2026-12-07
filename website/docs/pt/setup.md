# Primeira configuração

O hotspot precisa de quatro coisas: uma rede Wi-Fi, seu indicativo e DMR ID, uma frequência, e uma
rede DMR com a senha dela. Escolha o jeito de que você mais gosta.

=== "Celular (rede de configuração)"

    1. Sem nenhum Wi-Fi conhecido ao alcance, o hotspot abre a própria rede **`MMDVM-Setup`**
       (senha `mmdvm1234`).
    2. Conecte-se a ela com o celular: a página de configuração abre sozinha (ou acesse `http://192.168.4.1`).
    3. Entre com **admin / pi-star** e troque essa senha imediatamente
       (*Administration*).
    4. Adicione seu Wi-Fi em *WiFi Config*: até 6 redes, por exemplo a de casa e o hotspot do seu celular.
       O hotspot tenta em ordem (slot 0 primeiro) e só abre o `MMDVM-Setup` de novo quando nenhuma
       delas responde.

=== "Computador (console USB)"

    Abra qualquer terminal serial a **115200 baud** (Serial Monitor do Arduino, `screen`, PuTTY,
    `tools/console.py`) e digite:

    ```text
    wifi add "Home WiFi" homepassword
    wifi add "My Phone" phonepassword
    set callsign N0CALL
    set id 1234567
    set essid 1
    set rx 433050000
    set tx 433050000
    set cc 1
    set server 2001.master.brandmeister.network
    set password your-hotspot-password
    reboot
    ```

    Nada secreto é exibido de volta: `get password` só informa se há uma senha definida.

=== "Interface web"

    Quando o hotspot estiver no seu Wi-Fi, abra `http://esp32-mmdvm.local` (ou o endereço IP dele,
    mostrado na tela) e vá em *Hotspot Config* e *DMR Mode*.

## As configurações, uma a uma

| Configuração | O que informar |
|---|---|
| Callsign | Seu indicativo licenciado |
| DMR ID | Seu ID de 7 dígitos do [radioid.net](https://radioid.net) |
| ESSID | `0` para nenhum, ou `1`–`99`: a rede enxerga `ID × 100 + ESSID` (9 dígitos). Use um ESSID diferente para cada hotspot que você tiver. |
| Frequência de RX / TX | Em Hz, por exemplo `433050000`. Um hotspot simplex usa o mesmo valor nas duas. Use uma frequência de hotspot permitida no seu país e longe de entradas de repetidoras e de satélites. |
| Color code | Normalmente `1`. Precisa ser igual ao canal do seu rádio. |
| Server | Um master da sua rede: veja [Redes](networks.md) |
| Password | BrandMeister e TGIF: sua **senha de hotspot** pessoal, da página de self-care deles. Outras redes: a senha pública, preenchida para você na página web. |

## O rádio

Programe um canal no seu rádio com: a mesma frequência (simplex), o mesmo color code,
**time slot 2**, e um contato para o talkgroup que você quer (por exemplo TG 91, mundial). Adicione um
contato de chamada privada **4000** se quiser também desconectar talkgroups pelo rádio. Nesta edição
você também pode fazer isso pelo hotspot: veja [Talkgroups](talkgroups.md).

## A tela está de cabeça para baixo

As caixas comerciais montam o display dos dois jeitos. Gire pelo menu do knob
(*Rotate screen*), com `set flip 1` no console ou *Rotate screen 180°* no painel web. A mudança é imediata e continua após reiniciar.

## Idioma da tela e versão

Até você escolher um idioma (menu do knob → *Language*, ou `set lang` no console), a tela usa o
idioma do navegador com que você fez a primeira configuração. A versão do firmware aparece em letra
grande toda vez que o hotspot liga; os outros lugares onde ela aparece estão em
[Atualização](update.md#qual-versao-eu-tenho).
