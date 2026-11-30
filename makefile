
# ==========================================
# Game Boy Emulator - Makefile
# ==========================================
#
# Requisitos:
#   - G++ (C++20)
#   - GNU Make
#   - SDL2
#   - GDB (para depuração)
#
# Comandos:
#   make                              Compila e executa
#   make compile                      Apenas compila
#   make run                          Executa o emulador
#   make run ROM=roms/test.gb         Executa uma ROM
#   make DEBUG=1 compile              Compila em modo Debug
#   make DEBUG=1 run ROM=roms/test.gb Executa em modo Debug
#   make clean                        Remove os arquivos gerados
#   make cleanAndCompile              Limpa e compila novamente
#   make -j$(nproc)                   Compila em paralelo (Linux)
#
# ==========================================

CXX := g++

TARGET_EXEC := $(notdir $(CURDIR))

SRC_DIR := src
INC_DIR := include

ifeq ($(OS),Windows_NT)

    PLATFORM := windows
    EXE_EXT := .exe

else

    UNAME_S := $(shell uname -s)

    ifneq ($(filter MINGW% MSYS% CYGWIN%,$(UNAME_S)),)

        PLATFORM := windows
        EXE_EXT := .exe

    else

        PLATFORM := linux
        EXE_EXT :=

    endif

endif

ifeq ($(DEBUG),1)

    BUILD_TYPE := debug
    BUILD_FLAGS := -O0 -g3

else

    BUILD_TYPE := release
    BUILD_FLAGS := -O2

endif

BUILD_DIR := build/$(PLATFORM)/$(BUILD_TYPE)

OBJ_DIR := $(BUILD_DIR)/obj

TARGET := $(BUILD_DIR)/$(TARGET_EXEC)$(EXE_EXT)

# Busca arquivos .cpp diretamente em src/.

SRCS := $(wildcard $(SRC_DIR)/*.cpp)

# Gera os caminhos dos arquivos objeto.

OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

PKG_CONFIG ?= pkg-config

SDL2_PKG_OK := $(shell $(PKG_CONFIG) --exists sdl2 2>/dev/null && echo yes)

ifeq ($(SDL2_PKG_OK),yes)

    SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl2)
    SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl2)

else ifeq ($(PLATFORM),windows)

    # Instalação manual do SDL2 no Windows.

    SDL_CFLAGS := -I$(INC_DIR)/SDL2
    SDL_LIBS := -Llib -lmingw32 -lSDL2main -lSDL2

else

    # Instalação padrão do SDL2 no Linux.

    SDL_CFLAGS :=
    SDL_LIBS := -lSDL2

endif

CPPFLAGS ?=
CXXFLAGS ?=
LDFLAGS ?=
LDLIBS ?=

PROJECT_CPPFLAGS := -I$(INC_DIR) $(SDL_CFLAGS)

PROJECT_CXXFLAGS := \
    -std=c++20 \
    -Wall \
    -Wextra \
    -Wno-unused-parameter \
    -Wno-missing-braces \
    -pedantic-errors \
    $(BUILD_FLAGS)

DEPFLAGS = -MMD -MP -MF $(@:.o=.d) -MT $@

.PHONY: all compile run clean cleanAndCompile

# Compilar e executar.

all: run

# Apenas compilar.

compile: $(TARGET)

# Criar diretório de compilação.

$(BUILD_DIR):
	mkdir -p "$@"

# Compilar arquivos de src/.

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	mkdir -p "$(dir $@)"
	$(CXX) $(CPPFLAGS) $(PROJECT_CPPFLAGS) \
	    $(CXXFLAGS) $(PROJECT_CXXFLAGS) \
	    $(DEPFLAGS) -c $< -o $@

# Gerar executável.

$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CXX) $(LDFLAGS) -o $@ $(OBJS) \
	    $(LDLIBS) $(SDL_LIBS)


# No Linux, utiliza X11 por padrão.
# É possível sobrescrever com:
# make run SDL_VIDEODRIVER=wayland

ifeq ($(PLATFORM),linux)

    SDL_VIDEODRIVER ?= x11
    SDL_ENV = SDL_VIDEODRIVER=$(SDL_VIDEODRIVER)

else

    SDL_ENV =

endif

run: $(TARGET)
	$(SDL_ENV) ./$(TARGET) $(if $(strip $(ROM)),"$(ROM)")

clean:
	$(RM) -r "build/$(PLATFORM)"

# Limpar e compilar novamente.

cleanAndCompile: clean
	$(MAKE) compile

DEPS := $(OBJS:.o=.d)

-include $(DEPS)