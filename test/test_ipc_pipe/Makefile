CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

all:
	$(CXX) $(CXXFLAGS) \
		test_ipc_pipe.cpp \
		../../src/ipc/ipc_pipe.cpp \
		-o test_ipc_pipe

run: all
	./test_ipc_pipe

clean:
	rm -f test_ipc_pipe
