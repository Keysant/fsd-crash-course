CC = gcc
CFLAGS = -Wall -Wextra -std=c11
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

asm: main.c as_names.c as_logic.c as_can.c as_names.h as_logic.h as_can.h
	$(CC) $(CFLAGS) main.c as_names.c as_logic.c as_can.c -o asm

# C main + C++ state machine: compile each file on its own, then link with g++
cdemo: cpp/main.c cpp/sm_wrapper.cpp cpp/state_machine.cpp cpp/sm_wrapper.h cpp/state_machine.hpp
	$(CC) $(CFLAGS) -c cpp/main.c -o cpp/main.o
	$(CXX) $(CXXFLAGS) -c cpp/sm_wrapper.cpp -o cpp/sm_wrapper.o
	$(CXX) $(CXXFLAGS) -c cpp/state_machine.cpp -o cpp/state_machine.o
	$(CXX) cpp/main.o cpp/sm_wrapper.o cpp/state_machine.o -o cdemo

clean:
	rm -f asm cdemo cpp/*.o

.PHONY: clean
