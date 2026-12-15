#include "DMA.hpp"
#include "Memoria.hpp"

void DMA::reset() {

    ativa = false;

    registrador = 0xFF;

    enderecoOrigem = 0;
    indice = 0;

    ciclosAcumulados = 0;
    atrasoInicial = 0;

}

bool DMA::estaAtiva() const {

    return ativa;

}

uint8_t DMA::lerRegistrador() const {

    return registrador;

}

void DMA::iniciar(uint8_t valor) {

    registrador = valor;

    // A nova transferência começa após um ciclo de máquina de espera.
    // Se já houver uma cópia, ela continua durante essa espera.
    atrasoInicial = CICLOS_POR_BYTE + 1;

}

void DMA::step(int ciclos) {

    for(int i = 0; i < ciclos && (ativa || atrasoInicial > 0); i++) {
        if(atrasoInicial > 0 && --atrasoInicial == 0) {
            // No DMG, páginas E0–FF selecionam o espelho da WRAM para o DMA.
            uint8_t pagina = registrador >= 0xE0 ? registrador - 0x20 : registrador;
            enderecoOrigem = static_cast<uint16_t>(pagina << 8);
            indice = 0;
            ciclosAcumulados = 0;
            ativa = true;
        }

        if(!ativa || ++ciclosAcumulados < CICLOS_POR_BYTE) {
            continue;
        }

        ciclosAcumulados = 0;

        uint16_t origem = enderecoOrigem + indice;
        uint16_t destino = DESTINO + indice;

        uint8_t valor = memoria->lerByte(origem, OrigemAcesso::DMA);

        memoria->escreverByte(destino, valor, OrigemAcesso::DMA);

        indice++;

        if(indice == TAMANHO) {
            ativa = false;
        }
    }

}
