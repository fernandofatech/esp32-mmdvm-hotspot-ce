#include "../include/html_out.h"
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
 * Hardware Settings Page
 * GPIO pin and hardware peripheral settings (LED, OLED, SD Card).
 */

#ifndef WEB_SYSTEM_HARDWARE_H
#define WEB_SYSTEM_HARDWARE_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"
#include "src/boards/board.h"
#include "src/system/system_ceupdate.h"

// --- MMDVM modem pins in use (Modem Settings, NVS; defaults from the board profile) ---
extern int mmdvmRxPin;
extern int mmdvmTxPin;
extern int mmdvmBootPin;
extern int mmdvmResetPin;
extern int mmdvmWakeupPin;

// --- LED/Button ---
extern int buttonPin;
extern int ledPin;

// --- OLED ---
extern int i2cSclPin;
extern int i2cSdaPin;
extern int oledHeight;
extern int oledI2cAddress;
extern bool oledEnabled;
extern int oledWidth;

// --- SD Card ---
extern bool sdcardEnabled;
extern int sdCsPin;
extern int spiMisoPin;
extern int spiMosiPin;
extern int spiSclkPin;

String getSystemHardwarePageHTML()
{
  HtmlOut html;
  html.reserve(48000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Hardware Settings</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("system-hardware");

  html += "<div class='container'>"
          "<h1>Hardware Settings</h1>"
          "<p>Configure GPIO pins and hardware peripherals.</p>";

  html += "<div class='admin-grid'>";

#if BOARD_HAS_TFT
  // TFT boards: the pins are fixed by the board (compiled-in board profile, src/boards/), the firmware
  // does not use the LED/OLED/SD settings below → read-only overview instead of editable cards
  auto pinRow = [&](const char *label, const String &value) {
    html += "<div class='metric'><span class='metric-label'>" + String(label) + "</span><span>" + value + "</span></div>";
  };
  auto pin = [](int p) { return p >= 0 ? String("GPIO ") + String(p) : String("-"); };
  String dataPins;
  for (int i = 0; i < 8; i++) dataPins += (i ? ", " : "") + String(BOARD.tftDataPins[i]);

  html += "<div class='card'>"
          "<h3>Display</h3>";
  if (BOARD.display == BoardDisplay::TftSt7789Spi) {
    pinRow("Type:", "ST7789 TFT " + String(BOARD.tftHeight) + "x" + String(BOARD.tftWidth) + ", SPI");
    pinRow("SCL / SDA:", pin(BOARD.tftSclkPin) + " / " + pin(BOARD.tftMosiPin));
  } else if (BOARD.display == BoardDisplay::TftSt7796Spi) {
    pinRow("Type:", "ST7796S TFT " + String(BOARD.tftHeight) + "x" + String(BOARD.tftWidth) + ", SPI (screen scaled 1.5x)");
    pinRow("SCK / MOSI:", pin(BOARD.tftSclkPin) + " / " + pin(BOARD.tftMosiPin));
    pinRow("Touch (XPT2046):", "CLK " + pin(BOARD.touchClkPin) + ", DIN " + pin(BOARD.touchDinPin) + ", DO " +
                               pin(BOARD.touchDoPin) + ", CS " + pin(BOARD.touchCsPin) + ", IRQ " + pin(BOARD.touchIrqPin));
  } else {
    pinRow("Type:", "ST7789 TFT " + String(BOARD.tftHeight) + "x" + String(BOARD.tftWidth) + ", 8-bit parallel");
    pinRow("Data D0-D7:", "GPIO " + dataPins);
    pinRow("WR / RD:", pin(BOARD.tftWrPin) + " / " + pin(BOARD.tftRdPin));
  }
  pinRow("CS / DC / RST:", pin(BOARD.tftCsPin) + " / " + pin(BOARD.tftDcPin) + " / " + pin(BOARD.tftRstPin));
  pinRow("Backlight:", pin(BOARD.tftBacklightPin));
  pinRow("Display power:", pin(BOARD.tftPowerPin));
  html += "</div>";

  html += "<div class='card'>"
          "<h3>Buttons &amp; Battery</h3>";
  pinRow("Button 1:", pin(BOARD.buttonPin) + " (brightness, hold = CW ID)");
  pinRow("Button 2:", pin(BOARD.button2Pin) + " (next screen)");
  {
    extern int encoderAPin, encoderBPin;            // set by the board preset (Modem Settings)
    pinRow("Rotary encoder:", encoderAPin >= 0 && encoderBPin >= 0
                                ? "A " + pin(encoderAPin) + " / B " + pin(encoderBPin) + " (turn = screens, push = menu, hold = back)"
                                : String("none"));
  }
  pinRow("Status LED:", BOARD.ledPin >= 0 ? pin(BOARD.ledPin) : String("none"));
  pinRow("Battery:", BOARD.hasBattery ? pin(BOARD.batteryPin) + " (ADC, 1:2 divider)" : String("none"));
  html += "</div>";

  // Boot screen (requested by users): made in the browser (canvas), sent as a TL01 colour logo to
  // /api/tft-bootlogo. The bottom 38 px stay the firmware's: version and the authors' credits.
  html += "<div class='card' style='grid-column:1/-1;'>"
          "<h3>Boot screen</h3>";
  html += R"BL(<p style='font-size:0.85em;color:#666;margin-top:0;'>Your own picture or callsign on the boot screen. The strip at the bottom (version and credits) always stays.</p>
<div style='display:flex;flex-wrap:wrap;gap:20px;align-items:flex-start;'>
<div style='flex:1;min-width:260px;'>
<div class='metric'><span class='metric-label'>Show:</span><span>
<label><input type='radio' name='blMode' value='img' checked onchange='blDraw()'> Image</label>
<label style='margin-left:12px;'><input type='radio' name='blMode' value='txt' onchange='blDraw()'> Text</label></span></div>
<div id='blImgBox'>
<div class='metric'><span class='metric-label'>Image file:</span><input type='file' id='blFile' accept='image/png,image/jpeg,image/gif,image/webp' onchange='blLoad(this)'></div>
<div class='metric'><span class='metric-label'>Background:</span><input type='color' id='blImgBg' value='#08141e' oninput='blDraw()'></div>
<div class='metric'><span class='metric-label'>Fill the area:</span><span><input type='checkbox' id='blFill' onchange='blDraw()'> crop to fill (no borders)</span></div>
</div>
<div id='blTxtBox' style='display:none;'>
<div class='metric'><span class='metric-label'>Text:</span><input type='text' id='blT1' maxlength='16' placeholder='Callsign' oninput='blDraw()' style='width:160px;'></div>
<div class='metric'><span class='metric-label'>Second line:</span><input type='text' id='blT2' maxlength='24' placeholder='optional' oninput='blDraw()' style='width:160px;'></div>
<div class='metric'><span class='metric-label'>Text colour:</span><input type='color' id='blFg' value='#ffffff' oninput='blDraw()'></div>
<div class='metric'><span class='metric-label'>Background:</span><input type='color' id='blTxtBg' value='#08141e' oninput='blDraw()'></div>
</div>
<div class='action-buttons-vertical' style='margin-top:15px;'>
<button class='btn btn-success' onclick='blSave()'>Save to hotspot</button>
<button class='btn btn-danger' onclick='blReset()'>Back to the default</button>
</div>
<p id='blStatus' style='font-size:0.85em;margin-top:8px;'></p>
</div>
<div style='flex:0 1 640px;'>
<div style='font-size:0.85em;color:#666;margin-bottom:4px;'>Preview (what the screen shows)</div>
<canvas id='blPrev' width='320' height='170' style='width:100%;max-width:640px;image-rendering:pixelated;border:1px solid var(--border-color);border-radius:4px;'></canvas>
</div></div>)BL";
  html += "</div>";
  html += "<script>var BLV='" + String(ceVersion()) + "';</script>";
  html += R"BL(<script>
var blImg=null,BW=320,BH=170,BA=132;
var blLc=document.createElement('canvas');blLc.width=BW;blLc.height=BH;
function blMode(){return document.querySelector('input[name=blMode]:checked').value;}
function blLoad(el){var f=el.files&&el.files[0];if(!f)return;var im=new Image();
im.onload=function(){blImg=im;var c=document.createElement('canvas');c.width=c.height=1;var x=c.getContext('2d');x.drawImage(im,0,0);
var p=x.getImageData(0,0,1,1).data;document.getElementById('blImgBg').value='#'+[p[0],p[1],p[2]].map(function(v){return ('0'+v.toString(16)).slice(-2);}).join('');blDraw();};
im.onerror=function(){document.getElementById('blStatus').textContent='This image could not be read.';};
im.src=URL.createObjectURL(f);}
function blFit(x,t,max,w){var s=max;x.font='bold '+s+'px sans-serif';while(s>8&&x.measureText(t).width>w){s--;x.font='bold '+s+'px sans-serif';}return s;}
function blDraw(){var m=blMode();document.getElementById('blImgBox').style.display=m==='img'?'':'none';document.getElementById('blTxtBox').style.display=m==='txt'?'':'none';
var x=blLc.getContext('2d');x.imageSmoothingQuality='high';
if(m==='img'){x.fillStyle=document.getElementById('blImgBg').value;x.fillRect(0,0,BW,BH);
if(blImg){var cov=document.getElementById('blFill').checked,iw=blImg.naturalWidth,ih=blImg.naturalHeight;
var sc=cov?Math.max(BW/iw,BA/ih):Math.min(BW/iw,BA/ih),w=iw*sc,h=ih*sc;
x.save();x.beginPath();x.rect(0,0,BW,BA);x.clip();x.drawImage(blImg,(BW-w)/2,(BA-h)/2,w,h);x.restore();}}
else{x.fillStyle=document.getElementById('blTxtBg').value;x.fillRect(0,0,BW,BH);
var t1=document.getElementById('blT1').value.trim(),t2=document.getElementById('blT2').value.trim();
x.fillStyle=document.getElementById('blFg').value;x.textAlign='center';x.textBaseline='middle';
if(t1){var s1=blFit(x,t1,t2?76:112,304);x.fillText(t1,BW/2,t2?BA*0.40:BA/2+2);}
if(t2){blFit(x,t2,Math.min(30,t1?30:60),304);x.fillText(t2,BW/2,t1?BA*0.82:BA/2);}}
var pv=document.getElementById('blPrev').getContext('2d');pv.drawImage(blLc,0,0);
pv.fillStyle='rgb(8,20,30)';pv.fillRect(0,BH-38,BW,38);pv.textAlign='center';pv.textBaseline='top';
pv.fillStyle='#fff';pv.font='bold 16px monospace';pv.fillText(BLV,BW/2,BH-36);
pv.fillStyle='rgb(255,190,60)';pv.font='8px monospace';pv.fillText('PD2EMC & PD8JO, PU2TQF',BW/2,BH-14);}
function blEncode(){var d=blLc.getContext('2d').getImageData(0,0,BW,BH).data,masks=[0xFFFF,0xF7DE,0xE79C,0xC718,0x8610],out;
for(var q=0;q<masks.length;q++){var mk=masks[q];out=[84,76,48,49,BW&255,BW>>8,BH&255,BH>>8];var prev=-1,run=0;
for(var i=0;i<BW*BH;i++){var c=(((d[i*4]>>3)<<11)|((d[i*4+1]>>2)<<5)|(d[i*4+2]>>3))&mk;
if(c===prev&&run<255)run++;else{if(run)out.push(run,prev&255,prev>>8);prev=c;run=1;}}
out.push(run,prev&255,prev>>8);if(out.length<118000)break;}
return out.length<118000?new Uint8Array(out):null;}
function blSave(){var st=document.getElementById('blStatus');
if(blMode()==='img'&&!blImg){st.textContent='Choose an image first.';return;}
if(blMode()==='txt'&&!document.getElementById('blT1').value.trim()){st.textContent='Type a text first.';return;}
var b=blEncode();if(!b){st.textContent='This image has too much detail for the screen memory. Try a simpler image.';return;}
var fd=new FormData();fd.append('file',new Blob([b],{type:'application/octet-stream'}),'bootlogo_tft.bin');
st.textContent='Saving...';
fetch('/api/tft-bootlogo',{method:'POST',body:fd}).then(function(r){return r.text().then(function(t){if(!r.ok)throw t;});})
.then(function(){st.textContent='Saved. The hotspot shows it now for 3 seconds, and at every boot.';})
.catch(function(e){st.textContent=String(e);});}
function blReset(){var st=document.getElementById('blStatus');
fetch('/api/tft-bootlogo/reset',{method:'POST'}).then(function(r){if(!r.ok)throw r.status;st.textContent='Default boot screen restored.';})
.catch(function(e){st.textContent='Error: '+e;});}
blDraw();
</script>)BL";

  html += "<div class='card'>"
          "<h3>MMDVM Modem</h3>";
  // the pins in use (Modem Settings); defaults come from the board profile
  pinRow("ESP32 RX / TX:", pin(mmdvmRxPin) + " / " + pin(mmdvmTxPin));
  pinRow("BOOT0 / RESET:", pin(mmdvmBootPin) + " / " + pin(mmdvmResetPin));
  pinRow("Wakeup:", mmdvmWakeupPin >= 0 ? pin(mmdvmWakeupPin) : String("none (GPIO 15 = display power)"));
  html += "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Change in <a href='/system-modem' "
          "style='color:var(--link-color);'>Modem Settings</a>.</p>";
  html += "</div>";

  html += "</div>"; // Close admin-grid

  html += "<div class='info' style='margin-top:20px'>";
  html += "<strong>" + String(BOARD.name) + ":</strong> these pins are fixed by the board and built into the firmware. "
          "This board has no SD card slot, no Ethernet and no OLED (Ethernet + SD card: LilyGO T-ETH-Elite).";
  html += "</div>";
