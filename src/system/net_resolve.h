/*
 * ESP32 MMDVM Hotspot - Community Edition
 * Copyright (c) 2025-2026 PD2EMC and PD8JO; CE changes by fernandofatech
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root.
 */

/*
 * net_resolve.h - host name to IPv4 address, safe from any task
 *
 * WiFi.hostByName() (Arduino core 3.x, NetworkManager::hostByName) calls dns_clear_cache() whenever
 * the interface addresses changed since its last call, from the caller's task and without the lwIP
 * core lock. A DNS lookup still pending at that moment (the SNTP client looks up pool.ntp.org) gets
 * its callback right there, SNTP then touches the lwIP timers, and lwIP asserts:
 *   "assert failed: sys_untimeout ... (Required to lock TCPIP core functionality!)"
 * Seen as a panic in the DMR task after a Wi-Fi reconnect (core dump 2026-12-13). lwip_getaddrinfo()
 * goes through the tcpip thread and is safe from any task; the lwIP DNS cache keeps its own TTLs.
 */
#pragma once
#include <Arduino.h>
#include <IPAddress.h>
#include <lwip/netdb.h>
#include <lwip/sockets.h>

// 1 = resolved (same return convention as WiFi.hostByName), 0 = not found
static inline int netHostByName(const char *host, IPAddress &out)
{
  if (!host || !*host) return 0;
  if (out.fromString(host)) return 1;
  struct addrinfo hints;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_INET;            // masters, reflectors and DAPNET are reached over IPv4
  hints.ai_socktype = SOCK_DGRAM;
  struct addrinfo *res = nullptr;
  if (lwip_getaddrinfo(host, nullptr, &hints, &res) != 0 || !res) return 0;
  struct sockaddr_in *a = (struct sockaddr_in *)res->ai_addr;
  out = IPAddress(a->sin_addr.s_addr);
  lwip_freeaddrinfo(res);
  return 1;
}
