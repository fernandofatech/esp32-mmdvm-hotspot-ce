// Host tests for XLX over DMR (list parsing, modules, numbers): make -C test
#include <cstdio>
#include <cstring>
#include "src/mmdvm/xlx_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void testModules() {
  CHECK(xlxModuleTg('A') == 4001);
  CHECK(xlxModuleTg('d') == 4004);
  CHECK(xlxModuleTg('Z') == 4026);
  CHECK(xlxModuleTg(0) == 0 && xlxModuleTg('1') == 0 && xlxModuleTg('[') == 0);
  CHECK(xlxTgModule(4001) == 'A' && xlxTgModule(4026) == 'Z');
  CHECK(xlxTgModule(4000) == 0 && xlxTgModule(4027) == 0 && xlxTgModule(9) == 0);
  for (char m = 'A'; m <= 'Z'; m++) CHECK(xlxTgModule(xlxModuleTg(m)) == m);
  CHECK(xlxParseModule("D") == 'D' && xlxParseModule(" e ") == 'E' && xlxParseModule("4004") == 'D');
  CHECK(xlxParseModule("4017\r\n") == 'Q');
  CHECK(xlxParseModule("4000") == 0 && xlxParseModule("4027") == 0 && xlxParseModule("") == 0);
  CHECK(xlxParseModule("AB") == 0 && xlxParseModule("7") == 0 && xlxParseModule(nullptr) == 0);
}

static void testModuleCalls() {
  uint32_t c[2] = {0, 0};
  CHECK(xlxModuleCalls(0, 'D', c) == 1 && c[0] == 4004);                 // after a login: just link
  CHECK(xlxModuleCalls('D', 'E', c) == 2 && c[0] == 4000 && c[1] == 4005);   // another module: 4000 first
  CHECK(xlxModuleCalls('D', 'D', c) == 0);                                // already there
  CHECK(xlxModuleCalls('D', 0, c) == 1 && c[0] == 4000);                 // unlink
  CHECK(xlxModuleCalls(0, 0, c) == 0);
}

static void testNumbers() {
  char n[4];
  CHECK(xlxNormaliseNumber("950", n) && !strcmp(n, "950"));
  CHECK(xlxNormaliseNumber("xlx950", n) && !strcmp(n, "950"));
  CHECK(xlxNormaliseNumber("XLX 950 ", n) && !strcmp(n, "950"));
  CHECK(xlxNormaliseNumber("95", n) && !strcmp(n, "095"));
  CHECK(xlxNormaliseNumber("7", n) && !strcmp(n, "007"));
  CHECK(xlxNormaliseNumber("00a", n) && !strcmp(n, "00A"));
  CHECK(xlxNormaliseNumber("yek", n) && !strcmp(n, "YEK"));
  CHECK(!xlxNormaliseNumber("9500", n));
  CHECK(!xlxNormaliseNumber("0A", n));          // letters need all three characters
  CHECK(!xlxNormaliseNumber("", n) && !xlxNormaliseNumber("XLX", n) && !xlxNormaliseNumber("9-5", n));
  CHECK(!xlxNormaliseNumber("950 D", n) && !xlxNormaliseNumber(nullptr, n));
  CHECK(xlxValidIpv4("44.31.166.9") && xlxValidIpv4("0.0.0.0") && xlxValidIpv4("255.255.255.255"));
  CHECK(!xlxValidIpv4("256.1.1.1") && !xlxValidIpv4("1.2.3") && !xlxValidIpv4("1.2.3.4.5"));
  CHECK(!xlxValidIpv4("xlx950.example.org") && !xlxValidIpv4("1..2.3") && !xlxValidIpv4("") && !xlxValidIpv4("1.2.3.1234"));
}

static void testHostLines() {
  XlxReflector r;
  CHECK(xlxParseHostLine("950;44.31.166.9;4004", r));
  CHECK(!strcmp(r.num, "950") && !strcmp(r.host, "44.31.166.9") && r.module == 'D' && !r.country[0]);
  CHECK(xlxParseHostLine("00A;94.177.201.198;4001\r", r) && !strcmp(r.num, "00A") && r.module == 'A');
  CHECK(xlxParseHostLine("YEK;202.225.152.17;4017", r) && !strcmp(r.num, "YEK") && r.module == 'Q');
  CHECK(xlxParseHostLine("123;1.2.3.4", r) && r.module == 0);                    // no module column
  CHECK(xlxParseHostLine("XLX001\t217.154.120.107", r) && !strcmp(r.num, "001") && !strcmp(r.host, "217.154.120.107"));
  CHECK(xlxParseHostLine("XLX002   223.95.197.217  ", r) && !strcmp(r.host, "223.95.197.217") && r.module == 0);
  CHECK(!xlxParseHostLine("# XLX Hosts Below", r));
  CHECK(!xlxParseHostLine("#########", r));
  CHECK(!xlxParseHostLine("", r) && !xlxParseHostLine("   ", r) && !xlxParseHostLine(nullptr, r));
  CHECK(!xlxParseHostLine("950;xlx950.example.org;4004", r));                  // addresses are IPv4
  CHECK(!xlxParseHostLine("95000;1.2.3.4;4004", r));
  CHECK(!xlxParseHostLine("950", r));
}

