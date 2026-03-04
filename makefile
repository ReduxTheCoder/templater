# Detect OS
ifeq ($(OS),Windows_NT)
    INSTALL_DIR := $(USERPROFILE)/bin
    EXE_EXT := .exe
else
    INSTALL_DIR := $(HOME)/.local/bin
    EXE_EXT :=
endif

SRC := $(shell find src -name "*.cpp")
OBJ_DIR := obj
OBJ := $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRC))
INCLUDE := -Isrc

CXX := g++

CFLAGS_DEBUG := -Wall -Wextra -pedantic-errors -std=c++23 -g $(INCLUDE)
CFLAGS_RELEASE := -O3 -flto -DNDEBUG -std=c++23 -march=native $(INCLUDE)

BIN := bin/template$(EXE_EXT)
BIN_RELEASE := bin/template-release$(EXE_EXT)

all: debug

debug: $(BIN)

release: $(BIN_RELEASE)

$(BIN): $(OBJ) | bin
	$(CXX) $(OBJ) $(CFLAGS_DEBUG) -o $(BIN)

$(BIN_RELEASE): $(OBJ) | bin
	$(CXX) $(OBJ) $(CFLAGS_RELEASE) -o $(BIN_RELEASE)

$(OBJ_DIR)/%.o: src/%.cpp | $(OBJ_DIR)
	$(CXX) $(CFLAGS_DEBUG) -c $< -o $@

bin:
	mkdir -p bin

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: debug
	./$(BIN)

build: release
	@echo "Installing to $(INSTALL_DIR)"
	@mkdir -p $(INSTALL_DIR)
	install -Dm755 $(BIN_RELEASE) $(INSTALL_DIR)/template$(EXE_EXT)
	@echo "Installed template to $(INSTALL_DIR)"

clean:
	rm -rf $(OBJ_DIR) $(BIN) $(BIN_RELEASE)
