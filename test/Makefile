# Host unit tests: make -C test
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O1 -Wall -Wextra -I..
SRC = ../src/mmdvm/dmr_lc.cpp ../src/mmdvm/dmr_encode.cpp
AMBE = ../src/mmdvm/dmr_ambe.cpp ../src/mmdvm/ysf_codec.cpp

all: run

test_dmr: test_dmr.cpp $(SRC) $(AMBE)
	$(CXX) $(CXXFLAGS) -o $@ test_dmr.cpp $(SRC) $(AMBE)

test_ce: test_ce.cpp ../src/system/ce_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_ce.cpp

test_profiles: test_profiles.cpp ../src/system/profile_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_profiles.cpp

test_extras: test_extras.cpp ../src/system/ce_extras_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_extras.cpp

test_rfcmd: test_rfcmd.cpp ../src/system/rfcmd_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_rfcmd.cpp

test_bmapi: test_bmapi.cpp ../src/system/bm_api_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_bmapi.cpp

test_hose: test_hose.cpp ../src/system/hose_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_hose.cpp

test_dmrhosts: test_dmrhosts.cpp ../src/system/dmrhost_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_dmrhosts.cpp

test_ysf: test_ysf.cpp ../src/mmdvm/ysf_codec.cpp ../src/mmdvm/ysf_codec.h ../src/mmdvm/fcs_codec.cpp ../src/mmdvm/fcs_codec.h ../src/mmdvm/mmdvm_mode_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_ysf.cpp ../src/mmdvm/ysf_codec.cpp ../src/mmdvm/fcs_codec.cpp

test_dstar: test_dstar.cpp ../src/mmdvm/dstar_codec.cpp ../src/mmdvm/dstar_codec.h ../src/mmdvm/mmdvm_mode_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_dstar.cpp ../src/mmdvm/dstar_codec.cpp

test_ysf2dmr: test_ysf2dmr.cpp ../src/mmdvm/ysf2dmr_codec.cpp ../src/mmdvm/ysf2dmr_codec.h ../src/mmdvm/ysf_codec.cpp ../src/mmdvm/mmdvm_mode_logic.h $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ test_ysf2dmr.cpp ../src/mmdvm/ysf2dmr_codec.cpp ../src/mmdvm/ysf_codec.cpp $(SRC)

test_nxdn2dmr: test_nxdn2dmr.cpp ../src/mmdvm/nxdn2dmr_codec.cpp ../src/mmdvm/nxdn2dmr_codec.h ../src/mmdvm/ysf2dmr_codec.cpp ../src/mmdvm/nxdn_codec.cpp ../src/mmdvm/ysf_codec.cpp $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ test_nxdn2dmr.cpp ../src/mmdvm/nxdn2dmr_codec.cpp ../src/mmdvm/ysf2dmr_codec.cpp ../src/mmdvm/nxdn_codec.cpp ../src/mmdvm/ysf_codec.cpp $(SRC)

test_p25nxdn: test_p25nxdn.cpp ../src/mmdvm/p25_codec.cpp ../src/mmdvm/p25_codec.h ../src/mmdvm/nxdn_codec.cpp ../src/mmdvm/nxdn_codec.h ../src/mmdvm/tgrefl_logic.h ../src/mmdvm/ysf_codec.cpp
	$(CXX) $(CXXFLAGS) -o $@ test_p25nxdn.cpp ../src/mmdvm/p25_codec.cpp ../src/mmdvm/nxdn_codec.cpp ../src/mmdvm/ysf_codec.cpp

test_time_mark: test_time_mark.cpp ../src/system/time_mark.h
	$(CXX) $(CXXFLAGS) -I.. -o $@ test_time_mark.cpp

test_pocsag: test_pocsag.cpp ../src/mmdvm/pocsag_codec.h
	$(CXX) $(CXXFLAGS) -o $@ test_pocsag.cpp

test_xlx: test_xlx.cpp ../src/mmdvm/xlx_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_xlx.cpp

test_m17: test_m17.cpp ../src/mmdvm/m17_codec.cpp ../src/mmdvm/m17_codec.h ../src/mmdvm/ysf_codec.cpp
	$(CXX) $(CXXFLAGS) -o $@ test_m17.cpp ../src/mmdvm/m17_codec.cpp ../src/mmdvm/ysf_codec.cpp

test_tot: test_tot.cpp ../src/mmdvm/rf_tot.h
	$(CXX) $(CXXFLAGS) -o $@ test_tot.cpp

test_yd1053: test_yd1053.cpp ../src/mmdvm/pocsag_yd1053.h ../src/mmdvm/gb2312_table.h
	$(CXX) $(CXXFLAGS) -o $@ test_yd1053.cpp

test_pocsag_queue: test_pocsag_queue.cpp ../src/mmdvm/pocsag_queue.h
	$(CXX) $(CXXFLAGS) -o $@ test_pocsag_queue.cpp

run: test_pocsag_queue test_dmr test_ce test_profiles test_extras test_rfcmd test_bmapi test_hose test_ysf test_dstar test_p25nxdn test_xlx test_time_mark test_pocsag test_ysf2dmr test_nxdn2dmr test_m17 test_tot test_dmrhosts test_yd1053
	./test_pocsag_queue
	./test_dmr
	./test_ce
	./test_profiles
	./test_extras
	./test_rfcmd
	./test_bmapi
	./test_hose
	./test_ysf
	./test_dstar
	./test_p25nxdn
	./test_xlx
	./test_time_mark
	./test_pocsag
	./test_ysf2dmr
	./test_nxdn2dmr
	./test_m17
	./test_tot
	./test_dmrhosts
	./test_yd1053

clean:
	rm -f test_pocsag_queue test_dmr test_ce test_profiles test_extras test_rfcmd test_bmapi test_hose test_ysf test_dstar test_p25nxdn test_xlx test_time_mark test_pocsag test_ysf2dmr test_nxdn2dmr test_m17 test_tot test_dmrhosts test_yd1053

.PHONY: all run clean