#else
  // Card 1: LED & Button Settings
  html += "<div class='card'>"
          "<h3>LED & Button Settings</h3>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>LED Pin:</span>";
  html += "<input type='text' id='led-pin' value='" + String(ledPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>Button Pin:</span>";
  html += "<input type='text' id='button-pin' value='" + String(buttonPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>"
          "GPIO pin for built-in LED and OLED toggle button."
          "</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveLedButtonSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetLedButtonSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 2: OLED Settings
  html += "<div class='card'>"
          "<h3>OLED Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>OLED Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='oled-enable'" + String(oledEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<details style='margin-top:10px;'>"
          "<summary style='cursor:pointer;color:#007bff;font-size:0.9em;'>Advanced Pin Configuration</summary>"
          "<div style='margin-top:8px;'>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>I2C SDA Pin:</span>";
  html += "<input type='text' id='i2c-sda' value='" + String(i2cSdaPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>I2C SCL Pin:</span>";
  html += "<input type='text' id='i2c-scl' value='" + String(i2cSclPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>I2C Address:</span>";
  {
    String hexAddr = "0x" + String(oledI2cAddress, HEX);
    hexAddr.toUpperCase();
    html += "<input type='text' id='oled-addr' value='" + (oledI2cAddress == 0x3C ? "0x3C" : (oledI2cAddress == 0x3D ? "0x3D" : hexAddr)) + "' style='width: 120px; padding-right: 8px;'>";
  }
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>OLED Width:</span>";
  html += "<input type='text' id='oled-width' value='" + String(oledWidth) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>OLED Height:</span>";
  html += "<input type='text' id='oled-height' value='" + String(oledHeight) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "</div>"
          "</details>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>"
          "Configure OLED display I2C pins, address, and resolution."
          "</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveOledSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetOledSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // Card 3: SD Card Settings
  html += "<div class='card'>"
          "<h3>SD Card Settings</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>SD Card Enabled:</span>"
          "<label class='switch'>";
  html += "<input type='checkbox' id='sdcard-enabled'" + String(sdcardEnabled ? " checked" : "") + ">";
  html += "<span class='slider'></span>"
          "</label>"
          "</div>"
          "<details style='margin-top:10px;'>"
          "<summary style='cursor:pointer;color:#007bff;font-size:0.9em;'>Advanced Pin Configuration</summary>"
          "<div style='margin-top:8px;'>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>SPI MISO Pin:</span>";
  html += "<input type='text' id='spi-miso' value='" + String(spiMisoPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>SPI MOSI Pin:</span>";
  html += "<input type='text' id='spi-mosi' value='" + String(spiMosiPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>SPI SCLK Pin:</span>";
  html += "<input type='text' id='spi-sclk' value='" + String(spiSclkPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "<div class='metric' style='position:relative;'>"
          "<span class='metric-label'>SD CS Pin:</span>";
  html += "<input type='text' id='sd-cs' value='" + String(sdCsPin) + "' style='width: 120px; padding-right: 8px;'>";
  html += "</div>"
          "</div>"
          "</details>"
          "<p style='font-size:0.85em;color:#666;margin-top:10px;'>"
          "Configure SD card SPI interface pins."
          "</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveSdCardSettings()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetSdCardSettings()'>Reset to Default</button>"
          "</div>"
          "</div>";

  html += "</div>"; // Close admin-grid

  // Save All & Reboot button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllHardwareSettings()'>Save All &amp; Reboot</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> After changing settings, click Save All &amp; Reboot for all changes to take effect."
          "</div>";
#endif

  // JavaScript functions
  html += "<script>";

  // Modal helpers
  html += "window.showModal = function(contentFn) {"
          "  var overlay = document.createElement('div');"
          "  overlay.className = 'modal-overlay';"
          "  var box = document.createElement('div');"
          "  box.className = 'modal-box';"
          "  contentFn(box, function() { document.body.removeChild(overlay); });"
          "  overlay.appendChild(box);"
          "  overlay.addEventListener('click', function(e) { if (e.target === overlay) document.body.removeChild(overlay); });"
          "  document.body.appendChild(overlay);"
          "  return overlay;"
          "};"
          "window.showAlert = function(msg) {"
          "  showModal(function(box, close) {"
          "    box.innerHTML = '<h4>' + msg + '</h4>';"
          "    var btns = document.createElement('div');"
          "    btns.className = 'modal-buttons';"
          "    var ok = document.createElement('button');"
          "    ok.textContent = 'OK';"
          "    ok.className = 'btn btn-primary';"
          "    ok.onclick = close;"
          "    btns.appendChild(ok);"
          "    box.appendChild(btns);"
          "  });"
          "};"
          "window.showConfirm = function(msg, onYes) {"
          "  showModal(function(box, close) {"
          "    box.innerHTML = '<h4>' + msg + '</h4>';"
          "    var btns = document.createElement('div');"
          "    btns.className = 'modal-buttons';"
          "    var yes = document.createElement('button');"
          "    yes.textContent = 'Yes';"
          "    yes.className = 'btn btn-success';"
          "    yes.onclick = function() { close(); onYes(); };"
          "    var no = document.createElement('button');"
          "    no.textContent = 'Cancel';"
          "    no.className = 'btn btn-danger';"
          "    no.onclick = close;"
          "    btns.appendChild(yes);"
          "    btns.appendChild(no);"
          "    box.appendChild(btns);"
          "  });"
          "};";

  // LED/Button Settings
  html += "function saveLedButtonSettings() {"
          "  var ledPin = document.getElementById('led-pin').value;"
          "  var buttonPin = document.getElementById('button-pin').value;"
          "  if (ledPin < 0 || ledPin > 48) { showAlert('LED pin must be 0-48'); return; }"
          "  if (buttonPin < 0 || buttonPin > 48) { showAlert('Button pin must be 0-48'); return; }"
          "  showConfirm('Save LED/Button settings and reboot?', function() {"
          "    fetch('/api/save-led-button-settings', {"
          "      method: 'POST',"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},"
          "      body: 'ledpin=' + ledPin + '&buttonpin=' + buttonPin"
          "    }).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}"
          "function resetLedButtonSettings() {"
          "  showConfirm('Reset LED/Button settings to default and reboot?', function() {"
          "    fetch('/api/reset-led-button-settings', {method: 'POST'}).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}";

  // OLED Settings
  html += "function saveOledSettings() {"
          "  var oledEnabled = document.getElementById('oled-enable').checked ? '1' : '0';"
          "  var i2cSda = document.getElementById('i2c-sda').value;"
          "  var i2cScl = document.getElementById('i2c-scl').value;"
          "  var oledAddr = document.getElementById('oled-addr').value;"
          "  var oledWidth = document.getElementById('oled-width').value;"
          "  var oledHeight = document.getElementById('oled-height').value;"
          "  if (i2cSda < 0 || i2cSda > 48) { showAlert('I2C SDA pin must be 0-48'); return; }"
          "  if (i2cScl < 0 || i2cScl > 48) { showAlert('I2C SCL pin must be 0-48'); return; }"
          "  var addrUpper = oledAddr.toUpperCase(); if (addrUpper != '0X3C' && addrUpper != '0X3D') { showAlert('OLED I2C address must be 0x3C or 0x3D'); return; }"
          "  if (oledWidth < 64 || oledWidth > 256) { showAlert('OLED width must be 64-256'); return; }"
          "  if (oledHeight < 32 || oledHeight > 128) { showAlert('OLED height must be 32-128'); return; }"
          "  showConfirm('Save OLED settings and reboot?', function() {"
          "    fetch('/api/save-oled-settings', {"
          "      method: 'POST',"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},"
          "      body: 'oledenabled=' + oledEnabled + '&i2csda=' + i2cSda + '&i2cscl=' + i2cScl + '&oledaddr=' + oledAddr + '&oledwidth=' + oledWidth + '&oledheight=' + oledHeight"
          "    }).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}"
          "function resetOledSettings() {"
          "  showConfirm('Reset OLED settings to default and reboot?', function() {"
          "    fetch('/api/reset-oled-settings', {method: 'POST'}).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}";

  // SD Card Settings
  html += "function saveSdCardSettings() {"
          "  var sdEnabled = document.getElementById('sdcard-enabled').checked ? '1' : '0';"
          "  var spiMiso = document.getElementById('spi-miso').value;"
          "  var spiMosi = document.getElementById('spi-mosi').value;"
          "  var spiSclk = document.getElementById('spi-sclk').value;"
          "  var sdCs = document.getElementById('sd-cs').value;"
          "  showConfirm('Save SD Card settings and reboot?', function() {"
          "    fetch('/api/save-sdcard-settings', {"
          "      method: 'POST',"
          "      headers: {'Content-Type': 'application/x-www-form-urlencoded'},"
          "      body: 'sdcard_en=' + sdEnabled + '&spi_miso=' + spiMiso + '&spi_mosi=' + spiMosi + '&spi_sclk=' + spiSclk + '&sd_cs=' + sdCs"
          "    }).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}"
          "function resetSdCardSettings() {"
          "  showConfirm('Reset SD Card settings to default and reboot?', function() {"
          "    fetch('/api/reset-sdcard-settings', {method: 'POST'}).then(r => r.text()).then(msg => {"
          "      showAlert(msg + '<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    });"
          "  });"
          "}";

  // Save All & Reboot
  html += "function saveAllHardwareSettings() {"
          "  showConfirm('Save all hardware settings and reboot?', function() {"
          "    var post = function(url, body) {"
          "      return fetch(url, { method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body: body });"
          "    };"
          "    var lPin = document.getElementById('led-pin').value;"
          "    var bPin = document.getElementById('button-pin').value;"
          "    var oledEn = document.getElementById('oled-enable').checked ? '1' : '0';"
          "    var sda = document.getElementById('i2c-sda').value;"
          "    var scl = document.getElementById('i2c-scl').value;"
          "    var oAddr = document.getElementById('oled-addr').value;"
          "    var oW = document.getElementById('oled-width').value;"
          "    var oH = document.getElementById('oled-height').value;"
          "    var sdEn = document.getElementById('sdcard-enabled').checked ? '1' : '0';"
          "    var sMiso = document.getElementById('spi-miso').value;"
          "    var sMosi = document.getElementById('spi-mosi').value;"
          "    var sSclk = document.getElementById('spi-sclk').value;"
          "    var sCsPin = document.getElementById('sd-cs').value;"
          "    post('/api/save-led-button-settings', 'ledpin=' + lPin + '&buttonpin=' + bPin)"
          "    .then(function() { return post('/api/save-oled-settings', 'oledenabled=' + oledEn + '&i2csda=' + sda + '&i2cscl=' + scl + '&oledaddr=' + oAddr + '&oledwidth=' + oW + '&oledheight=' + oH); })"
          "    .then(function() { return post('/api/save-sdcard-settings', 'sdcard_en=' + sdEn + '&spi_miso=' + sMiso + '&spi_mosi=' + sMosi + '&spi_sclk=' + sSclk + '&sd_cs=' + sCsPin); })"
          "    .then(function() {"
          "      showAlert('All hardware settings saved.<br><br>The device will now reboot.');"
          "      fetch('/api/reboot', {method: 'POST'});"
          "      document.body.innerHTML = '<div style=\"display:flex;justify-content:center;align-items:center;height:100vh;font-family:sans-serif;font-size:24px;\">Rebooting... Page will reload in 10 seconds.</div>';"
          "      setTimeout(function() { location.reload(); }, 10000);"
          "    }).catch(function(err) {"
          "      showAlert('Error saving settings: ' + err);"
          "    });"
          "  });"
          "}";

  html += "</script>";

  html += "</div>"; // Close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SYSTEM_HARDWARE_H
