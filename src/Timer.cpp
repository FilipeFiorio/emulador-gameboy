#include "Timer.hpp"
#include "Memoria.hpp"

void Timer::reset() {

    contadorInterno = 0;

    tima = 0;
    tma = 0;
    tac = 0;

    atrasoOverflow = 0;
    ciclosRecarga = 0;

}

bool Timer::sinalTimer() const {

    if((tac & 0x04) == 0) {
        return false;
    }

    // diferentes frequencias
    static const uint8_t bits[] = {9, 3, 5, 7};

    uint8_t bit = bits[tac & 0x03];

    return (contadorInterno & (1 << bit)) != 0;

}

void Timer::detectarBorda(bool sinalAnterior) {

    bool sinalAtual = sinalTimer();

    if(sinalAnterior && !sinalAtual) {
        incrementarTIMA();
    }

}

void Timer::incrementarTIMA() {

    if(atrasoOverflow > 0 || ciclosRecarga > 0) {
        return;
    }

    if(tima == 0xFF) {
        tima = 0x00;
        atrasoOverflow = 4;
    } else {
        tima++;
    }

}

void Timer::solicitarInterrupcao() {

    uint8_t flags = memoria->lerByte(0xFF0F, OrigemAcesso::Interno);

    flags |= 0x04;

    memoria->escreverByte(0xFF0F, flags, OrigemAcesso::Interno);

}

void Timer::step(int ciclos) {

    for(int i = 0; i < ciclos; i++) {
        if(ciclosRecarga > 0) {
            ciclosRecarga--;
        }

        if(atrasoOverflow > 0) {
            atrasoOverflow--;

            if(atrasoOverflow == 0) {
                tima = tma;
                ciclosRecarga = 4;
                solicitarInterrupcao();
            }
        }

        bool sinalAnterior = sinalTimer();
        contadorInterno++;
        detectarBorda(sinalAnterior);
    }

}

uint8_t Timer::lerByte(uint16_t endereco) const {

    switch (endereco) {

        case 0xFF04:
            return contadorInterno >> 8;
        
        case 0xFF05:
            return tima;

        case 0xFF06:
            return tma;

        case 0xFF07:
            return tac | 0xF8;

        default:
            return 0xFF;

    }

}

void Timer::escreverByte(uint16_t endereco, uint8_t valor) {

    switch (endereco) {

        case 0xFF04: {
            bool sinalAnterior = sinalTimer();
            contadorInterno = 0;
            detectarBorda(sinalAnterior);
            break;
        }

        case 0xFF05:

            if(ciclosRecarga == 0) {
                tima = valor;
                atrasoOverflow = 0;
            }
            break;

        case 0xFF06:
            tma = valor;
            if(ciclosRecarga > 0) {
                tima = valor;
            }
            break;

        case 0xFF07: {
            bool sinalAnterior = sinalTimer();
            tac = valor & 0x07;
            detectarBorda(sinalAnterior);
            break;
        }

    }

}
