# Host unit tests: make -C test
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O1 -Wall -Wextra -I..
SRC = ../src/mmdvm/dmr_lc.cpp ../src/mmdvm/dmr_encode.cpp

all: run

test_dmr: test_dmr.cpp $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ test_dmr.cpp $(SRC)

run: test_dmr
	./test_dmr

clean:
	rm -f test_dmr

.PHONY: all run clean
