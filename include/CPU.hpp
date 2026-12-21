#pragma once

#include <cstdint>

#include "Registradores.hpp"

class Memoria;

class CPU {

private:

    bool ime = false;
    bool halted = false;
    bool haltBug = false;
    bool stopped = false;
    
    int atrasoIME = 0;

    Registradores registradores;

    Memoria *memoria;
    
    void escreverRegistrador8(uint8_t codigo, uint8_t valor);
    void escreverRegistrador16(uint8_t codigo, uint16_t valor);
    void push(uint16_t valor);
    void add8(uint8_t valor, bool comCarry);
    void sub8(uint8_t valor, bool comCarry);
    void and8(uint8_t valor);
    void or8(uint8_t valor);
    void xor8(uint8_t valor);
    void cp8(uint8_t valor);
    void addHL(uint16_t valor);
    void daa();
    void cpl();
    void scf();
    void ccf();
    void saltoRelativo(int8_t deslocamento);
    void chamarSubrotina(uint16_t endereco);
    void atualizarIME();
    void executarULA(uint8_t operacao, uint8_t valor);
    
    bool verificarCondicao(uint8_t codigo) const;
    
    int executarInstrucao(uint8_t opcode);
    int executarCB(uint8_t opcode);
    int atenderInterrupcao(uint8_t pendentes);
    
    uint8_t buscarByte();
    uint8_t lerRegistrador8(uint8_t codigo);
    uint8_t dec8(uint8_t valor);
    uint8_t inc8(uint8_t valor);
    uint8_t rlc(uint8_t valor);
    uint8_t rrc(uint8_t valor);
    uint8_t rl(uint8_t valor);
    uint8_t rr(uint8_t valor);
    uint8_t sla(uint8_t valor);
    uint8_t sra(uint8_t valor);
    uint8_t srl(uint8_t valor);
    uint8_t swap(uint8_t valor);
    uint8_t finalizarRotacao(uint8_t resultado, bool carry);
    uint8_t interrupcoesPendentes();

    uint16_t buscarWord();
    uint16_t lerRegistrador16(uint8_t codigo);
    uint16_t pop();
    uint16_t somarDeslocamentosSP(uint8_t imediato);

public:

    CPU(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

    void reset();
    void acordar();

    int step();

};
