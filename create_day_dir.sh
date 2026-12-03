#!/usr/bin/env bash
if [ $# -ne 1 ]; then
  echo "$0 <day in number>"
  echo "example: "
  echo "$0 04"
  exit 1
fi

mkdir -p "$1" "$1/first" "$1/second"

cat > "$1/Makefile" << 'EOF'
CXX      ?= g++
CXXFLAGS := -std=c++20 -Wall -Wextra -fanalyzer -MMD -MP -g
LDFLAGS  :=

TARGET   := $(notdir $(CURDIR))
SRCS     := $(wildcard *.cpp)
OBJS     := $(SRCS:.cpp=.o)
DEPS     := $(OBJS:.o=.d)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@

%.o: %.cpp
	bear -- $(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS) $(DEPS)

-include $(DEPS)
EOF

ln -s -f ../input.txt "$1/first"/input.txt
ln -s -f ../Makefile "$1/first"/Makefile
ln -s -f ../input.txt "$1/second"/input.txt
ln -s -f ../Makefile "$1/second"/Makefile

cat > "$1/first/main.cpp" << 'EOF'
#include <algorithm>
#include <cassert>
#include <complex>
#include <cstdint>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main(void){
  std::ifstream file("input.txt", std::ios::binary);
  return 0;
}
EOF
