CXX=g++
CXXFLAGS=-Wall
SRCS=$(wildcard *.cpp)
EXECS=$(patsubst %.cpp,%,$(SRCS))

all: $(EXECS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf $(EXECS)
