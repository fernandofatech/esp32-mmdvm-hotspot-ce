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
 * system_rfcmd.h - Remote commands from the user's radio and assisted frequency calibration
 *
 * Remote commands (requested by users, like Pi-Star RemoteCommand): with the option on, a private
 * call from the owner's own DMR ID to 999001..999005 runs a command on the hotspot instead of going
 * to the network. The table and the rules are in rfcmd_logic.h.
 *
 * Calibration (requested by users, like Pi-Star's MMDVMCal): the knob screen "Calibrate" moves the
 * RX offset while the user keys up, and shows the BER of each transmission. A new offset is sent to
 * the modem between transmissions (modem task), no restart needed.
 */
#ifndef SYSTEM_RFCMD_H
#define SYSTEM_RFCMD_H

#include <Arduino.h>
#include "src/system/rfcmd_logic.h"

// ---- Remote commands ----
extern bool rfCmdEnabled;                 // NVS "dmr_rfcmd", default off
// Queue a command for the worker task (never blocks the DMR task). False if the queue is full.
bool rfCmdPost(uint32_t cmd);
// Short label of a command for logs and the console ("restart", "reconnect", ...)
const char *rfCmdName(uint32_t cmd);

// Hook for "next profile" (999002). The default (weak) version returns false: no profiles in this
// build. A profiles feature defines a strong bool profileNext() that switches and returns true.
bool profileNext();

// ---- Calibration ----
extern bool calibTxFollowEnabled;         // NVS "cal_txfollow", default on: TX moves with RX
extern volatile bool dmrCalibActive;      // Calibrate screen open: RF calls are not sent to the network
extern volatile bool modemRetuneRequested;// send the frequencies (with the offsets) to the modem again

// RF quality from the DMR task (mmdvm_dmr.cpp): BER of the call on the air (onAir = true) or of the
// last one; -1 = nothing measured. seq goes up by one each time a call's BER is final.
float dmrRfBer(bool &onAir);
uint32_t dmrRfBerSeq();
float dmrRfLastBer();

// ---- CW text (used by the remote command "IP address in CW") ----
// Asks the modem task to send this text in CW (instead of the callsign) at the next free moment.
void cwidSendText(const String &text);
// Modem task: the pending text, if any (cleared when taken).
bool cwidTakeText(String &out);

#endif
