CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = test_process

SRC = test_process.cpp \
      ../../src/process.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
