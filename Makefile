# Makefile for Ben 10: Protector of Earth PC Port (Quantum Engine HAL)

CXX := C:/tools/w64devkit/bin/g++.exe
SDL2_DIR ?= C:/tools/SDL2/x86_64-w64-mingw32
SDL2_DLL := $(subst /,\,$(SDL2_DIR))\bin\SDL2.dll

CXXFLAGS = -std=c++20 -O3 -Wall -Wextra -Iinclude -I$(SDL2_DIR)/include
LDFLAGS  = -L$(SDL2_DIR)/lib -lmingw32 -lSDL2main -lSDL2 -mconsole

BUILD_DIR = build
BIN_DIR   = bin
TARGET    = $(BIN_DIR)/ben10_pc.exe

SRCS = src/main.cpp \
       src/audio/audio.cpp \
       src/core/engine.cpp \
       src/entities/enemy.cpp \
       src/entities/player.cpp \
       src/platform/psp_ctrl.cpp \
       src/platform/psp_display.cpp \
       src/platform/psp_kernel.cpp \
       src/quantum/r4m_parser.cpp \
       src/quantum/r4s_parser.cpp \
       src/quantum/streamer.cpp \
       src/video/renderer.cpp

OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

all: dirs copy_dll $(TARGET)

dirs:
	@if not exist "$(BUILD_DIR)\audio" mkdir "$(BUILD_DIR)\audio"
	@if not exist "$(BUILD_DIR)\core" mkdir "$(BUILD_DIR)\core"
	@if not exist "$(BUILD_DIR)\entities" mkdir "$(BUILD_DIR)\entities"
	@if not exist "$(BUILD_DIR)\platform" mkdir "$(BUILD_DIR)\platform"
	@if not exist "$(BUILD_DIR)\quantum" mkdir "$(BUILD_DIR)\quantum"
	@if not exist "$(BUILD_DIR)\video" mkdir "$(BUILD_DIR)\video"
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"

copy_dll: dirs
	@if not exist "$(BIN_DIR)\SDL2.dll" copy "$(SDL2_DLL)" "$(BIN_DIR)\SDL2.dll" >nul

$(OBJS): | dirs

$(BUILD_DIR)/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)
	@echo Build finished: $(TARGET)

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
	@if exist "$(BIN_DIR)" rmdir /s /q "$(BIN_DIR)"

.PHONY: all dirs copy_dll clean
