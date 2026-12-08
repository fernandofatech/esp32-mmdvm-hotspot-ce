/*
 * web_handlers_profiles.h - Configuration profile routes (system_profiles.h)
 *
 *   GET  /api/profiles        list (no passwords: only whether one is saved)
 *   POST /api/profile-save    n, name   save the current network/radio settings as profile n
 *   POST /api/profile-load    n         apply, save as current, reconnect (restart only if needed)
 *   POST /api/profile-rename  n, name
 *   POST /api/profile-delete  n
 *
 * Protected by the global login middleware like every other settings route.
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#ifndef WEB_HANDLERS_PROFILES_H
#define WEB_HANDLERS_PROFILES_H

void registerProfileRoutes();

#endif // WEB_HANDLERS_PROFILES_H
