#include "i18n_js.h"
#include "html_out.h"
/*
 * ESP32 MMDVM Hotspot
 * Copyright (c) 2025-2026 PD2EMC and PD8JO
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root:
 * https://github.com/javastraat/esp32_mmdvm_hotspot
 */

/*
 * Navigation Bar Component with Dropdown Menu and Dark/Light Mode Toggle
 */

#ifndef WEB_NAVIGATION_H
#define WEB_NAVIGATION_H

#include <Arduino.h>
#include "include/config.h"
#include "src/mmdvm/mmdvm_mode.h"   // mmdvmModeImplemented(): hide modes not in this firmware

extern String userCallsign;
extern bool sdcardEnabled;
extern int    settingsSaveFailures;    // last saveSettings(): number of failed NVS writes
extern String settingsSaveFailedKey;

String getNavigation(String currentPage = "home", String currentTime = "") {
  HtmlOut nav;   // the styles are already in <head> (getSharedStyles)
  // Navigation HTML
  nav += "<nav class='navbar'>";
  // Callsign button removed as per new design
  nav += "<div class='nav-menu'>";
  
  // Home link
  nav += "<div class='nav-item'>";
  nav += "<a href='/' class='nav-link" + String(currentPage == "home" ? " active" : "") + "'>Home</a>";
  nav += "</div>";
  
  // Dropdown menu
  nav += "<div class='nav-item dropdown' id='menuDropdown'>"
         "<div class='nav-link dropdown-toggle' onclick='toggleDropdown()'>Menu</div>"
         "<div class='dropdown-menu'>";
  // nav += "<a href='/system-serialmonitor'>Serial Monitor</a>";
  // nav += "<a href='/system-status'>System Status</a>";
  // nav += "<a href='/system-info'>System Info</a>";
  
  //Submenu Info
  nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
         "<span>Information</span>"
         "<div class='dropdown-submenu-menu'>"
         "<a href='/system-serialmonitor'>Serial Monitor</a>"
         "<a href='/system-status'>System Status</a>"
         "<a href='/system-info'>System Info</a>"
         "<a href='/license'>License</a>"
         "</div>"
         "</div>";
  
  // Submenu Mode Config
  nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
         "<span>Modes</span>"
         "<div class='dropdown-submenu-menu'>";
  //nav += "<a href='/mode-select'>Mode Selection</a>";
  nav += "<a href='/mode-dmr'>DMR Mode</a>";
  // Only the modes this firmware can run (capability flag of the multi-mode core)
  if (mmdvmModeImplemented(MMDVM_MODE_DSTAR)) nav += "<a href='/mode-dstar'>D-Star Mode</a>";
  if (mmdvmModeImplemented(MMDVM_MODE_YSF)) nav += "<a href='/mode-ysf'>YSF Mode</a>";
  if (mmdvmModeImplemented(MMDVM_MODE_P25)) nav += "<a href='/mode-p25'>P25 Mode</a>";
  if (mmdvmModeImplemented(MMDVM_MODE_NXDN)) nav += "<a href='/mode-nxdn'>NXDN Mode</a>";
  if (mmdvmModeImplemented(MMDVM_MODE_M17)) nav += "<a href='/mode-m17'>M17 Mode</a>";
  nav += "<a href='/mode-pocsag'>POCSAG Mode</a>"
         "</div>"
         "</div>";

  // Submenu Cross Modes: the radio in one mode, the network in another (no vocoder). Idea and the three
  // newer cross modes from upstream (a6669da, edbaef6, bae398a, cf0e119, PD2EMC)
  if (mmdvmModeImplemented(MMDVM_MODE_YSF2DMR)) {
    nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
           "<span>Cross Modes</span>"
           "<div class='dropdown-submenu-menu'>";
    nav += "<a href='/mode-ysf2dmr'>C4FM to DMR</a>";
    if (mmdvmModeImplemented(MMDVM_MODE_NXDN2DMR)) nav += "<a href='/mode-nxdn2dmr'>NXDN to DMR</a>";
    if (mmdvmModeImplemented(MMDVM_MODE_DMR2YSF)) nav += "<a href='/mode-dmr2ysf'>DMR to YSF</a>";
    if (mmdvmModeImplemented(MMDVM_MODE_DMR2NXDN)) nav += "<a href='/mode-dmr2nxdn'>DMR to NXDN</a>";
    nav += "</div>"
           "</div>";
  }
  
  //Submenu Network Config
  nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
         "<span>Network</span>"
         "<div class='dropdown-submenu-menu'>"
         "<a href='/system-wifi'>WiFi Config</a>"
         "<a href='/system-network'>Network Config</a>"
         "<a href='/service-wireguard'>WireGuard VPN</a>"
         "<a href='/service-espnow'>ESP-NOW</a>"
         "</div>"
         "</div>";

  //Submenu Services
  nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
         "<span>Messaging</span>"
         "<div class='dropdown-submenu-menu'>"
         "<a href='/service-dapnet'>DAPNET Config</a>"
         "<a href='/service-hampager'>HamPager Config</a>"
         "<a href='/service-telegram'>Telegram Config</a>"
         "<a href='/service-mqtt'>MQTT Config</a>"
         "<a href='/service-aprs'>APRS Position</a>"
         "</div>"
         "</div>";
  
  //Submenu Settings Config
  nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
         "<span>Settings</span>"
         "<div class='dropdown-submenu-menu'>";
  if (userCallsign == DMR_CALLSIGN)        // only while not set up yet; afterwards linked from Hotspot Config
    nav += "<a href='/setup'>Setup Wizard</a>";
  nav += "<a href='/system-hotspot'>Hotspot Config</a>"
         "<a href='/system-modem'>Modem Settings</a>"
         "<a href='/system-hardware'>Hardware Settings</a>"
         "</div>"
         "</div>";
  

  //Admin Settings Config
  nav += "<div class='dropdown-submenu' onclick='toggleSubmenu(event)'>"
         "<span>System</span>"
         "<div class='dropdown-submenu-menu'>";
  if (sdcardEnabled) {
    nav += "<a href='/system-sdcard'>SD Card</a>"
           "<a href='/system-database'>DMR Database</a>";
  }
  nav += "<a href='/system-littlefs'>LittleFS</a>"
         "<a href='/system-firmware'>Firmware</a>"
         "<a href='/system-backup'>Backup/Restore</a>"
         "<a href='/system-extra'>Extras</a>"
         "<a href='/system-admin'>Administration</a>"
         "</div>"
         "</div>";
  

  nav += "</div>"
         "</div>";
  
  nav += "</div>";
  
  // Live page: its own button on the right, where it is easy to find
  nav += "<a href='/live' class='nav-live' title='Who is talking now, on a world map'><span class='live-dot'></span><span>Live</span></a>";
  // Web player (/player, by PD2EMC) in its own small window, reused from every page. Only when the firmware
  // has a mode the player can sound (M17, P25, D-Star, YSF wide); the BrandMeister Edition is DMR only.
  if (mmdvmModeImplemented(MMDVM_MODE_M17) || mmdvmModeImplemented(MMDVM_MODE_P25) ||
      mmdvmModeImplemented(MMDVM_MODE_DSTAR) || mmdvmModeImplemented(MMDVM_MODE_YSF))
    nav += "<button class='nav-player' onclick=\"window.open('/player','hsplayer','width=440,height=500')\" "
           "title='Player: listen in the browser'>&#128266;</button>";
  // Language (the page text is translated in the browser by /i18n.js; the choice stays in this browser)
  nav += "<select id='langSel' class='lang-select' title='Language' data-noi18n onchange=\"localStorage.setItem('lang',this.value);location.reload()\">"
         "<option value='en'>EN</option><option value='es'>ES</option><option value='pt'>PT</option>"
         "<option value='it'>IT</option><option value='fr'>FR</option><option value='ja'>JA</option><option value='nl'>NL</option><option value='zh'>ZH</option></select>";
#if BOARD_HAS_TFT
  // Screen language never chosen: /i18n.js sends the language of this page once (/api/setup/tft-lang-auto)
  { extern bool tftLangChosen; if (!tftLangChosen) nav += "<script>window.TFT_LANG_AUTO=1</script>"; }
#endif
  nav += "<script src='/i18n.js?v=" I18N_JS_HASH "' defer></script>";
  // Theme toggle button
  nav += "<button class='theme-toggle' onclick='toggleTheme()' title='Toggle Dark/Light Mode'>";
  nav += "<span id='themeIcon'>&#127769;</span>";  // Moon emoji
  nav += "</button>";
  
  nav += "</nav>";
  
  // JavaScript for dropdown and theme toggle
  nav += "<script>";
  
  // Dropdown toggle
  nav += "function toggleDropdown(){"
         "document.getElementById('menuDropdown').classList.toggle('active');"
         "}"
         "document.addEventListener('click',function(e){"
         "if(!e.target.closest('.dropdown')){document.getElementById('menuDropdown').classList.remove('active');}"
         "});";
  
  // Submenu toggle — close any other open submenus before opening the clicked one
  nav += "function toggleSubmenu(e){"
         "e.stopPropagation();"
         "var clicked=e.currentTarget;"
         "document.querySelectorAll('.dropdown-submenu.active').forEach(function(el){"
         "if(el!==clicked)el.classList.remove('active');"
         "});"
         "clicked.classList.toggle('active');"
         "}";
  
  // Theme toggle
  nav += "function toggleTheme(){"
         "const html=document.documentElement;"
         "const currentTheme=html.getAttribute('data-theme');"
         "const newTheme=currentTheme==='dark'?'light':'dark';"
         "html.setAttribute('data-theme',newTheme);"
         "localStorage.setItem('theme',newTheme);"
         "var icon=document.getElementById('themeIcon'); if(icon) icon.innerHTML=newTheme==='dark'?'&#9728;':'&#127769;';"
         "}";
  
  // Load saved theme on page load
  nav += "window.addEventListener('DOMContentLoaded',function(){"
         "const savedTheme=localStorage.getItem('theme')||'light';"
         "document.documentElement.setAttribute('data-theme',savedTheme);"
         "var icon=document.getElementById('themeIcon'); if(icon) icon.innerHTML=savedTheme==='dark'?'&#9728;':'&#127769;';"
         "});";

  // Highlight current page in dropdown menu (runs immediately - nav DOM already exists)
  nav += "(function(){"
         "var path=window.location.pathname;"
         "document.querySelectorAll('.dropdown-menu a, .dropdown-submenu-menu a').forEach(function(a){"
         "if(a.getAttribute('href')===path) a.classList.add('active');"
         "});"
         "})();";
  
  nav += "</script>";

  // Settings could not be saved (NVS full): red bar on every page until a save succeeds again
  if (settingsSaveFailures > 0) {
    nav += "<div style='background:#dc3545;color:#fff;padding:10px 16px;text-align:center;font-weight:bold;'>"
           "Settings could not be saved: settings memory (NVS) full (" + String(settingsSaveFailures) +
           " setting(s), first: " + settingsSaveFailedKey + "). See System Info for the NVS usage.</div>";
  }

  return nav;
}

#endif // WEB_NAVIGATION_H
