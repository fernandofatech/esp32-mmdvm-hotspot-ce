// Host tests for the configuration profiles (JSON round trip, names, next profile): make -C test
#include <cstdio>
#include "src/system/profile_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static ProfileData sample() {
  ProfileData p;
  p.name = "Casa \"QTH\"";
  p.server = "3021.master.brandmeister.network";
  p.server2 = "3022.master.brandmeister.network";
  p.port = 62031; p.lport = 62032;
  p.options = "TS2=91;SINGLE=1\\x";
  p.essid = 7; p.rx = 433800000; p.tx = 438800000; p.cc = 1; p.power = 100;
  p.single = true; p.favs = "91=World-wide;724=Brasil;7242=SP";
  p.tg = 724;
  return p;
}

static void testRoundTrip() {
  ProfileData a = sample(), b;
  std::string j = profileToJson(a);
  CHECK(j.find("pass") == std::string::npos);                 // no password in the file
  CHECK(profileFromJson(j.c_str(), b));
  CHECK(b.name == a.name && b.server == a.server && b.server2 == a.server2 && b.options == a.options);
  CHECK(b.port == 62031 && b.lport == 62032 && b.essid == 7 && b.rx == 433800000 && b.tx == 438800000);
  CHECK(b.cc == 1 && b.power == 100 && b.single && !b.espnow && b.favs == a.favs && b.tg == 724);
  CHECK(profileValid(b));
  ProfileData c;
  CHECK(profileFromJson(" { \"name\" : \"Rua\\u00e7\\n\" , \"espnow\":true, \"rx\":430000000,\"tx\":430000000, \"x\":\"?\"}", c));
  CHECK(c.name == "Rua\xC3\xA7\n" && c.espnow && c.server.empty() && c.port == 62031);
  CHECK(profileValid(c));                                     // ESP-NOW needs no server
  CHECK(profileFromJson("{}", c));
  CHECK(!profileValid(c));
  CHECK(!profileFromJson("", c));
  CHECK(!profileFromJson("{\"name\":\"open", c));
  CHECK(!profileFromJson("{\"name\" \"x\"}", c));
  CHECK(!profileFromJson("{\"rx\":-1}", c));
  CHECK(!profileFromJson(nullptr, c));
}

static void testXlx() {
  ProfileData a = sample(), b;
  CHECK(profileToJson(a).find("xlx") == std::string::npos);       // no XLX: the file stays as before
  CHECK(profileFromJson(profileToJson(a).c_str(), b) && b.xlx.empty() && b.xlxmod == "A");
  a.xlx = "950"; a.xlxmod = "D"; a.xlxhost = "158.64.26.134";
  CHECK(profileFromJson(profileToJson(a).c_str(), b));
  CHECK(b.xlx == "950" && b.xlxmod == "D" && b.xlxhost == "158.64.26.134");
  CHECK(b.server == a.server && b.options == a.options);           // the master settings stay in the profile
  CHECK(profileValid(b));
  b.xlxmod = "1"; CHECK(!profileValid(b)); b.xlxmod = "D";
  b.xlx = "95"; CHECK(!profileValid(b)); b.xlx = "950";
  b.xlxhost = "1234567890.123456"; CHECK(!profileValid(b));
}

static void testValid() {
  ProfileData p = sample();
  p.cc = 16; CHECK(!profileValid(p)); p.cc = 0; CHECK(profileValid(p));
  p.essid = 100; CHECK(!profileValid(p)); p.essid = 99; CHECK(profileValid(p));
  p.port = 0; CHECK(!profileValid(p)); p.port = 62031;
  p.rx = 4338000; CHECK(!profileValid(p)); p.rx = 433800000;
  p.server = ""; CHECK(!profileValid(p));
}

static void testNames() {
  CHECK(profileCleanName("  Home  ") == "Home");
  CHECK(profileCleanName("abcdefghijklmnopqrstuvwxyz") == "abcdefghijklmnop");
  CHECK(profileCleanName("S\xC3\xA3o Paulo centro leste") == "S\xC3\xA3o Paulo centro");   // 16 characters, not bytes
  CHECK(profileCleanName("a\tb\nc") == "abc");
  CHECK(profileCleanName("   ").empty());
  CHECK(profileCleanName("123456789012345 7") == "123456789012345");                    // no trailing space
  CHECK(profileDefaultName(3) == "Profile 3");
}

static void testNext() {
  bool none[PROFILE_MAX] = {false, false, false, false, false};
  bool one[PROFILE_MAX] = {false, true, false, false, false};
  bool two[PROFILE_MAX] = {true, false, false, true, false};
  bool all[PROFILE_MAX] = {true, true, true, true, true};
  CHECK(profileNextIndex(none, 0) == -1);
  CHECK(profileNextIndex(one, 2) == -1);
  CHECK(profileNextIndex(two, 1) == 4);
  CHECK(profileNextIndex(two, 4) == 1);
  CHECK(profileNextIndex(two, 0) == 1);
  CHECK(profileNextIndex(two, 2) == 4);                       // active was deleted: the next one after it
  CHECK(profileNextIndex(all, 5) == 1);
  CHECK(profileNextIndex(all, 3) == 4);
}

static void testFavs() {
  CHECK(profileFavCount("") == 0);
  CHECK(profileFavCount("91") == 1);
  CHECK(profileFavCount("91=World-wide;724=Brasil;;7242") == 3);
}

int main() {
  testRoundTrip();
  testXlx();
  testValid();
  testNames();
  testNext();
  testFavs();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
