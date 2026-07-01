CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = gomoku
SRC_DIR  = src
BUILD_DIR = build
SRCS     = $(shell find $(SRC_DIR) -name '*.cpp')
OBJS     = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

.PHONY: all clean run

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: all
	./$(TARGET)
