CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

all: chicago dieTest

chicago: chicago.cpp die.cpp die.h
	$(CXX) $(CXXFLAGS) chicago.cpp die.cpp -o chicago

dieTest: dieTest.cpp die.cpp die.h
	$(CXX) $(CXXFLAGS) dieTest.cpp die.cpp -o dieTest

clean:
	rm -f chicago dieTest *.o
