---
description: "Crossmodes op de ESP32 MMDVM Hotspot CE: een Yaesu C4FM-portofoon in DN op een DMR-talkgroup (C4FM > DMR), hoe het werkt, wat het niet kan, en stap voor stap."
---

# Crossmodes

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-nl.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-nl.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Snelle instellingen</p>
<div class="ce-quick__item"><span>Frequentie</span><strong>434,000 MHz</strong><small>simplex, standaard van de hotspot</small></div>
<div class="ce-quick__item"><span>Radiotoegang</span><strong>DN · DG-ID 00</strong><small>alleen modus DN, geen VW</small></div>
<div class="ce-quick__item"><span>Je identiteit</span><strong>DMR ID</strong><small>die van de hotspot, uit DMR Mode</small></div>
<div class="ce-quick__item"><span>Praten op</span><strong>DMR TG</strong><small>één DMR-talkgroup, bijv. TG 91</small></div>
</div>

Met een crossmode praat een portofoon van de ene modus op het netwerk van een andere. Deze hotspot heeft
er één: **C4FM > DMR**, een Yaesu System Fusion-portofoon op een DMR-talkgroup. De volledige
handleiding, met problemen oplossen en tellers, is [C4FM-portofoon op DMR-talkgroups](../crossmode.md);
deze pagina is het overzicht.

## Wat het is { #what-it-is }

Op een Pi-Star doet YSF2DMR hetzelfde werk, een programma van Jonathan Naylor G4KLX en Andy Uribe CA6JAU
(de verzameling MMDVM_CM). Het werkt omdat C4FM in **DN**-modus (V/D-mode 2) en DMR dezelfde
spraakcodec dragen, AMBE+2, met een andere foutcorrectie en framing. De hotspot verplaatst de spraakbits
van het ene formaat naar het andere: de audio wordt nooit gedecodeerd, dus er gaat geen kwaliteit
verloren en er is geen vocoderchip nodig. De code in deze firmware is nieuw; MMDVM_CM is gebruikt om de
indeling van de bits te controleren en om de testvectoren te maken.

Modi met verschillende codecs kunnen zo niet worden verbonden. C4FM **VW** (full rate, IMBE) zou een
vocoderchip nodig hebben om DMR te worden, dus de hotspot zet het niet om, en ook D-STAR (AMBE), P25
(IMBE) en M17 (Codec 2) worden niet met DMR verbonden.

| Crossmode | Op deze hotspot | Opmerkingen |
|---|---|---|
| C4FM (DN) > DMR-talkgroup | **Ja** | Eén talkgroup tegelijk, TS2, groepsoproepen, de DMR-login van de hotspot |
| C4FM (VW) > DMR | Nee | Andere codec: het scherm vraagt je de portofoon op DN te zetten |
| DMR-portofoon > YSF-reflector (DMR2YSF) | Nee | Niet in deze firmware |
| DMR > NXDN, YSF > NXDN, DMR > P25 en andere | Nee | Niet in deze firmware |
| D-STAR of DMR op een XLX-reflector | Geen crossmode | Elke portofoon gebruikt zijn eigen modus. Sommige XLX-reflectors verbinden aan hun kant gebruikers van D-STAR, DMR en YSF; dat is het werk van de reflector, niet van de hotspot |

## Compatibiliteit { #compatibility }

* **Portofoons:** elke Yaesu System Fusion-portofoon die in **DN** kan zenden. Zie de lijst met
  portofoons op de [C4FM-pagina](c4fm.md#compatibility).
* **Netwerken:** het DMR-netwerk waar de hotspot al op inlogt: BrandMeister, TGIF, FreeDMR, ADN,
  SystemX, DMR+ (zie [Netwerken](../networks.md)). Niet ondersteund: de *ESP-NOW relay* (een tweede
  hotspot zonder eigen login).
* **Wat de portofoon bereikt:** oproepen op de gekozen talkgroup. Oproepen op andere talkgroups en
  privé-oproepen gaan niet naar de portofoon. De portofoon toont de roepnaam van het DMR-station (uit de
  RadioID-opzoeking), of het DMR ID zolang de naam nog niet bekend is.
* **Identiteit:** je oproepen gaan uit met het DMR ID van de hotspot (het ID uit *DMR-mode*).

!!! warning "Half getest in de lucht"
    DMR naar C4FM is in de lucht getest (BrandMeister TG 91 naar een C4FM-portofoon). C4FM naar DMR
    vanaf een echte Yaesu-portofoon is nog niet in de lucht getest. Probeer je het, laat het ons dan
    weten via [Hulp](../help.md).

## Gebruik op de hotspot { #using-it-on-the-hotspot }

Laat eerst DMR werken: de crossmode gebruikt het DMR ID, het netwerk, het wachtwoord en de colour code
uit *DMR-mode*. Het scherm moet in DMR *VERBONDEN* tonen voordat je verdergaat.

**Op het scherm**

1. Druk op de knop → *Modus: ...* → *C4FM > DMR*.
2. Druk op de knop → *C4FM > DMR-talkgroup*: kies een van je DMR-favorieten of *Typ een
   talkgroupnummer*. De pagina toont dan *Talkgroup 91 - radio in DN* (met jouw nummer), en de hotspot
   koppelt de talkgroup meteen.

**Op de webpagina**

1. *Modi → C4FM naar DMR* → *C4FM naar DMR actieve mode maken*.
2. *DMR-talkgroup*: typ het nummer en druk op *Deze talkgroup gebruiken*, of op *Use* naast een
   favoriet.
3. De kaart *Status crossmode* toont de talkgroup, het DMR-netwerk en de tellers.

**Op de seriële console**

```text
xmode tg 91        talkgroup 91 (saved, linked at once when the mode is active)
mode ysf2dmr       switch to C4FM > DMR (or: xmode on)
xmode              talkgroup, DMR network state and counters
mode dmr           back to DMR, the DMR login stays up
```

TX-niveau, hang time en lage deviatie komen uit *YSF-mode → YSF-instellingen*, omdat het modem in deze
modus C4FM draait.

## De portofoon instellen { #setting-up-the-radio }

Elke Yaesu C4FM-portofoon, met dit uitgewerkte voorbeeld voor de standaardwaarden van de hotspot:

| Instelling | Waarde |
|---|---|
| Frequentie | 434,000 MHz, simplex (geen shift) |
| Modus | **DN** (druk op de toets D/X of MODE tot het display DN toont; niet VW, niet FM) |
| DG-ID | 00 voor TX en RX (of DG-ID uit) |
| Vermogen | het laagste niveau |
| Wires-X | niet gebruikt |

Druk dan de PTT in: het scherm toont je roepnaam, *TG 91* en RX. Als je de PTT loslaat, eindigt de
DMR-oproep op hetzelfde moment. Uitgebreide stappen voor de FT5D, FT3D en FTM-300D staan op de
[C4FM-pagina](c4fm.md#setting-up-the-radio).

## Verder lezen { #go-deeper }

* [C4FM-portofoon op DMR-talkgroups](../crossmode.md): de volledige handleiding, problemen oplossen en
  tellers.
* [MMDVM_CM (YSF2DMR en de andere crossmodeprogramma's)](https://github.com/juribeparada/MMDVM_CM) van
  CA6JAU en G4KLX.
* [Spraakmodi](../voice-modes.md) en [Netwerken](../networks.md) op deze site.
