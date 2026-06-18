CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17

TARGET = rcwatch

SRC = \
	src/rcwatch.cpp \
	src/config_manager.cpp \
	src/process.cpp \
	src/privilege.cpp \
	src/restart_manager.cpp \
	src/logger.cpp \
	src/ipc/ipc_pipe.cpp

INCLUDES = \
	-Isrc/includes \
	-Isrc/ipc/includes

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

re: clean all

.PHONY: all clean re
