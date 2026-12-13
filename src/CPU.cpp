#include <iostream>

#include "CPU.hpp"
#include "Memoria.hpp"

void CPU::reset() {

    registradores.setAF(0x01B0);
    registradores.setBC(0x0013);
    registradores.setDE(0x00D8);
    registradores.setHL(0x014D);

    registradores.sp = 0xFFFE;
    registradores.pc = 0x0100;

    ime = false;
    halted = false;

}

const Registradores& CPU::getRegistradores() const {

    return registradores;

}

uint8_t CPU::buscarByte() {

    uint8_t valor;

    valor = memoria->lerByte(registradores.pc);

    registradores.pc++;

    return valor;

}

uint16_t CPU::buscarWord() {

    uint8_t low = buscarByte();
    uint8_t high = buscarByte();

    return (static_cast<uint16_t>(high) << 8) | low;

}

int CPU::executarInstrucao(uint8_t opcode) {

    switch (opcode) {

        case 0x00:
            return 4;
        
        case 0x01:
            registradores.setBC(buscarWord());
            return 12;
        
        case 0x06:
            registradores.b = buscarByte();
            return 8;
        
        case 0x0E:
            registradores.c = buscarByte();
            return 8;

        case 0x21:
            registradores.setHL(buscarWord());
            return 12;
        
        case 0x3E:
            registradores.a = buscarByte();
            return 8;
        
        case 0x77:
            memoria->escreverByte(registradores.getHL(), registradores.a);
            return 8;
        
        case 0xC3:
            registradores.pc = buscarWord();
            return 16;

        default:
            std::cerr << "OPCODE nao implementado" + std::to_string(opcode);
            return -1;

    }

}

int CPU::step() {

    if(halted) {
        return 4;
    }

    uint8_t opcode = buscarByte();

    return executarInstrucao(opcode);

}
