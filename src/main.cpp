#include <cstdlib>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "Gameboy.hpp"

int main(int argc, char *argv[]) {

    // Verifica a quantidade de argumentos recebidos.
    if (argc != 2) {

        SDL_LogError(
            SDL_LOG_CATEGORY_APPLICATION,
            "Uso: %s <caminho_da_rom>",
            argv[0]
        );

        return EXIT_FAILURE;
    }

    // Obtém o caminho da ROM.
    const char* caminhoROM = argv[1];

    // Cria uma instância do emulador.
    Gameboy gameboy;

    // Tenta carregar a ROM.
    if (!gameboy.carregarROM(caminhoROM)) {

        SDL_LogError(
            SDL_LOG_CATEGORY_APPLICATION,
            "Falha ao carregar a ROM: %s",
            caminhoROM
        );

        return EXIT_FAILURE;
    }

    SDL_Log("ROM carregada com sucesso: %s", caminhoROM);

    return EXIT_SUCCESS;
}