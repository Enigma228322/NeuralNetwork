CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -march=native -DNDEBUG -Iinclude
GTEST_CFLAGS = $(shell pkg-config --cflags gtest gtest_main)
GTEST_LIBS = $(shell pkg-config --libs gtest gtest_main)

TARGET = neuralnet
TEST_TARGET = test_neuralnet

LIB_SRCS = src/layer.cc src/net_matrix.cc src/neural_network.cc src/file_io.cc
LIB_OBJS = $(LIB_SRCS:.cc=.o)

MAIN_OBJ = src/main.o
TEST_SRCS = $(wildcard tests/*.cc)
TEST_OBJS = $(TEST_SRCS:.cc=.o)

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(LIB_OBJS) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

src/%.o: src/%.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

tests/%.o: tests/%.cc
	$(CXX) $(CXXFLAGS) $(GTEST_CFLAGS) -c $< -o $@

$(TEST_TARGET): $(LIB_OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(GTEST_LIBS)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(LIB_OBJS) $(MAIN_OBJ) $(TEST_OBJS)
