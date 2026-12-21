#pragma once

#include <array>
#include <cstdint>
#include <string>

#include <SDL3/SDL.h>

class Tela {
    
public:
    
    static const int LARGURA = 160;
    static const int ALTURA = 144;

    Tela() = default;
    ~Tela();

    Tela(const Tela&) = delete;
    Tela& operator=(const Tela&) = delete;

    void finalizar();
    void setTitulo(const std::string &titulo);

    bool inicializar(int escala = 4);
    bool renderizar(const uint8_t *framebuffer);


private:

    bool videoInicializado = false;

    SDL_Window *janela = nullptr;
    SDL_Renderer *renderizador = nullptr;
    SDL_Texture *textura = nullptr;

    std::array<uint32_t, LARGURA * ALTURA> pixels{};
    static constexpr std::array<uint32_t, 4> PALETA = {
        0xFF9BBC0F,
        0xFF8BAC0F,
        0xFF306230,
        0xFF0F380F
    };


};
