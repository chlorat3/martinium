CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET := server

SRC_DIR := src
INC_DIR := include

SRCS := $(SRC_DIR)/main.cpp $(SRC_DIR)/Client.cpp
OBJS := $(SRCS:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
    $(CXX) $(CXXFLAGS) -I$(INC_DIR) -o $@ $^

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
    $(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

run: all
    ./$(TARGET)

clean:
    rm -f $(OBJS) $(TARGET)