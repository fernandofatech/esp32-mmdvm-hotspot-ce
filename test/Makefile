# Host unit tests: make -C test
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O1 -Wall -Wextra -I..
SRC = ../src/mmdvm/dmr_lc.cpp ../src/mmdvm/dmr_encode.cpp

all: run

test_dmr: test_dmr.cpp $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ test_dmr.cpp $(SRC)

test_ce: test_ce.cpp ../src/system/ce_logic.h
	$(CXX) $(CXXFLAGS) -o $@ test_ce.cpp

run: test_dmr test_ce
	./test_dmr
	./test_ce

clean:
	rm -f test_dmr test_ce

.PHONY: all run clean
