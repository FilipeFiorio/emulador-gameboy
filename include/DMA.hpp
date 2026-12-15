#pragma once

#include <cstdint>

class Memoria;

class DMA {

private:

    Memoria *memoria;

    bool ativa = false;

    uint8_t registrador = 0xFF;

    uint16_t enderecoOrigem = 0;
    uint16_t indice = 0;

    int ciclosAcumulados = 0;
    int atrasoInicial = 0;

    static const uint16_t DESTINO = 0xFE00;
    static const uint16_t TAMANHO = 0xA0;
    static const int CICLOS_POR_BYTE = 4;

public:

    DMA(Memoria &memoriaCompartilahda) : memoria(&memoriaCompartilahda) {};

    void reset();
    void iniciar(uint8_t valor);
    void step(int ciclos);

    bool estaAtiva() const;

    uint8_t lerRegistrador() const;

};