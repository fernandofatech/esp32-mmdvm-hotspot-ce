/*
 * One lock for the shared Preferences object ("mmdvm" namespace). Settings are saved from the web,
 * Wi-Fi, screen, console and network tasks; when two of them overlapped, one end() closed the
 * other's handle in the middle of its writes (lost settings, a false "NVS full?" warning).
 * Recursive: saveSettings() may run inside a block that already holds it.
 */
#pragma once
#include <Arduino.h>

inline SemaphoreHandle_t prefsMutex()
{
  static SemaphoreHandle_t m = xSemaphoreCreateRecursiveMutex();
  return m;
}

// Holds the lock for the rest of the block: put it right before preferences.begin()
struct PrefsGuard {
  bool ok;
  PrefsGuard() { ok = xSemaphoreTakeRecursive(prefsMutex(), pdMS_TO_TICKS(5000)) == pdTRUE; }
  ~PrefsGuard() { if (ok) xSemaphoreGiveRecursive(prefsMutex()); }
  PrefsGuard(const PrefsGuard &) = delete;
  PrefsGuard &operator=(const PrefsGuard &) = delete;
};
