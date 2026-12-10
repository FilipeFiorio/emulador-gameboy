#include <SDL3/SDL_error.h>

#include <SDL3/SDL_log.h>
#include "Gameboy.hpp"
#include "Tela.hpp"

bool Gameboy::executar() {

    Tela tela;

    if (!tela.inicializar() || !tela.aguardarFechamento()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());
        return false;
    }

    return true;

}

bool Gameboy::carregarROM(const std::string &caminho) {

    return cartucho.carregarROM(caminho);
    
}
