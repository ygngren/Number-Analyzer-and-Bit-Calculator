# COMP 205 - Project 1: Number Analyzer and Bit Calculator
#   make        -> builds ./analyzer
#   make clean  -> removes object files and the executable

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = analyzer
OBJS     = main.o menu.o numbers.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp menu.h
	$(CXX) $(CXXFLAGS) -c main.cpp

menu.o: menu.cpp menu.h numbers.h
	$(CXX) $(CXXFLAGS) -c menu.cpp

numbers.o: numbers.cpp numbers.h
	$(CXX) $(CXXFLAGS) -c numbers.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
