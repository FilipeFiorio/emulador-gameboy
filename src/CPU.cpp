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


    if(opcode >= 0x40 && opcode <= 0x7F && opcode != 0x76) {

        uint8_t destino = (opcode >> 3) & 0x07;

        uint8_t origem = opcode & 0x07;

        uint8_t valor = lerRegistrador8(origem);

        escreverRegistrador8(destino, valor);

        if(destino == 6 || origem == 6) {
            return 8;
        }

        return 4;

    }

    if((opcode & 0xC7) == 0x06) {

        uint8_t destino = (opcode >> 3) & 0x07;

        uint8_t valor = buscarByte();

        escreverRegistrador8(destino, valor);

        return destino == 6 ? 12 : 8;

    }

    if((opcode & 0xCF) == 0x01) {

        uint8_t destino = (opcode >> 4) & 0x03;

        uint16_t valor = buscarWord();

        escreverRegistrador16(destino, valor);

        return 12;

    }

    if((opcode & 0xCF) == 0xC5) {

        uint8_t codigo = (opcode >> 4) & 0x03;

        uint16_t valor = codigo == 3 ? registradores.getAF() : lerRegistrador16(codigo);

        push(valor);

        return 16;

    }

    if((opcode & 0xCF) == 0xC1) {

        uint8_t codigo = (opcode >> 4) & 0x03;

        uint16_t valor = pop();

        if(codigo == 3) {
            registradores.setAF(valor);
        } else {
            escreverRegistrador16(codigo, valor);
        }

        return 12;

    }

    if((opcode & 0xC0) == 0x80) {

        uint8_t operacao = (opcode >> 3) & 0x07;
        
        uint8_t origem = opcode & 0x07;
        
        uint8_t valor = lerRegistrador8(origem);
        
        switch (operacao) {

            case 0:
                add8(valor, false);
                break;
            
            case 1:
                add8(valor, true);
                break;
            
            case 2:
                sub8(valor, false);
                break;
            
            case 3:
                sub8(valor, true);
                break;

            case 4:
                and8(valor);
                break;
            
            case 5:
                xor8(valor);
                break;
            
            case 6:
                or8(valor);
                break;
            
            case 7:
                cp8(valor);
                break;

            default:
                std::cerr << "Nenhuma operacao realizada!!!!!" + std::to_string(operacao);
                break;

        }

        return origem == 6 ? 8 : 4;

    }

    if((opcode & 0xC7) == 0xC6) {

        uint8_t operacao = (opcode >> 3) & 0x07;
        
        uint8_t valor = buscarByte();
        
        switch (operacao) {

            case 0:
                add8(valor, false);
                break;
            
            case 1:
                add8(valor, true);
                break;
            
            case 2:
                sub8(valor, false);
                break;
            
            case 3:
                sub8(valor, true);
                break;

            case 4:
                and8(valor);
                break;
            
            case 5:
                xor8(valor);
                break;
            
            case 6:
                or8(valor);
                break;
            
            case 7:
                cp8(valor);
                break;

            default:
                std::cerr << "Nenhuma operacao realizada!!!!!" + std::to_string(operacao);
                break;

        }

        return 8;

    }

    if((opcode & 0xC7) == 0x04) {

        uint8_t codigo = (opcode >> 3) & 0x07;

        uint8_t valor = lerRegistrador8(codigo);

        escreverRegistrador8(codigo, inc8(valor));

        return codigo == 6 ? 12 : 4;

    }

    if((opcode & 0xC7) == 0x05) {

        uint8_t codigo = (opcode >> 3) & 0x07;

        uint8_t valor = lerRegistrador8(codigo);

        escreverRegistrador8(codigo, dec8(valor));

        return codigo == 6 ? 12 : 4;

    }

    if ((opcode & 0xCF) == 0x09) {

        uint8_t codigo = (opcode >> 4) & 0x03;

        addHL(lerRegistrador16(codigo));

        return 8;

    }
  
    if ((opcode & 0xCF) == 0x03) {

        uint8_t codigo = (opcode >> 4) & 0x03;

        uint16_t valor = lerRegistrador16(codigo);

        escreverRegistrador16(codigo, static_cast<uint16_t>(valor + 1));

        return 8;

    }

    if ((opcode & 0xCF) == 0x0B) {

        uint8_t codigo = (opcode >> 4) & 0x03;

        uint16_t valor = lerRegistrador16(codigo);

        escreverRegistrador16(codigo, static_cast<uint16_t>(valor - 1));

        return 8;

    }
    
    switch (opcode) {

        case 0x00:
            return 4;
        
        case 0x01:
            registradores.setBC(buscarWord());
            return 12;

        case 0x02:
            memoria->escreverByte(registradores.getBC(), registradores.a);
            return 8;
        
        case 0x06:
            registradores.b = buscarByte();
            return 8;

        case 0x08: {

            uint16_t endereco = buscarWord();

            memoria->escreverWord(endereco, registradores.sp);

            return 20;

        }

        case 0x0A:
            registradores.a = memoria->lerByte(registradores.getBC());
            return 8;
        
        case 0x0E:
            registradores.c = buscarByte();
            return 8;

        case 0x12:
            memoria->escreverByte(registradores.getDE(), registradores.a);
            return 8;

        case 0x1A:
            registradores.a = memoria->lerByte(registradores.getDE());
            return 8;

        case 0x21:
            registradores.setHL(buscarWord());
            return 12;

        case 0x22: {

            uint16_t endereco = registradores.getHL();

            memoria->escreverByte(endereco, registradores.a);

            registradores.setHL(endereco + 1);

            return 8;

        }

        case 0x27:
            daa();
            return 4;

        case 0x2A: {

            uint16_t endereco = registradores.getHL();

            registradores.a = memoria->lerByte(endereco);

            registradores.setHL(endereco + 1);

            return 8;

        }  

        case 0x2F:
            cpl();
            return 4;
        
        case 0x32: {

            uint16_t endereco = registradores.getHL();

            memoria->escreverByte(endereco, registradores.a);

            registradores.setHL(endereco - 1);

            return 8;

        }

        case 0x37:
            scf();
            return 4;

        case 0x3A: {

            uint16_t endereco = registradores.getHL();

            registradores.a = memoria->lerByte(endereco);

            registradores.setHL(endereco - 1);
            
            return 8;

        }
        
        case 0x3E:
            registradores.a = buscarByte();
            return 8;
        
        case 0x3F:
            ccf();
            return 4;
        
        case 0x77:
            memoria->escreverByte(registradores.getHL(), registradores.a);
            return 8;
        
        case 0xC3:
            registradores.pc = buscarWord();
            return 16;

        case 0xE0: {

            uint16_t endereco = 0xFF00 + buscarByte();

            memoria->escreverByte(endereco, registradores.a);

            return 12;

        }

        case 0xE2: 
            memoria->escreverByte(0xFF00 + registradores.c, registradores.a);
            return 8;

        case 0xE8:
            registradores.sp = somarDeslocamentosSP(buscarByte());
            return 16;

        case 0xEA: {

            uint16_t endereco =  buscarWord();

            memoria->escreverByte(endereco, registradores.a);

            return 16;

        }

        case 0xF0: {

            uint16_t endereco = 0xFF00 + buscarByte();

            registradores.a = memoria->lerByte(endereco);

            return 12;

        }

        case 0xF2:
            registradores.a = memoria->lerByte(0xFF00 + registradores.c);
            return 8;

        case 0xFA: {

            uint16_t endereco = buscarWord();

            registradores.a = memoria->lerByte(endereco);

            return 16;

        }
        case 0xF8:
            registradores.setHL(somarDeslocamentosSP(buscarByte()));
            return 12;

        case 0xF9:
            registradores.sp = registradores.getHL();
            return 8;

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

uint8_t CPU::lerRegistrador8(uint8_t codigo) {

    switch (codigo) {

        case 0:
            return registradores.b;

        case 1: 
            return registradores.c;

        case 2:
            return registradores.d;

        case 3:
            return registradores.e;
        
        case 4:
            return registradores.h;
        
        case 5:
            return registradores.l;
        
        case 6:
            return memoria->lerByte(registradores.getHL());

        case 7:
            return registradores.a;

        default:
            std::cerr << "Registrador invalido" + std::to_string(codigo);
            return -1;

    }

}

void CPU::escreverRegistrador8(uint8_t codigo, uint8_t valor) {

    switch (codigo) {

        case 0:
            registradores.b = valor;
            break;

        case 1:
            registradores.c = valor;
            break;
        
        case 2:
            registradores.d = valor;
            break;
        
        case 3:
            registradores.e = valor;
            break;

        case 4:
            registradores.h = valor;
            break;

        case 5:
            registradores.l = valor;
            break;

        case 6:
            memoria->escreverByte(registradores.getHL(), valor);
            break;
        
        case 7:
            registradores.a = valor;
            break;
        
        default:
            std::cerr << "Registrador invalido" + std::to_string(codigo);
            return;


    }

}

uint16_t CPU::lerRegistrador16(uint8_t codigo) {

    switch(codigo) {

        case 0:
            return registradores.getBC();
        
        case 1:
            return registradores.getDE();
        
        case 2:
            return registradores.getHL();
        
        case 3:
            return registradores.sp;

        default:
            std::cerr << "Registrador inválido" + std::to_string(codigo);
            return -1;

    }

}

void CPU::escreverRegistrador16(uint8_t codigo, uint16_t valor) {

    switch (codigo){
        case 0:
            registradores.setBC(valor);
            break;

        case 1:
            registradores.setDE(valor);
            break;
        
        case 2:
            registradores.setHL(valor);
            break;

        case 3:
            registradores.sp = valor;
            break;
        
        default:
            std::cerr << "Registrador invalido" + std::to_string(codigo);
            return;
    }

}

void CPU::push(uint16_t valor) {

    registradores.sp--;

    memoria->escreverByte(registradores.sp, static_cast<uint8_t>(valor >> 8));

    registradores.sp--;

    memoria->escreverByte(registradores.sp, static_cast<uint8_t>(valor & 0xFF));

}

uint16_t CPU::pop() {

    uint8_t low = memoria->lerByte(registradores.sp);

    registradores.sp++;

    uint8_t high = memoria->lerByte(registradores.sp);

    registradores.sp++;

    return (static_cast<uint16_t>(high) << 8) | low;

}

void CPU::add8(uint8_t valor, bool comCarry) {

    uint8_t a = registradores.a;

    uint8_t carry = (comCarry && registradores.getFlag(Flag::C)) ? 1 : 0;

    uint16_t resultado = a + valor + carry;

    registradores.a = static_cast<uint8_t>(resultado);

    registradores.setFlag(Flag::Z, registradores.a == 0);
    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, ((a & 0x0F) + (valor & 0x0F) + carry) > 0x0F);
    registradores.setFlag(Flag::C, resultado > 0xFF);

}

