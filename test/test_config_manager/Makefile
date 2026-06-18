CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = test_config_manager

SRC = test_config_manager.cpp \
      ../../src/config_manager.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
