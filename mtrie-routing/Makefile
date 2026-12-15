CXX ?= g++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -O2
CPPFLAGS ?= -Iinclude

TARGET := mtrie
SOURCES := main.cpp $(wildcard src/*.cpp)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/mtrie_node.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -f $(TARGET)
