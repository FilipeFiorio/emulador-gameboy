#include <iostream>
#include <limits>

#include "Tela.hpp"

Tela::~Tela() {

    finalizar();

}

bool Tela::inicializar(int escala) {

    if (escala <= 0 || escala > std::numeric_limits<int>::max() / LARGURA) {
        return SDL_SetError("Escala da janela inválida.");
    }

    finalizar();

    if(!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        std::cerr << SDL_GetError() << "\n";
        return false;
    }

    videoInicializado = true;

    if(!SDL_CreateWindowAndRenderer(
        "Emulador de Game Boy",
        LARGURA * escala,
        ALTURA * escala,
        SDL_WINDOW_RESIZABLE,
        &janela,
        &renderizador
    )) {
        std::cerr << SDL_GetError() << "\n";
        finalizar();
        return false;
    }


    textura = SDL_CreateTexture(
        renderizador, 
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        LARGURA,
        ALTURA
    );

    if(!textura) {
        std::cerr << SDL_GetError() << "\n";
        finalizar();
        return false;
    }

    if (!SDL_SetTextureScaleMode(textura, SDL_SCALEMODE_NEAREST) ||
        !SDL_SetRenderLogicalPresentation(renderizador, LARGURA, ALTURA,
                                          SDL_LOGICAL_PRESENTATION_INTEGER_SCALE)) {
        std::cerr << SDL_GetError() << "\n";
        finalizar();
        return false;
    }

    return true;

}

bool Tela::renderizar(const uint8_t *framebuffer) {


    if(!textura || !framebuffer) {
        return SDL_SetError("Tela ou buffer de imagem indisponível.");
    }

    for(int i = 0; i < LARGURA * ALTURA; i++) {
        pixels[i] = PALETA[framebuffer[i] & 0x03];
    }

    return SDL_UpdateTexture(textura, nullptr, pixels.data(), LARGURA * sizeof(uint32_t)) &&
           SDL_RenderClear(renderizador) &&
           SDL_RenderTexture(renderizador, textura, nullptr, nullptr) &&
           SDL_RenderPresent(renderizador);

}

void Tela::finalizar() {

    if(textura) {
        SDL_DestroyTexture(textura);
        textura = nullptr;
    }

    if(renderizador) {
        SDL_DestroyRenderer(renderizador);
        renderizador = nullptr;
    }

    if(janela) {
        SDL_DestroyWindow(janela);
        janela = nullptr;
    }

    if(videoInicializado) {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        videoInicializado = false;
    }

}

void Tela::setTitulo(const std::string &titulo) {

    if(janela != nullptr) {
        SDL_SetWindowTitle(janela, titulo.c_str());
    }

}
