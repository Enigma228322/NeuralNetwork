CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
TARGET = neuralnet
SRC = src/Source.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