void CPU::sub8(uint8_t valor, bool comCarry) {

    uint8_t a = registradores.a;

    uint8_t carry = (comCarry && registradores.getFlag(Flag::C)) ? 1 : 0;

    int resultado = a - valor - carry;

    registradores.a = static_cast<uint8_t>(resultado);

    registradores.setFlag(Flag::Z, registradores.a == 0);
    registradores.setFlag(Flag::N, true);
    registradores.setFlag(Flag::H, (a & 0x0F) < ((valor & 0x0F) + carry));
    registradores.setFlag(Flag::C, resultado < 0);

}

uint8_t CPU::inc8(uint8_t valor) {

    uint8_t resultado = valor + 1;

    registradores.setFlag(Flag::Z, resultado == 0);
    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, (valor & 0x0F) == 0x0F);

    return resultado;

}

uint8_t CPU::dec8(uint8_t valor) {

    uint8_t resultado = valor - 1;

    registradores.setFlag(Flag::Z, resultado == 0);
    registradores.setFlag(Flag::N, true);
    registradores.setFlag(Flag::H, (valor & 0x0F) == 0);

    return resultado;

}

void CPU::and8(uint8_t valor) {

    registradores.a &= valor;

    registradores.setFlag(Flag::Z, registradores.a == 0);
    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, true);
    registradores.setFlag(Flag::C, false);

}

