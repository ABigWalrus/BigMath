stub:
	@echo "dont call make by itself"

CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -O2

BUILD_DIR := build

SRC_FILES := src/main.cpp
OBJ_FILES := $(SRC_FILES:.cpp=.o)

TARGET := bigmath

$(BUILD_DIR)/$(TARGET) $(BUILD_DIR)/test/tests: $(OBJ_FILES) Makefile
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(OBJ_FILES) -o $@ $(LDFLAGS)
	
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

build: $(BUILD_DIR)/$(TARGET)

run: $(BUILD_DIR)/$(TARGET)
	@./$(BUILD_DIR)/$(TARGET)
	
test: $(BUILD_DIR)/test/tests
	@cd $(BUILD_DIR) && ctest

clean:
	@rm -rf $(BUILD_DIR)

.PHONY: run build build_cmake
