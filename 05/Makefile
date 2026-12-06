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
