#pragma once

#include <array>
#include <cstdint>

enum class OrigemAcesso {

    CPU,
    DMA,
    PPU,
    Interno

};

class Cartucho;
class Timer;
class DMA;
class PPU;
class Controle;

class Memoria {

private:

    Cartucho *cartucho;
    Timer *timer = nullptr;
    DMA *dma = nullptr;
    PPU *ppu = nullptr;
    Controle *controle = nullptr;

    // Utilização do array pois sao tamanhos fixos
    std::array<uint8_t, 0x2000> vram{};
    std::array<uint8_t, 0x2000> wram{};
    std::array<uint8_t, 0x00A0> oam{};
    std::array<uint8_t, 0x0080> io{};
    std::array<uint8_t, 0x007f> hram{};

    uint8_t ie = 0;

    bool acessoBloqueado(uint16_t enderecoOrigem, OrigemAcesso origem) const;

public:

    Memoria(Cartucho &cartuchoCompartilhado) : cartucho(&cartuchoCompartilhado) {};

    void escreverByte(uint16_t endereco, uint8_t valor, OrigemAcesso origem = OrigemAcesso::Interno);
    void escreverWord(uint16_t endereco, uint16_t valor, OrigemAcesso origem = OrigemAcesso::Interno);
    void conectarTimer(Timer &timerCompartilhado);
    void conectarDMA(DMA &dmaCompartilhada);
    void conectarPPU(PPU &ppuCompartilahda);
    void conectarControle(Controle &controleCompartilahdo);
    void solicitarInterrupcao(uint8_t mascara);

    uint8_t lerByte(uint16_t endereco, OrigemAcesso origem = OrigemAcesso::Interno) const;

};
