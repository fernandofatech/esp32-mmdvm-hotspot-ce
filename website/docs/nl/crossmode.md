# C4FM-portofoon op DMR-talkgroups

!!! tip "Op verzoek van gebruikers"
    Met de cross mode **C4FM > DMR** praat een Yaesu C4FM-portofoon (System Fusion) op een DMR-talkgroup,
    net als het programma YSF2DMR op een Pi-Star. De hotspot gebruikt het DMR-netwerk dat je al hebt ingesteld:
    BrandMeister, TGIF, FreeDMR of elke andere master uit [Netwerken](networks.md). Er is geen tweede login.

!!! warning "Half getest in de lucht"
    De conversie is op een computer bit voor bit getest tegen het referentieprogramma, in beide
    richtingen. In de lucht werkt **DMR naar C4FM**: verbindingen van TG 91 op BrandMeister kwamen als C4FM
    uit de hotspot, zonder codecfouten. **C4FM naar DMR** (een echte Yaesu-portofoon die praat) is nog niet
    in de lucht getest. Probeer je het, laat ons dan weten hoe het ging via [Hulp](help.md).

## Hoe het werkt

DMR en C4FM in **DN** (digital narrow, V/D-mode 2) gebruiken dezelfde spraakcodec (AMBE+2). De hotspot
verplaatst alleen de spraakbits van het ene radioformaat naar het andere. De audio wordt dus niet
gedecodeerd en opnieuw gecodeerd, en er gaat geen kwaliteit verloren.

**VW** (voice wide, ook FR genoemd) gebruikt een andere codec. Die kan niet naar DMR worden omgezet
zonder een vocoderchip, en die heeft de hotspot niet. Stuurt de portofoon VW, dan gaat er niets naar het
netwerk en melden het scherm, het log en de webpagina: *zet de portofoon op DN*.

* Je verbindingen gaan naar **één talkgroup** op **timeslot 2** als groepsoproep, met het **DMR ID van de
  hotspot** (het ID uit *DMR Mode*).
* Verbindingen op die talkgroup komen terug naar de portofoon. De portofoon toont de roepnaam van het
  DMR-station (uit de RadioID-opzoeking), of het DMR ID zolang de naam nog niet bekend is.
* Eén talkgroup tegelijk. Verbindingen op andere talkgroups en privé-oproepen gaan niet naar de portofoon.

## Stap voor stap

### 1. Stel eerst DMR in

De cross mode gebruikt de DMR-instellingen: DMR ID, netwerk, wachtwoord en de frequentie van de hotspot.
Controleer dat de hotspot in *DMR Mode* inlogt op het DMR-netwerk voordat je verdergaat (het scherm toont
*CONNECTED*).

!!! note
    De modus *ESP-NOW relay* (een tweede hotspot zonder eigen login) wordt niet ondersteund: de cross mode
    heeft een eigen login op het DMR-netwerk nodig.

### 2. Zet de portofoon op DN

Op de Yaesu-portofoon:

* stem een kanaal af op de **frequentie van de hotspot** (dezelfde RX- en TX-frequentie, simplex);
* druk op de toets **D/X** of **MODE** tot het display **DN** toont (niet VW, niet FM);
* zet **DG-ID op 00** (of zet DG-ID uit).

GPS op de portofoon mag aan blijven. Wires-X wordt niet gebruikt.

### 3. Kies de modus

* **Scherm:** druk op de knop, kies *Mode* en dan *C4FM > DMR*.
* **Webpagina:** *Crossmodes, C4FM to DMR*, dan *Make C4FM to DMR the active mode*. De keuzelijst *Active mode*
  op het dashboard werkt ook.
* **Console:** `mode ysf2dmr` (of `xmode on`).

De keuze blijft bewaard na een herstart. Terug naar DMR (`mode dmr`) houdt de DMR-login vast; elke andere
modus logt zoals altijd uit bij het DMR-netwerk.

### 4. Kies de talkgroup

* **Scherm:** druk op de knop, kies *C4FM > DMR talkgroup* en dan een van je favoriete DMR-talkgroups of
  *Type a talkgroup number*.
* **Webpagina:** *C4FM to DMR, DMR talkgroup*: typ het nummer en druk op *Use this talkgroup*, of op *Use*
  naast een van je favorieten.
* **Console:** `xmode tg 91`.

De talkgroup wordt bewaard. Is de modus actief, dan koppelt de hotspot de talkgroup meteen op het netwerk
(een korte oproep, hetzelfde als het menu-item *Link TG*), zodat je hem hoort voordat je praat. Na elke
nieuwe login op het netwerk wordt hij opnieuw gekoppeld.

### 5. Praat

Druk de PTT in, in DN. Het scherm toont je roepnaam, *TG 91* en RX. Laat de PTT los: de verbinding eindigt
op hetzelfde moment op DMR. Verbindingen van de talkgroup gaan naar de portofoon (TX op het scherm).

## Instellingen

TX-niveau, hang time en lage deviatie zijn die van *YSF Mode, YSF Settings*: in deze modus draait de modem
C4FM. De colour code, het DMR ID en het netwerk zijn die van *DMR Mode*.

