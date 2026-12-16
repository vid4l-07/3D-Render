CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

BUILD_DIR := build
TARGET := $(BUILD_DIR)/3d_render
SRCS := src/main.cpp src/model.cpp src/term/term.cpp
OBJS := $(addprefix $(BUILD_DIR)/,$(SRCS:.cpp=.o))

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
