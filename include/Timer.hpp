#pragma once

#include <cstdint>

class Memoria;

class Timer {

private:

    Memoria *memoria;

    uint16_t contadorInterno = 0;

    uint8_t tima = 0;
    uint8_t tma = 0;
    uint8_t tac = 0;

    int atrasoOverflow = 0;
    int ciclosRecarga = 0;

    bool sinalTimer() const;

    void incrementarTIMA();
    void solicitarInterrupcao();
    void detectarBorda(bool sinalAnterior);

public:

    Timer(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

    void reset();

    // Recebe ciclos de relógio da CPU. Um ciclo de máquina equivale a quatro.
    void step(int ciclos);

    uint8_t lerByte(uint16_t endereco) const;

    void escreverByte(uint16_t endereco, uint8_t valor);

};