## Problemen oplossen

| Wat je ziet | Waarom, en wat je doet |
|---|---|
| *De portofoon staat niet op DN* | De portofoon stuurt VW (FR) of V/D-mode 1. Zet hem op DN. |
| Er gaat niets naar het netwerk, melding *no talkgroup chosen* | Kies een talkgroup (stap 4). |
| Melding *DMR network not connected* | De DMR-login ligt eruit: zie [Loginproblemen](networks.md#login-problems). |
| Je hoort niets van de talkgroup | Controleer of er verkeer op de talkgroup is. Op BrandMeister vervalt een dynamische talkgroup na 15 minuten zonder oproep van de hotspot: kies hem opnieuw, of maak hem statisch in SelfCare. |
| De andere stations horen het begin van de verbinding afgekapt | De eerste halve seconde kan verloren gaan terwijl het netwerk de talkgroup koppelt. Wacht even nadat je hem hebt gekozen. |

De webpagina *C4FM to DMR* en het consolecommando `xmode` tonen de tellers: verbindingen in elke richting,
frames die geen DN waren, verbindingen op andere talkgroups, weggevallen frames in de wachtrij.

## Nog drie crossmodes: DMR naar YSF, NXDN naar DMR en DMR naar NXDN

!!! tip "Door PD2EMC"
    Deze drie crossmodes zijn geschreven door Einstein **PD2EMC** voor de originele firmware, bovenop de
    C4FM naar DMR code van deze editie, en met dank overgenomen in de Community Edition. Ze zitten niet in
    de BrandMeister Edition. Ze zijn bit voor bit gecontroleerd op een computer met 65 opgenomen overs; in
    deze editie zijn ze nog niet in de lucht getest. Probeer je er een, vertel het ons via [Hulp](help.md).

Alle drie werken als C4FM naar DMR: de spraakbits gaan van het ene formaat naar het andere (DMR, YSF DN en
NXDN gebruiken allemaal AMBE+2), zonder vocoder en zonder kwaliteitsverlies. Kies ze in het webmenu
*Crossmodes*, op het scherm met *Mode*, of in de console (`mode dmr2ysf`, `mode nxdn2dmr`, `mode dmr2nxdn`).
Hun geheugen komt uit het PSRAM de eerste keer dat de mode start; uitgeschakeld nemen ze geen intern geheugen.

| Crossmode | Je radio | Netwerk | Wat je instelt |
|---|---|---|---|
| **DMR naar YSF** | DMR, tijdslot 2 | De YSF-reflector van *YSF Mode* | De reflector (dezelfde lijst als de YSF-pagina) |
| **NXDN naar DMR** | NXDN | Je DMR-netwerklogin (zoals C4FM naar DMR) | De DMR-talkgroup (lijst van BrandMeister-talkgroups met *Use*) |
| **DMR naar NXDN** | DMR, tijdslot 2 | De NXDN-reflector van *NXDN Mode* | De reflector en je NXDN-ID |

**DMR naar YSF.** Roep een willekeurige talkgroup op tijdslot 2 op: het gesprek gaat naar de YSF-reflector
met je roepnaam. Gesprekken van de reflector komen terug op je radio als groepsoproep op de talkgroup die je
het laatst opriep (tot dan TG 9). De hotspot logt niet in op het DMR-netwerk zolang deze mode draait.
Stations op de reflector in VW (FR) kunnen niet worden doorgegeven: de pagina telt ze als
*Reflectorframes niet in DN*.

**NXDN naar DMR.** De NXDN-radio praat op de DMR-talkgroup die op de pagina is gekozen, met je DMR-ID, op
tijdslot 2. De talkgroup die je NXDN-radio oproept is de talkgroup waarop hij de DMR-gesprekken hoort.
DMR-stations komen op de radio met hun DMR-ID als NXDN-ID als dat past (1 tot 65519), anders 65519. Er is een
directe DMR-netwerklogin nodig: het werkt niet op een hotspot die DMR via de UniversalMesh krijgt.

**DMR naar NXDN.** Kies de NXDN-reflector op de pagina en roep een willekeurige talkgroup op tijdslot 2 op:
het gesprek gaat naar de reflector met je NXDN-ID (standaard je DMR-ID als dat past, anders 65519; aan te
passen op de pagina). De reflector komt terug op de talkgroup die je het laatst opriep (tot dan TG 9). Geen
DMR-login zolang deze mode draait.

De webspeler speelt ze allemaal af, in beide richtingen.

## Credits

Het idee en het verloop van de verbinding volgen **YSF2DMR** van Jonathan Naylor G4KLX en Andy Uribe
CA6JAU (MMDVM_CM). De code in deze firmware is nieuw; MMDVM_CM is gebruikt om de bitindeling te controleren
en om de testvectoren te maken.

DMR naar YSF, NXDN naar DMR en DMR naar NXDN zijn van Einstein **PD2EMC** (upstream edbaef6, bae398a en cf0e119).
