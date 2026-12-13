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

        uint8_t lerRegistrador8(uint8_t codigo);

        void escreverRegistrador8(uint8_t codigo, uint8_t valor);

        uint16_t lerRegistrador16(uint8_t codigo);

        void escreverRegistrador16(uint8_t codigo, uint16_t valor);

        void push(uint16_t valor);

        uint16_t pop();

    public:

        // Construtor da classe CPU, recebe uma referencia da memoria
        CPU(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

        void reset();

        const Registradores &getRegistradores() const;

        int step();

};
