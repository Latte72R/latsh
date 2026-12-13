CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g

latsh: main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

.PHONY: clean
clean:
	rm -f latsh
