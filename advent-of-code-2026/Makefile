CXX = g++
CXXFLAGS = -Wall
BUILD := build
SRCS := $(wildcard *.cpp)
EXECS := $(patsubst %.cpp,$(BUILD)/%,$(SRCS))

all: $(EXECS)

$(BUILD):
	mkdir -p $@

$(BUILD)/%: %.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf $(BUILD)  
