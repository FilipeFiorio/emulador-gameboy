
# ==========================================
# Emulador de Game Boy - Makefile
# ==========================================
#
# Requisitos:
#   - G++ (C++20)
#   - GNU Make
#   - SDL3
#   - GDB (para depuração)
#
# Comandos:
#   make                                  Compila e executa
#   make compilar                         Apenas compila
#   make executar                         Executa o emulador
#   make executar ROM=roms/teste.gb       Executa com o argumento de ROM
#   make DEPURACAO=1 compilar             Compila em modo de depuração
#   make DEPURACAO=1 executar             Executa em modo de depuração
#   make limpar                           Remove os arquivos gerados
#   make limparECompilar                  Limpa e compila novamente
#
# ==========================================

CXX := g++

NOME_EXECUTAVEL := $(notdir $(CURDIR))

DIR_FONTES := src
DIR_CABECALHOS := include

# ==========================================
# Identificação da plataforma
# ==========================================

ifeq ($(OS),Windows_NT)

    PLATAFORMA := windows
    EXT_EXECUTAVEL := .exe

else

    NOME_SISTEMA := $(shell uname -s)

    ifneq ($(filter MINGW% MSYS% CYGWIN%,$(NOME_SISTEMA)),)

        PLATAFORMA := windows
        EXT_EXECUTAVEL := .exe

    else

        PLATAFORMA := linux
        EXT_EXECUTAVEL :=

    endif

endif

# ==========================================
# Configuração de depuração e lançamento
# ==========================================

ifeq ($(DEPURACAO),1)

    TIPO_COMPILACAO := debug
    OPCOES_MODO := -O0 -g3

else

    TIPO_COMPILACAO := release
    OPCOES_MODO := -O2

endif

DIR_COMPILACAO := build/$(PLATAFORMA)/$(TIPO_COMPILACAO)
DIR_OBJETOS := $(DIR_COMPILACAO)/obj

EXECUTAVEL := $(DIR_COMPILACAO)/$(NOME_EXECUTAVEL)$(EXT_EXECUTAVEL)

# ==========================================
# Arquivos fonte
# ==========================================

FONTES := $(wildcard $(DIR_FONTES)/*.cpp)

OBJETOS := $(patsubst $(DIR_FONTES)/%.cpp,$(DIR_OBJETOS)/%.o,$(FONTES))

# ==========================================
# SDL3
# ==========================================

PKG_CONFIG ?= pkg-config

SDL3_ENCONTRADA := $(shell $(PKG_CONFIG) --exists sdl3 2>/dev/null && echo sim)

ifeq ($(SDL3_ENCONTRADA),sim)

    # SDL3 encontrada pelo pkg-config.

    OPCOES_C_SDL := $(shell $(PKG_CONFIG) --cflags sdl3)
    BIBLIOTECAS_SDL := $(shell $(PKG_CONFIG) --libs sdl3)

else ifeq ($(PLATAFORMA),windows)

    # Instalação manual da SDL3 no Windows.

    CAMINHO_SDL3 ?= C:/Libraries/SDL3

    OPCOES_C_SDL := -I$(CAMINHO_SDL3)/include
    BIBLIOTECAS_SDL := -L$(CAMINHO_SDL3)/lib -lSDL3

else

    # Instalação padrão da SDL3 no Linux.

    OPCOES_C_SDL :=
    BIBLIOTECAS_SDL := -lSDL3

endif

# ==========================================
# Opções de compilação
# ==========================================

CPPFLAGS ?=
CXXFLAGS ?=
LDFLAGS ?=
LDLIBS ?=

OPCOES_PREPROCESSADOR_PROJETO := -I$(DIR_CABECALHOS) $(OPCOES_C_SDL)

OPCOES_CPP_PROJETO := \
    -std=c++20 \
    -Wall \
    -Wextra \
    -Wno-unused-parameter \
    -Wno-missing-braces \
    -pedantic-errors \
    $(OPCOES_MODO)

OPCOES_DEPENDENCIAS = -MMD -MP -MF $(@:.o=.d) -MT $@

# ==========================================
# Regras
# ==========================================

.PHONY: todos compilar executar limpar limparECompilar

# Compilar e executar.

todos: executar

# Apenas compilar.

compilar: $(EXECUTAVEL)

# Criar diretório de compilação.

$(DIR_COMPILACAO):
	mkdir -p "$@"

# Compilar arquivos de src/.

$(DIR_OBJETOS)/%.o: $(DIR_FONTES)/%.cpp | $(DIR_COMPILACAO)
	mkdir -p "$(dir $@)"
	$(CXX) $(CPPFLAGS) $(OPCOES_PREPROCESSADOR_PROJETO) \
	    $(CXXFLAGS) $(OPCOES_CPP_PROJETO) \
	    $(OPCOES_DEPENDENCIAS) -c $< -o $@

# Gerar executável.

$(EXECUTAVEL): $(OBJETOS) | $(DIR_COMPILACAO)
	$(CXX) $(LDFLAGS) -o $@ $(OBJETOS) \
	    $(LDLIBS) $(BIBLIOTECAS_SDL)

# ==========================================
# Execução
# ==========================================

ifeq ($(PLATAFORMA),linux)

    SDL_VIDEODRIVER ?= x11
    AMBIENTE_SDL = SDL_VIDEODRIVER=$(SDL_VIDEODRIVER)

else

    AMBIENTE_SDL =

endif

executar: $(EXECUTAVEL)
	$(AMBIENTE_SDL) ./$(EXECUTAVEL) $(if $(strip $(ROM)),"$(ROM)")

# ==========================================
# Limpeza
# ==========================================

limpar:
	$(RM) -r "build/$(PLATAFORMA)"

limparECompilar: limpar
	$(MAKE) compilar

# ==========================================
# Dependências
# ==========================================

DEPENDENCIAS := $(OBJETOS:.o=.d)

-include $(DEPENDENCIAS)
