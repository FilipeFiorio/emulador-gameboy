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

        int atrasoIME = 0;

        bool haltBug = false;
        bool stopped = false;

        uint8_t buscarByte();

        uint16_t buscarWord();

        int executarInstrucao(uint8_t opcode);

        uint8_t lerRegistrador8(uint8_t codigo);

        void escreverRegistrador8(uint8_t codigo, uint8_t valor);

        uint16_t lerRegistrador16(uint8_t codigo);

        void escreverRegistrador16(uint8_t codigo, uint16_t valor);

        void push(uint16_t valor);

        uint16_t pop();

        void add8(uint8_t valor, bool comCarry);
        void sub8(uint8_t valor, bool comCarry);

        uint8_t inc8(uint8_t valor);
        uint8_t dec8(uint8_t valor);

        void and8(uint8_t valor);
        void or8(uint8_t valor);
        void xor8(uint8_t valor);
        void cp8(uint8_t valor);

        void addHL(uint16_t valor);
        uint16_t somarDeslocamentosSP(uint8_t imediato);

        void daa();
        void cpl();
        void scf();
        void ccf();

        bool verificarCondicao(uint8_t codigo) const;

        void saltoRelativo(int8_t deslocamento);

        void chamarSubrotina(uint16_t endereco);

        uint8_t rlc(uint8_t valor);
        uint8_t rrc(uint8_t valor);

        uint8_t rl(uint8_t valor);
        uint8_t rr(uint8_t valor);

        uint8_t sla(uint8_t valor);
        uint8_t sra(uint8_t valor);
        uint8_t srl(uint8_t valor);

        uint8_t swap(uint8_t valor);

        uint8_t finalizarRotacao(uint8_t resultado, bool carry);

        int executarCB(uint8_t opcode);

        uint8_t interrupcoesPendentes();

        int atenderInterrupcao(uint8_t pendentes);

        void atualizarIME();

    public:

        // Construtor da classe CPU, recebe uma referencia da memoria
        CPU(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

        void reset();

        const Registradores &getRegistradores() const;

        int step();

        void acordar();

};
