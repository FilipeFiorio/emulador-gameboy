#pragma once

#include <optional>

#include<SDL3/SDL.h>

#include "CPU.hpp"
#include "Memoria.hpp"
#include "Cartucho.hpp"
#include "PPU.hpp"
#include "Timer.hpp"
#include "DMA.hpp"
#include "Controle.hpp"
#include "Sincronizador.hpp"

// Reunir todos os componentes do gameboy
class Gameboy {

private:

    bool pausado = false;

    // Criando o objeto par simular um cartucho
    Cartucho cartucho;

    // Criando objeto memoria (usa cartucho por isso deve ser criado dps)
    Memoria memoria;

    // Criando objeto CPU e PPU
    CPU cpu;
    PPU ppu;

    Timer timer;

    DMA dma;

    Controle controle;

    Sincronizador sincronizador;

    std::optional<Botao> mapearTecla(SDL_Scancode tecla) const;

    void processarEventos(bool &executando);

    int executarCicloEmulacao();

public:

    Gameboy() : memoria(cartucho), cpu(memoria), ppu(memoria), timer(memoria), dma(memoria), controle(memoria) {
        memoria.conectarTimer(timer);
        memoria.conectarDMA(dma);
        memoria.conectarPPU(ppu);
        memoria.conectarControle(controle);
    };

    bool carregarROM(const std::string &caminho);
    bool executar();

};