void CPU::or8(uint8_t valor) {

    registradores.a |= valor;

    registradores.setFlag(Flag::Z, registradores.a == 0);
    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, false);
    registradores.setFlag(Flag::C, false);

}

void CPU::xor8(uint8_t valor) {

    registradores.a ^= valor;

    registradores.setFlag(Flag::Z, registradores.a == 0);
    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, false);
    registradores.setFlag(Flag::C, false);

}

void CPU::cp8(uint8_t valor) {

    uint8_t a = registradores.a;

    registradores.setFlag(Flag::Z, a == valor);
    registradores.setFlag(Flag::N, true);
    registradores.setFlag(Flag::H, (a & 0x0F) < (valor & 0x0F));
    registradores.setFlag(Flag::C, a < valor);

}

void CPU::addHL(uint16_t valor) {

    uint16_t hl = registradores.getHL();

    uint32_t resultado = static_cast<uint32_t>(hl + valor);

    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, ((hl & 0x0FFF) + (valor & 0x0FFF)) > 0x0FFF);
    registradores.setFlag(Flag::C, resultado > 0xFFFF);
    
    registradores.setHL(static_cast<uint16_t>(resultado));

}

uint16_t CPU::somarDeslocamentosSP(uint8_t imediato) {

    uint16_t sp = registradores.sp;

    int8_t deslocamento = static_cast<int8_t>(imediato);

    registradores.setFlag(Flag::Z, false);
    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, ((sp & 0x0F) + (imediato & 0x0F)) > 0x0F);
    registradores.setFlag(Flag::C, ((sp & 0xFF) + imediato) > 0xFF);

    return static_cast<uint16_t>(sp + deslocamento);

}

