
# ==========================================
# Game Boy Emulator - Makefile
# ==========================================
#
# Requisitos:
#   - G++ (C++20)
#   - GNU Make
#   - SDL3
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
#
# ==========================================

CXX := g++

TARGET_EXEC := $(notdir $(CURDIR))

SRC_DIR := src
INC_DIR := include

# ==========================================
# Identificação da plataforma
# ==========================================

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

# ==========================================
# Configuração Debug / Release
# ==========================================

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

# ==========================================
# Arquivos fonte
# ==========================================

SRCS := $(wildcard $(SRC_DIR)/*.cpp)

OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

# ==========================================
# SDL3
# ==========================================

PKG_CONFIG ?= pkg-config

SDL3_PKG_OK := $(shell $(PKG_CONFIG) --exists sdl3 2>/dev/null && echo yes)

ifeq ($(SDL3_PKG_OK),yes)

    # SDL3 encontrada pelo pkg-config.

    SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3)
    SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3)

else ifeq ($(PLATFORM),windows)

    # Instalação manual da SDL3 no Windows.

    SDL3_PATH ?= C:/Libraries/SDL3

    SDL_CFLAGS := -I$(SDL3_PATH)/include
    SDL_LIBS := -L$(SDL3_PATH)/lib -lSDL3

else

    # Instalação padrão da SDL3 no Linux.

    SDL_CFLAGS :=
    SDL_LIBS := -lSDL3

endif

# ==========================================
# Flags de compilação
# ==========================================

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

# ==========================================
# Regras
# ==========================================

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

# ==========================================
# Execução
# ==========================================

ifeq ($(PLATFORM),linux)

    SDL_VIDEODRIVER ?= x11
    SDL_ENV = SDL_VIDEODRIVER=$(SDL_VIDEODRIVER)

else

    SDL_ENV =

endif

run: $(TARGET)
	$(SDL_ENV) ./$(TARGET) $(if $(strip $(ROM)),"$(ROM)")

# ==========================================
# Limpeza
# ==========================================

clean:
	$(RM) -r "build/$(PLATFORM)"

cleanAndCompile: clean
	$(MAKE) compile

# ==========================================
# Dependências
# ==========================================

DEPS := $(OBJS:.o=.d)

-include $(DEPS)
