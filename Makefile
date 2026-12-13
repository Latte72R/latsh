CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g

SRCS := main.cpp lexer.cpp parser.cpp executor.cpp
HDRS := lexer.hpp parser.hpp executor.hpp

latsh: $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS)

.PHONY: clean
clean:
	rm -f latsh
