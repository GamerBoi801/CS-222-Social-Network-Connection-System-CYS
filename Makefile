# Simple Makefile for people without CMake (works with MinGW on Windows too: mingw32-make)
CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wno-unused-parameter -Iinclude -g

SRC      := $(wildcard src/*.cpp src/*/*.cpp)
LIB_SRC  := $(filter-out src/main.cpp,$(SRC))

.PHONY: all run tests clean

all: giki_connect

giki_connect: $(SRC) $(wildcard include/*/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

test_ds: tests/test_ds.cpp $(LIB_SRC) $(wildcard include/*/*.h)
	$(CXX) $(CXXFLAGS) tests/test_ds.cpp $(LIB_SRC) -o $@

test_graph: tests/test_graph.cpp $(LIB_SRC) $(wildcard include/*/*.h)
	$(CXX) $(CXXFLAGS) tests/test_graph.cpp $(LIB_SRC) -o $@

run: giki_connect
	./giki_connect

tests: test_ds test_graph
	./test_ds; ./test_graph

clean:
	rm -f giki_connect test_ds test_graph *.exe
