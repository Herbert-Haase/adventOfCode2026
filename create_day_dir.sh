#!/usr/bin/env bash
set -euo pipefail

cd "$(git rev-parse --show-toplevel)"

if [ $# -ne 1 ] || [[ ! "$1" =~ ^[0-9]{2}$ ]]; then
  echo "$0 <day in number>"
  echo "example:"
  echo "$0 04"
  exit 1
fi

mkdir -p "$1/first" "$1/second"
touch "$1/input.txt"

cat > "$1/Makefile" << 'EOF'
CXX      ?= g++
CXXFLAGS := -std=c++20 -Wall -Wextra -fanalyzer -MMD -MP -g
LDFLAGS  :=

TARGET   := $(notdir $(CURDIR))
SRCS     := $(wildcard *.cpp)
OBJS     := $(SRCS:.cpp=.o)
DEPS     := $(OBJS:.o=.d)

.PHONY: all clean clena run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@

%.o: %.cpp
	bear --append -- $(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS) $(DEPS)
clena:
	rm -f $(TARGET) $(OBJS) $(DEPS)

-include $(DEPS)
EOF

ln -sfn ../input.txt "$1/first/input.txt"
ln -sfn ../Makefile "$1/first/Makefile"
ln -sfn ../input.txt "$1/second/input.txt"
ln -sfn ../Makefile "$1/second/Makefile"

for part in first second; do
  if [ ! -e "$1/$part/main.cpp" ]; then
    cat > "$1/$part/main.cpp" << 'EOF'
#include <algorithm>
#include <cassert>
#include <complex>
#include <cstdint>
#include <cstring>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <iterator>
#include <ostream>
#include <sstream>
#include <unordered_map>
#include <utility>
#include <vector>

int main(void) {
  std::ifstream file("input.txt", std::ios::binary);
  return 0;
}
EOF
  fi
done
