// Host tests for the jitter test, support file redaction and APRS helpers: make -C test
#include <cstdio>
#include <cstring>
#include "src/system/ce_extras_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void testJitter() {
  uint32_t steady[] = {30, 32, 31, 30, 33, 31, 30, 32, 31, 30};
  JitterSummary s = jitterSummarize(steady, 10, 10);
  CHECK(s.minMs == 30 && s.maxMs == 33);
  CHECK(s.lost == 0 && s.lossPct == 0);
  CHECK(s.avgMs > 30.9f && s.avgMs < 31.1f);
  CHECK(s.jitterMs > 1.4f && s.jitterMs < 1.6f);   // |2|+|1|+|1|+|3|+|2|+|1|+|2|+|1|+|1| = 14 / 9
  CHECK(s.verdict == JV_GOOD);

  uint32_t jumpy[] = {40, 120, 45, 130, 50, 140, 40, 120, 45, 130};
  s = jitterSummarize(jumpy, 10, 10);
  CHECK(s.jitterMs > 80 && s.jitterMs < 90);
  CHECK(s.verdict == JV_ROBOTIC);

  s = jitterSummarize(steady, 10, 13);              // 3 of 13 lost = 23 %
  CHECK(s.lost == 3);
  CHECK(s.verdict == JV_BAD);
  s = jitterSummarize(steady, 10, 10 + 1);          // 1 of 11 lost = 9 %: audible
  CHECK(s.verdict == JV_ROBOTIC);

  uint32_t far[] = {450, 455, 452};
  CHECK(jitterSummarize(far, 3, 3).verdict == JV_BAD);
  CHECK(jitterSummarize(nullptr, 0, 30).verdict == JV_BAD);   // nothing answered
  CHECK(jitterSummarize(nullptr, 0, 30).lost == 30);
  uint32_t one[] = {25};
  s = jitterSummarize(one, 1, 1);
  CHECK(s.jitterMs == 0 && s.verdict == JV_GOOD);
  CHECK(strcmp(jitterVerdictText(JV_ROBOTIC), "may sound robotic") == 0);
}

static void testSecrets() {
  const char *secret[] = {"web_pass", "wifi_pass3", "wifi_ap_pass", "dmr_pass", "bm_pass", "password", "mqtt_pass",
                          "mqtt_cmd_tok", "tg_token", "tg_chat_id", "dapnet_key", "dp_key", "hp_pass", "ota_pass",
                          "wg_priv_key", "wg_pub_key", "some_new_api_key", "NEW_TOKEN", "x_secret", "wifi_psk", "auth_x"};
  for (const char *k : secret) CHECK(ceIsSecretKey(k));
  const char *plain[] = {"callsign", "dmr_id", "wifi_ssid", "wifi_ssid3", "mqtt_user", "button_pin", "led_pin",
                         "dmr_server", "aprs_en", "aprs_lat", "tft_lang", "web_user", "hp_user", ""};
  for (const char *k : plain) CHECK(!ceIsSecretKey(k));
  CHECK(!ceIsSecretKey(nullptr));
}

static void testAprs() {
  CHECK(aprsPasscode("N0CALL") == 13023);           // the example published with the algorithm
  CHECK(aprsPasscode("n0call") == 13023);           // case does not matter
  CHECK(aprsPasscode("N0CALL-10") == 13023);        // the SSID does not count
  CHECK(aprsPasscode("PU2TQF") == 16549);
  CHECK(aprsPasscode("W1AW") == 25988);
  CHECK(aprsPasscode("") == (0x73e2 & 0x7fff));

  char b[32];
  CHECK(aprsFormatLat(52.0907, b, sizeof(b)) && strcmp(b, "5205.44N") == 0);
  CHECK(aprsFormatLat(-22.9519, b, sizeof(b)) && strcmp(b, "2257.11S") == 0);
  CHECK(aprsFormatLon(5.1214, b, sizeof(b)) && strcmp(b, "00507.28E") == 0);
  CHECK(aprsFormatLon(-43.2105, b, sizeof(b)) && strcmp(b, "04312.63W") == 0);
  CHECK(aprsFormatLat(10.99999, b, sizeof(b)) && strcmp(b, "1100.00N") == 0);   // rounding into the next degree
  CHECK(!aprsFormatLat(91, b, sizeof(b)));
  CHECK(!aprsFormatLon(-181, b, sizeof(b)));

  char body[96];
  CHECK(aprsPositionBody(52.0907, 5.1214, "/r", "ESP32 MMDVM Hotspot 438.8000 MHz CC1", body, sizeof(body)));
  CHECK(strcmp(body, "!5205.44N/00507.28Er" "ESP32 MMDVM Hotspot 438.8000 MHz CC1") == 0);
  CHECK(aprsPositionBody(0, 0, "", "", body, sizeof(body)) && strcmp(body, "!0000.00N/00000.00Er") == 0);
  CHECK(!aprsPositionBody(52, 5, "/r", "a very long comment that will not fit in this small buffer at all", body, 30));
}

int main() {
  testJitter();
  testSecrets();
  testAprs();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
