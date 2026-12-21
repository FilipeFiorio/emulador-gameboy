#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "Gameboy.hpp"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Uso: %s <caminho_da_rom>", argv[0]);
        return 1;
    }

    const char* caminhoROM = argv[1];

    Gameboy gameboy;

    if (!gameboy.carregarROM(caminhoROM)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Falha ao carregar a ROM: %s", caminhoROM);
        return 1;
    }

    SDL_Log("ROM carregada com sucesso: %s", caminhoROM);

    if (!gameboy.executar()) {
        return 1;
    }

    return 0;
}