static const char *XML[] = {
  "<XLXAPI>",
  "   <query>GetReflectorList</query>",
  "   <answer>",
  "      <reflectorlist>",
  "         <reflector>",
  "            <name>XLX000</name>",
  "            <lastip>168.110.61.35</lastip>   ",
  "            <dashboardurl>http://168.110.61.35/index.php</dashboardurl> ",
  "            <country>TOKYO, JAPAN</country>",
  "            <comment>Club &amp; friends</comment>",
  "         </reflector>",
  "         <reflector>",
  "            <name>XLX9Z1</name>",
  "            <lastip>5.6.7.8</lastip>",
  "            <country>R&amp;D &lt;test&gt;</country>",
  "         </reflector>",
  "         <reflector>",
  "            <name>XLX950</name>",
  "            <lastip></lastip>",                    // no address: skipped
  "            <country>Brazil</country>",
  "         </reflector>",
  "         <reflector>",
  "            <name>XLX002</name>",
  "            <lastip>223.95.197.217</lastip>",
  "            <country>\xE4\xB8\xAD\xE5\x9B\xBD-\xE5\xAE\x89\xE5\xBE\xBD \xE4\xB8\xAD\xE5\x9B\xBD-\xE5\xAE\x89\xE5\xBE\xBD</country>",
  "         </reflector>",
  "      </reflectorlist>",
  "   </answer>",
  "</XLXAPI>",
};

static void testXml() {
  XlxXmlState st;
  XlxReflector out[8], r;
  int n = 0;
  for (const char *l : XML) if (xlxXmlFeed(st, l, r)) out[n++] = r;
  CHECK(n == 3);
  CHECK(!strcmp(out[0].num, "000") && !strcmp(out[0].host, "168.110.61.35") && !strcmp(out[0].country, "TOKYO, JAPAN"));
  CHECK(out[0].module == 0);
  CHECK(!strcmp(out[1].num, "9Z1") && !strcmp(out[1].country, "R&D <test>"));
  CHECK(!strcmp(out[2].num, "002"));
  // 26 bytes at most and never half a UTF-8 character (3-byte characters: 8 of them = 24 bytes)
  size_t len = strlen(out[2].country);
  CHECK(len <= 26);
  CHECK(len == 24 || len == 25);
  bool ok = true;
  for (size_t i = 0; i < len; ) {
    unsigned char c = out[2].country[i];
    size_t need = c < 0x80 ? 1 : c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : 2;
    if (i + need > len) ok = false;
    i += need;
  }
  CHECK(ok);
  char buf[8];
  CHECK(xlxXmlTag("<name>  XLX123 </name>", "name", buf, sizeof(buf)) && !strcmp(buf, "XLX123"));
  CHECK(!xlxXmlTag("<lastip>1.2.3.4</lastip>", "name", buf, sizeof(buf)));
}

static void testList() {
  XlxReflector e[6];
  memset(e, 0, sizeof(e));
  const char *lines[] = {"950;1.1.1.1;4004", "001;2.2.2.2;4001", "00A;3.3.3.3;4002", "950;9.9.9.9;4005"};
  int count = 0;
  for (const char *l : lines) if (xlxParseHostLine(l, e[count])) count++;
  CHECK(count == 4);
  count = xlxSortUnique(e, count);
  CHECK(count == 3);
  CHECK(!strcmp(e[0].num, "001") && !strcmp(e[1].num, "00A") && !strcmp(e[2].num, "950"));
  CHECK(xlxFindIndex(e, count, "00A") == 1 && xlxFindIndex(e, count, "950") == 2 && xlxFindIndex(e, count, "002") < 0);
  // registry names: fill in, or append a reflector the host file does not have
  XlxReflector info;
  memset(&info, 0, sizeof(info));
  strcpy(info.num, "950"); strcpy(info.host, "7.7.7.7"); strcpy(info.country, "Brazil");
  int sorted = count;
  CHECK(xlxMergeInfo(e, sorted, count, 6, info) == 0);
  CHECK(!strcmp(e[2].country, "Brazil") && e[2].host[0] != '7');     // the host file's address stays
  strcpy(info.num, "777"); strcpy(info.country, "Lucky");
  CHECK(xlxMergeInfo(e, sorted, count, 6, info) == 1 && count == 4);
  count = xlxSortUnique(e, count);
  CHECK(count == 4 && !strcmp(e[3].num, "950") && !strcmp(e[2].num, "777") && e[2].module == 0);
  strcpy(info.num, "888");
  int full = 6;
  CHECK(xlxMergeInfo(e, count, full, 6, info) == 0);                  // no room
  char lab[16];
  xlxLabel("950", 'D', lab, sizeof(lab));
  CHECK(!strcmp(lab, "XLX950 D"));
  xlxLabel("950", 0, lab, sizeof(lab));
  CHECK(!strcmp(lab, "XLX950"));
}

int main() {
  testModules();
  testModuleCalls();
  testNumbers();
  testHostLines();
  testXml();
  testList();
  printf("test_xlx: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
