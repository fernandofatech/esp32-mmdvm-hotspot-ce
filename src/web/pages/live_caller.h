#include "../include/html_out.h"
/*
 * live_caller.h - /live: who is talking now, on a world map. For a TV, tablet, phone or a live stream (OBS).
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * The page itself is small: the map (web/js/worldmap.js), script (web/js/live.js) and style (web/css/live.css)
 * are gzip assets the browser keeps in its cache, and the data is one short JSON (/api/live).
 * Options in the address: ?view=card (only the caller card, for an OBS overlay), ?view=map (no list),
 * ?bg=clear (transparent background), ?hideme (no own position on the map).
 */
#ifndef WEB_LIVE_CALLER_H
#define WEB_LIVE_CALLER_H

#include <Arduino.h>
#include "include/config.h"
#include "src/web/include/country_codes.h"
#include "src/web/include/web_assets.h"

inline String getLiveCallerPageHTML()
{
  HtmlOut h;
  h.reserve(9000);
  h += "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>"
       "<meta name='viewport' content='width=device-width, initial-scale=1, viewport-fit=cover'>"
       "<meta name='theme-color' content='#060b11'><meta name='apple-mobile-web-app-capable' content='yes'>"
       "<title>Live</title>"
       "<link rel='stylesheet' href='/css/live.css?v=" WEB_ASSETS_HASH "'>";
  h += "<script src='/i18n.js?v=" + String(CE_VERSION) + "' defer></script>";
  h += "</head><body>"
       "<svg id='map' preserveAspectRatio='xMidYMid slice' aria-hidden='true'></svg>"
       "<div id='top'><span id='chip'>Idle</span><b id='me1'></b><span id='grid'></span><span id='mode'></span>"
       "<span id='today'></span><span id='sp'></span><span id='err'>Connection lost, retrying</span><span id='clock'></span>"
       "<button id='bsound' title='Sound when a call starts'>&#9835;</button>"
       "<button id='bfs' title='Full screen'>&#x26F6;</button><a href='/'>Dashboard</a></div>"
       "<div id='card' class='idle'>"
       "<div id='callbox' style='display:none'><div id='call'></div><div id='name'></div><div id='loc'></div>"
       "<div id='route'><span id='tg'></span><span id='slotw'><span class='lbl'>Slot</span><b id='slot'></b></span><span id='distw'><span class='lbl'>Distance</span><b id='dist'></b></span><span id='dur'>0:00</span></div>"
       "<div id='alias'></div>"
       // BrandMeister Hoseline: the talkgroup in the browser (BrandMeister decodes the voice on their server);
       // live.js shows it for a group call above TG 90 on BrandMeister (idea by PD2EMC, f2172bc)
       "<a id='hose' target='_blank' rel='noopener' style='display:none'>&#128266; <span>Listen on Hoseline</span></a></div>"
       "<div id='wait'><div>Waiting for a call</div><div id='waitlast' style='font-size:.7em;margin-top:.6vh'></div></div>"
       "</div>"
       "<div id='side'><h2>Last heard</h2><div id='list'></div><div id='empty' style='display:none'>Nobody heard yet</div></div>"
       "<script>";
  h += getCountryFlagJS();
  h += "</script>"
       "<script src='/js/worldmap.js?v=" WEB_ASSETS_HASH "'></script>"
       "<script src='/js/live.js?v=" WEB_ASSETS_HASH "'></script>"
       "</body></html>";
  return h;
}

#endif // WEB_LIVE_CALLER_H
