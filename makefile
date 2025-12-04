# --- OOP OpenGL Makefile (macOS + Homebrew paths) ---

CXX      := clang++
BUILD    := build

INCLUDE_DIRS := -Iinclude -I. \
                -I/opt/homebrew/opt/glfw/include \
                -I/opt/homebrew/opt/glm/include \
                -I/opt/homebrew/opt/glew/include

CXXFLAGS := -std=c++17 -Wall -Wextra -g -DGL_SILENCE_DEPRECATION -MMD -MP $(INCLUDE_DIRS)

LDFLAGS  := -L/opt/homebrew/opt/glfw/lib \
            -L/opt/homebrew/opt/glew/lib \
            -lglfw -lGLEW \
            -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

OUT := zpg

SRC := $(shell find src -name '*.cpp')
OBJ := $(patsubst src/%.cpp,$(BUILD)/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

.PHONY: all run clean

all: $(OUT)

$(OUT): $(OBJ)
	@echo "[LD] $@"
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	@echo "[C++] $<"
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(OUT)
	./$(OUT)

clean:
	rm -rf $(BUILD) $(OUT)

-include $(DEP)