void CPU::cpl() {

    registradores.a = static_cast<uint8_t>(~registradores.a);

    registradores.setFlag(Flag::N, true);
    registradores.setFlag(Flag::H, true);

}

void CPU::scf() {

    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, false);
    registradores.setFlag(Flag::C, true);

}

void CPU::ccf() {

    bool carry = registradores.getFlag(Flag::C);

    registradores.setFlag(Flag::N, false);
    registradores.setFlag(Flag::H, false);
    registradores.setFlag(Flag::C, !carry);

}

void CPU::daa() {

    uint8_t ajuste = 0;

    bool carry = registradores.getFlag(Flag::C);
    bool halfCarry = registradores.getFlag(Flag::H);
    bool subtract = registradores.getFlag(Flag::N);

    uint8_t a = registradores.a;

    if (!subtract) {

        if (carry || a > 0x99) {
            ajuste |= 0x60;
            carry = true;
        }

        if (halfCarry || (a & 0x0F) > 0x09) {
            ajuste |= 0x06;
        }

        a += ajuste;

    } else {

        if (carry) {
            ajuste |= 0x60;
        }

        if (halfCarry) {
            ajuste |= 0x06;
        }

        a -= ajuste;

    }

    registradores.a = a;

    registradores.setFlag(Flag::Z, a == 0);
    registradores.setFlag(Flag::H, false);
    registradores.setFlag(Flag::C, carry);

}
