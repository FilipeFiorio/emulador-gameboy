#include "Memoria.hpp"
#include "Cartucho.hpp"
#include "Timer.hpp"
#include "DMA.hpp"
#include "PPU.hpp"
#include "Controle.hpp"

// è preciso calcular o offset, dado que o array começa em 0 entao tiramos do endereço (param) 
// o endereço incial da região da memoria especializada
uint8_t Memoria::lerByte(uint16_t endereco, OrigemAcesso origem) const {

    if(endereco == 0xFF46 && dma != nullptr) {
        return dma->lerRegistrador();
    }

    if(acessoBloqueado(endereco, origem)) {
        return 0xFF;
    }

    if (ppu != nullptr && endereco >= 0xFF40 && endereco <= 0xFF4B && endereco != 0xFF46) {
        return ppu->lerByte(endereco);
    }

    if(endereco >= 0xFF04 && endereco <= 0xFF07 && timer != nullptr) {
        return timer->lerByte(endereco);
    }

    // Espaço da ROM
    if(endereco <= 0x7FFF) {
        return cartucho->lerByte(endereco);
    }

    // Espaço da RAM
    if(endereco <= 0x9FFF) {
        return vram[endereco - 0x8000];
    }

    // Ram externa, n sera implementado
    if(endereco <= 0xBFFF) {
        return 0xFF;
    }

    // Espaço da WRAM
    if (endereco <= 0xDFFF) {
        return wram[endereco - 0xC000];
    }

    // Espaço da ECHO RAM
    if(endereco <= 0xFDFF) {
        return wram[endereco - 0xE000];
    }

    // Espaço da OAM
    if(endereco <= 0xFE9F) {
        return oam[endereco - 0xFE00];
    }

    // Espaço não utilizavel
    if(endereco <= 0xFEFF) {
        return 0xFF;
    }

    if(endereco == 0xFF00 && controle != nullptr) {
        return controle->lerByte();
    }

    // Espaço de Entrada e saida
    if(endereco <= 0xFF7F) {
        return io[endereco - 0xFF00];
    }

    // Espaço da HRAM
    if(endereco <= 0xFFFE) {
        return hram[endereco - 0xFF80];
    }

    return ie;

}

void Memoria::escreverByte(uint16_t endereco, uint8_t valor, OrigemAcesso origem) {

    if(endereco == 0xFF46 && dma != nullptr) {
        dma->iniciar(valor);
        return;
    }

    if(acessoBloqueado(endereco, origem)) {
        return;
    }

    if (ppu != nullptr && endereco >= 0xFF40 && endereco <= 0xFF4B && endereco != 0xFF46) {
        ppu->escreverByte(endereco, valor);
        return;
    }

    if(endereco >= 0xFF04 && endereco <= 0xFF07 && timer != nullptr) {
        timer->escreverByte(endereco, valor);
        return;
    }

    // Somente leitura na ROM
    if(endereco <= 0x7FFF) {
        return;
    }

    // Escrevendo na VRAM
    if(endereco <= 0x9FFF) {
        vram[endereco - 0x8000] = valor;
        return;
    }

    // Ram externa, n sera implementado
    if(endereco <= 0xBFFF) {
        return;
    }

    // Escrevendo na WRAM 
    if (endereco <= 0xDFFF) {
        wram[endereco - 0xC000] = valor;
        return;
    }

    // Escrevendo na EchoRAM
    if(endereco <= 0xFDFF) {
        wram[endereco - 0xE000] = valor;
        return;
    }

    // Escrevendo na OAM
    if(endereco <= 0xFE9F) {
        oam[endereco - 0xFE00] = valor;
        return;
    }

    // Regiaõ na utilizada
    if(endereco <= 0xFEFF) {
        return;
    }

    if(endereco == 0xFF00 && controle != nullptr) {
        controle->escreverByte(valor);
        return;
    }

    // Escrevendo na Enstra de saida
    if(endereco <= 0xFF7F) {
        io[endereco - 0xFF00] = valor;
        return;
    }

    // Escrevendo na HRAM
    if(endereco <= 0xFFFE) {
        hram[endereco - 0xFF80] = valor;
        return;
    }

    ie = valor;

}

void Memoria::escreverWord(uint16_t endereco, uint16_t valor, OrigemAcesso origem) {

    escreverByte(endereco, valor & 0xFF, origem);

    escreverByte(static_cast<uint16_t>(endereco + 1), valor >> 8, origem);
}

void Memoria::conectarTimer(Timer &timerCompartilhado) {

    timer = &timerCompartilhado;

}

void Memoria::conectarDMA(DMA &dmaCompartilhada) {

    dma = &dmaCompartilhada;

}

bool Memoria::acessoBloqueado(uint16_t endereco, OrigemAcesso origem) const {

    if (origem != OrigemAcesso::CPU) {
        return false;
    }

    if (dma != nullptr && dma->estaAtiva()) {

        bool enderecoHRAM = endereco >= 0xFF80 && endereco <= 0xFFFE;

        if (!enderecoHRAM) {
            return true;
        }

    }


    if (ppu != nullptr && ppu->lcdHabilitado()) {

        PPUMode modo = ppu->getModo();

        bool enderecoVRAM = endereco >= 0x8000 && endereco <= 0x9FFF;
        bool enderecoOAM = endereco >= 0xFE00 &&endereco <= 0xFE9F;

        if (enderecoVRAM && modo == PPUMode::Drawing) {
            return true;
        }

        if (enderecoOAM && (modo == PPUMode::OAMScan || modo == PPUMode::Drawing)) {
            return true;
        }

    }

    return false;

}

void Memoria::conectarPPU(PPU &ppuCompartilhada) {

    ppu = &ppuCompartilhada;

}

void Memoria::conectarControle(Controle &controleCompartilhado) {

    controle = &controleCompartilhado;

}

void Memoria::solicitarInterrupcao(uint8_t mascara) {

    uint8_t flags = lerByte(0xFF0F);
    escreverByte(0xFF0F, flags | mascara);

}
