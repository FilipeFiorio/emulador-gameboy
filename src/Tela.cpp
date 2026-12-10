#include <SDL3/SDL.h>

#include "Tela.hpp"

Tela::~Tela() {

    if (janela != nullptr) {
        SDL_DestroyWindow(janela);
    }

    SDL_Quit();

}

bool Tela::inicializar() {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    // Usa a resolução original do Game Boy.
    janela = SDL_CreateWindow("Emulador Game Boy", 160, 144, 0);
    if (janela == nullptr) {
        return false;
    }

    // Preenche de preto a superfície que a SDL fornece para a janela.
    SDL_Surface *superficie = SDL_GetWindowSurface(janela);
    if (superficie == nullptr) {
        return false;
    }

    if (!SDL_ClearSurface(superficie, 0, 0, 0, 1)) {
        return false;
    }

    return SDL_UpdateWindowSurface(janela);

}

bool Tela::aguardarFechamento() {

    SDL_Event evento;

    // A SDL espera por um evento sem manter o programa em um laço ocupado.
    while (SDL_WaitEvent(&evento)) {
        if (evento.type == SDL_EVENT_QUIT) {
            return true;
        }
    }

    return false;

}
