# SPDX-License-Identifier: GPL-3.0-only

CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra
BIN = day-01 day-02

all: $(BIN)

%: %.cc
	$(CXX) -o $@ $(CXXFLAGS) -DAOC_INPUT=\"input/$(@).txt\" $<

clean:
	rm -f $(BIN)

.PHONY: clean
