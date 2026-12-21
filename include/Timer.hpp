#pragma once

#include <cstdint>

class Memoria;

class Timer {

private:

    int atrasoOverflow = 0;
    int ciclosRecarga = 0;
    
    uint8_t tima = 0;
    uint8_t tma = 0;
    uint8_t tac = 0;

    uint16_t contadorInterno = 0;

    Memoria *memoria;

    void solicitarInterrupcao();
    void incrementarTIMA();
    void detectarBorda(bool sinalAnterior);

    bool sinalTimer() const;

public:

    Timer(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

    void step(int ciclos);
    void escreverByte(uint16_t endereco, uint8_t valor);

    uint8_t lerByte(uint16_t endereco) const;

};
