# Redes

Todas as redes abaixo falam o mesmo protocolo **Homebrew (MMDVM)**, então o hotspot se conecta a
todas da mesma forma: só mudam o host, a porta, a senha e as opções. Na página web
(*DMR Mode → DMR Network*) escolha um master da lista e a porta e a senha pública são preenchidas
para você.

| Rede | Porta | Senha | Opções (RPTO) | Observações |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Pessoal: *SelfCare → Hotspot Security* | Não usadas: defina os talkgroups estáticos no SelfCare | Escolha o master do seu país (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Pessoal: *tgif.network → User Security* | Não usadas | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Itália: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | As opções têm suporte completo. |
| **ADN Systems** | 62031 | `passw0rd` | Mesma sintaxe da FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Os masters são informados por endereço IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Refletores XLX** | **62030** | `passw0rd` | Não usadas | Informe o IP do refletor como servidor personalizado. |

Fontes: a [lista de hosts DMR do Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), os sites
das redes e o código do [DMRGateway](https://github.com/g4klx/DMRGateway). Os hosts mudam: se um
master parar de responder, consulte a página da própria rede.

## Master de reserva

*Fallback server* recebe um segundo master **da mesma rede**. Depois que as tentativas de login no
primeiro falham, o hotspot passa para o segundo e registra isso no log. Deixe vazio para ficar em um só.

## Opções (RPTO) { #options-rpto }

O campo *Options* é enviado após o login, exatamente como digitado (no máximo 255 caracteres). É por
ele que FreeDMR, ADN, DMR+ e SystemX definem talkgroups estáticos, o refletor padrão, o idioma dos
anúncios de voz e mais. BrandMeister e TGIF o ignoram.

Exemplo para FreeDMR, TG 91 estático no slot 2, apenas um talkgroup de cada vez, temporizador de 10 minutos:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problemas de login { #login-problems }

Quando o master recusa o hotspot, ele responde *NAK*; o console (`diag`) e o log dizem em qual
etapa, e o que isso costuma significar:

| Recusado em | Causa usual |
|---|---|
| Login | O DMR ID (ou ID + ESSID) não é conhecido ou não é permitido nesta rede |
| Password | Senha do hotspot errada. BrandMeister e TGIF usam a senha pessoal da página de self-care deles, não a senha da sua conta |
| Configuration | Este ID já está conectado em outro hotspot: dê a cada hotspot o seu próprio ESSID |
| Running | O master derrubou a sessão: muitas vezes o mesmo ID fez login em outro lugar |
| No answer | O host está errado, fora do ar ou bloqueado pela sua internet: não é problema de senha |
