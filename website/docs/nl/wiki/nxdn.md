---
description: "NXDN op de ESP32 MMDVM Hotspot CE: geschiedenis, Kenwood NEXEDGE- en Icom IDAS-portofoons, NXDN-reflectors, RAN 1, wat de hotspot ondersteunt, en stap voor stap voor de hotspot en de portofoon."
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-nl.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-nl.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Snelle instellingen</p>
<div class="ce-quick__item"><span>Frequentie</span><strong>434,000 MHz</strong><small>simplex, standaard van de hotspot</small></div>
<div class="ce-quick__item"><span>Radiotoegang</span><strong>RAN 1</strong><small>NXDN 4800, 6,25 kHz</small></div>
<div class="ce-quick__item"><span>Je identiteit</span><strong>NXDN ID</strong><small>van RadioID</small></div>
<div class="ce-quick__item"><span>Praten op</span><strong>TG 65000</strong><small>reflectornummer = talkgroup</small></div>
</div>

## Wat het is { #what-it-is }

NXDN is een smalbandig digitaal radioprotocol voor professionele portofoons. Het gebruikt FDMA met
4-level FSK in een kanaal van **6,25 kHz** (4800 bit/s, "NXDN 4800") of 12,5 kHz, en de spraakcodec
**AMBE+2**. Kenwood verkoopt het als **NEXEDGE** en Icom als **IDAS**. Het **RAN** (Radio Access Number)
houdt portofoons op dezelfde frequentie uit elkaar, zoals de colour code van DMR.

**Geschiedenis.** Icom en Kenwood begonnen NXDN in 2003 samen te ontwikkelen, kondigden het in 2005 aan
en leverden de eerste producten in 2006. Bij zendamateurs is het een nichemodus, gebruikt met
professionele portofoons. Zendamateurs praten via **NXDN-reflectors**, genummerd zoals talkgroups,
geschreven door Jonathan Naylor G4KLX als deel van NXDNClients, waarvan de gateway de reflector kiest op
basis van de talkgroup die de portofoon oproept.

## Compatibiliteit { #compatibility }

**Portofoons.** Kenwood NEXEDGE- en Icom IDAS-portofoons, en andere NXDN-portofoons, die je kunt
programmeren met een **conventioneel kanaal NXDN 4800 (6,25 kHz)** op de frequentie van de hotspot
(70 cm). Controleer het frequentiebereik van het model en of je de programmeersoftware kunt krijgen.

**Netwerken.** NXDN-reflectors uit de NXDN-hostlijst van Pi-Star. Het reflectornummer **is** de
talkgroup: TG 65000 is reflector 65000.

**Wat deze hotspot in NXDN doet**

| Functie | Ondersteund |
|---|---|
| Spraak NXDN 4800 (6,25 kHz) van en naar NXDN-reflectors | Ja |
| Koppelen vanaf de portofoon: een andere talkgroup uit de lijst oproepen koppelt hem | Ja (*Talkgroup van de radio volgen*, standaard aan) |
| Ontkoppelen vanaf de portofoon | Ja, een groepsoproep naar TG 9999 |
| RAN-controle | Ja: standaard RAN 1 (0 tot 63) |
| Roepnaam van de beller op het scherm | Ja, uit de NXDN-database van RadioID |
| NXDN 9600 (12,5 kHz), trunking, dataoproepen | Nee |

!!! warning "Nog niet getest in de lucht"
    Oproepen van het netwerk naar de portofoon zijn getest; oproepen vanaf een NXDN-portofoon zijn nog
    niet in de lucht getest. Probeer je het, laat dan weten hoe het ging via [Hulp](../help.md).

## Gebruik op de hotspot { #using-it-on-the-hotspot }

**Kies de modus**

* Scherm: druk op de knop → *Modus: ...* → *NXDN*.
* Webpagina: *Modi → NXDN-mode* → *NXDN actieve mode maken*.
* Console: `mode nxdn`.

**Koppel een talkgroup**

* Scherm: druk op de knop → *NXDN-talkgroups*: *Favorieten*, *Alle talkgroups*, *Typ een
  talkgroupnummer*. *Aan favorieten toevoegen* bewaart de gekoppelde; *Ontkoppelen* laat hem los.
* Webpagina: *NXDN-mode → Talkgroup*.
* Console: `nxdn link 65000`, `nxdn unlink`, `nxdn find <text>`, `nxdn fav`.
* Portofoon: roep een andere talkgroup uit de lijst op om hem te koppelen; TG 9999 ontkoppelt.

De opgeslagen talkgroup wordt bij elke start opnieuw gekoppeld.

**Instellingen** (*NXDN-mode → NXDN-instellingen*): RAN (0 tot 63), hang time, TX-niveau (0 = het
globale), koppelen bij start, de portofoon volgen. Console: `nxdn ran 1`, `nxdn follow off`.

## De portofoon instellen { #setting-up-the-radio }

**Uitgewerkt voorbeeld** met de standaardwaarden van de hotspot:

| Veld | Waarde |
|---|---|
| Kanaaltype | Conventioneel, digitaal NXDN |
| Bandbreedte / snelheid | 6,25 kHz, NXDN 4800 (niet 9600) |
| RX- en TX-frequentie | 434,000 MHz (simplex, geen offset) |
| RAN | 1 (RX en TX) |
| Oproep | groepsoproep naar talkgroup 65000 (of de reflector die je wilt) |
| Unit ID | je NXDN ID van [RadioID](https://www.radioid.net/) |
| Vermogen | het laagste niveau |
| Optioneel | een tweede groep 9999 om vanaf de portofoon te ontkoppelen |

De programmeersoftware van Kenwood en Icom noemt deze velden anders. De namen verschillen; zoek naar
*conventional channel*, *NXDN*, *6.25 kHz* of *narrow*, *RAN*, *talk group* en *unit ID*.

Als je de PTT indrukt op 65000, toont het scherm van de hotspot je roepnaam, *TG 65000* en RX.
Verschijnt er niets, controleer dan het RAN: het log meldt *Ignored a frame with another RAN* als het
niet klopt.

## Kant-en-klare codeplug { #ready-codeplug }

Er is geen gemeenschappelijk bestandsformaat voor NXDN-portofoons: gebruik de tabel hierboven. Zie
[Kant-en-klare codeplugs](codeplugs.md#other-modes).

## Verder lezen { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/): de industriegroep achter NXDN, met de open
  NXDN-standaarden om te downloaden.
* [NXDNClients](https://github.com/g4klx/NXDNClients) van G4KLX: NXDNGateway, de referentie voor deze
  modus.
* [RadioID](https://www.radioid.net/): NXDN ID's.
* [DVSI](https://www.dvsinc.com/): de codec AMBE+2.
* Op deze site: [Netwerken: NXDN](../networks.md#nxdn), [Spraakmodi](../voice-modes.md).
