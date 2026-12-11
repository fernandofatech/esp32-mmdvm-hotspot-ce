// Host tests for the DMR master list parser (pistar.uk DMR_Hosts.txt): make -C test
// Optional: ./test_dmrhosts <DMR_Hosts.txt> also parses a real file and prints the count per network.
#include <cstdio>
#include <cstring>
#include "src/system/dmrhost_logic.h"

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

int main(int argc, char **argv) {
  DmrHostEntry e;
  CHECK(dmrParseHostLine("BM_7242_Brazil\t7242\t7242.master.brandmeister.network\tpassw0rd\t62031", e));
  CHECK(!strcmp(e.name, "7242 Brazil") && !strcmp(e.network, "BrandMeister") && e.port == 62031 && e.password[0] == 0);
  CHECK(dmrParseHostLine("TGIF_Network\t31665\ttgif.network\tpassw0rd\t62031", e));
  CHECK(!strcmp(e.name, "TGIF") && !strcmp(e.network, "TGIF") && e.password[0] == 0);
  CHECK(dmrParseHostLine("FreeDMR_Brazil  0  freedmr.network365.com.br  passw0rd  62031", e));
  CHECK(!strcmp(e.network, "FreeDMR") && !strcmp(e.password, "passw0rd"));
  CHECK(dmrParseHostLine("FD_ADN_Brazil\t7241\t7241.adn.systems\tpassw0rd\t62031", e) && !strcmp(e.network, "ADN Systems"));
  CHECK(dmrParseHostLine("DMR+_IPSC2-Brazil\t0\t201.62.48.62\tPASSWORD\t55555", e) && e.port == 55555 && !strcmp(e.network, "DMR+ (IPSC2)"));
  CHECK(!dmrParseHostLine("XLX_300\t0\t1.2.3.4\tpassw0rd\t62030", e));       // XLX has its own list
  CHECK(!dmrParseHostLine("DMRGateway\t0\t127.0.0.1\tnone\t62031", e));     // local entries
  CHECK(!dmrParseHostLine("# a comment line", e));
  CHECK(!dmrParseHostLine("BM_1\t1\thost", e));                           // too few fields
  CHECK(!dmrParseHostLine("BM_1\t1\thost\tpw\t99999", e));                // port out of range
  CHECK(!dmrParseHostLine("Unknown_Net\t1\thost\tpw\t62031", e));
  if (argc > 1) {
    FILE *f = fopen(argv[1], "r");
    if (f) {
      char line[256];
      int per[DMR_HOST_GROUP_COUNT] = {0}, total = 0;
      while (fgets(line, sizeof(line), f)) if (dmrParseHostLine(line, e)) { per[e.group]++; total++; }
      fclose(f);
      printf("%d masters:", total);
      for (int i = 0; i < DMR_HOST_GROUP_COUNT; i++) printf(" %s %d,", DMR_HOST_GROUPS[i], per[i]);
      printf("\n");
      CHECK(total > 50 && per[0] > 20);
    }
  }
  printf("dmrhosts: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
