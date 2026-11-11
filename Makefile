CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

all: generator analizator

generator: generator.cpp
	$(CXX) $(CXXFLAGS) $(shell pythia8-config --cxxflags) $< $(shell pythia8-config --libs) -o $@

analizator: analizator.cpp
	$(CXX) $(CXXFLAGS) $(shell root-config --cflags) $< $(shell root-config --libs) -o $@

clean:
	rm -f generator analizator

.PHONY: all clean
