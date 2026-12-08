#include "../include/web_assets.h"
/*
 * diag_tools.h - "Diagnostics" card of the System Status page: network jitter test and support file
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Requested by users (ideas from Pi-Star / WPSD). Data: /api/jitter, /api/support-bundle.
 */
#ifndef WEB_DIAG_TOOLS_H
#define WEB_DIAG_TOOLS_H

#include <Arduino.h>

inline String getDiagToolsHTML()
{
  String h;
  h.reserve(4200);
  h += "<div class='card' id='diag-tools' style='margin-top:20px;'><h3>Diagnostics</h3><p style='font-size:0.9em;'>Network jitter test: 30 pings to the DMR master, one per second. Shows whether your internet connection is steady enough for clean voice.</p><button class='btn' id='jit-btn' onclick='jitStart()'>Run jitter test</button><div id='jit-run' style='display:none;margin:8px 0;'><span>Testing...</span> <span id='jit-prog'></span></div><div id='jit-err' style='display:none;margin:8px 0;color:#dc3545;'>The connection to the master was lost during the test.</div><div id='jit-nc' style='display:none;margin:8px 0;color:#dc3545;'>Not connected to a DMR master: the test needs a working connection.</div><div id='jit-busy' style='display:none;margin:8px 0;'>A test is already running.</div><div id='jit-res' style='display:none;margin:8px 0;'><div class='metric'><span class='metric-label'>Round trip</span><span class='metric-value'><span>min</span> <b id='jit-min'></b> ms &middot; <span>avg</span> <b id='jit-avg'></b> ms &middot; <span>max</span> <b id='jit-max'></b> ms</span></div><div class='metric'><span class='metric-label'>Jitter</span><span class='metric-value'><b id='jit-jit'></b> ms</span></div><div class='metric'><span class='metric-label'>Lost pings</span><span class='metric-value'><b id='jit-lost'></b></span></div><div class='metric'><span class='metric-label'>Verdict</span><span class='metric-value'><b id='jit-v0' style='display:none;color:#28a745;'>Good for voice</b><b id='jit-v1' style='display:none;color:#fd7e14;'>May sound robotic</b><b id='jit-v2' style='display:none;color:#dc3545;'>Bad: expect broken audio</b></span></div></div><hr style='margin:15px 0;border:none;border-top:1px solid var(--border-color);'><p style='font-size:0.9em;'>Support file: version, status, diagnosis, counters, settings and the recent log in one text file. Passwords, keys and tokens are removed. Attach it to your bug report.</p><a class='btn' href='/api/support-bundle' style='display:inline-block;text-decoration:none;'>Download support file</a></div><script src='/js/diag-tools-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/diag-tools-1.js
  return h;
}

#endif // WEB_DIAG_TOOLS_H
