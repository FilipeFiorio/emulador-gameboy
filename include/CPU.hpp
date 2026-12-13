#pragma once

#include <cstdint>

#include "Registradores.hpp"

class Memoria;

class CPU {
    
    private:

        Memoria *memoria;

        Registradores registradores;

        bool ime = false;
        bool halted = false;

        uint8_t buscarByte();

        uint16_t buscarWord();

        int executarInstrucao(uint8_t opcode);

    public:

        // Construtor da classe CPU, recebe uma referencia da memoria
        CPU(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

        void reset();

        const Registradores &getRegistradores() const;

        int step();

};
