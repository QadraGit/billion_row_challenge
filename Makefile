# ==============================================================================
# UNCOMPROMISING C++23 MODULE MAKEFILE FOR GCC 13
# Bypasses CMake's P1689R5 scanner limitation by statically defining the DAG.
# Sanitizers disabled to prevent GCC ICE.
# ==============================================================================

CXX = g++
CXXFLAGS = -std=c++23 -fmodules-ts -O3 -ffast-math -march=native -Wall -Wextra -Wpedantic -Werror -Wno-maybe-uninitialized -Wno-uninitialized -fno-ipa-modref

LDFLAGS_BRC = -pthread

all: gen brc

stations.o: common/stations.cppm
	$(CXX) $(CXXFLAGS) -x c++ -c common/stations.cppm -o stations.o

xoshiro.o: generator/xoshiro.cppm
	$(CXX) $(CXXFLAGS) -x c++ -c generator/xoshiro.cppm -o xoshiro.o

generator.o: generator/generator.cppm stations.o xoshiro.o
	$(CXX) $(CXXFLAGS) -x c++ -c generator/generator.cppm -o generator.o

gen_main.o: generator/main.cpp generator.o stations.o
	$(CXX) $(CXXFLAGS) -c generator/main.cpp -o gen_main.o

gen: gen_main.o generator.o xoshiro.o stations.o
	$(CXX) $(CXXFLAGS) $^ -o $@

mmap_file.o: solver/mmap_file.cppm
	$(CXX) $(CXXFLAGS) -x c++ -c solver/mmap_file.cppm -o mmap_file.o

aggregator.o: solver/aggregator.cppm
	$(CXX) $(CXXFLAGS) -x c++ -c solver/aggregator.cppm -o aggregator.o

engine.o: solver/engine.cppm aggregator.o
	$(CXX) $(CXXFLAGS) -x c++ -c solver/engine.cppm -o engine.o

engine_impl.o: solver/engine.cpp engine.o
	$(CXX) $(CXXFLAGS) -c solver/engine.cpp -o engine_impl.o

brc_main.o: solver/main.cpp mmap_file.o aggregator.o engine.o
	$(CXX) $(CXXFLAGS) -c solver/main.cpp -o brc_main.o

brc: brc_main.o mmap_file.o aggregator.o engine.o engine_impl.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS_BRC)

clean:
	rm -rf *.o gen brc gcm.cache

.PHONY: all clean
