#pragma once

#include <cstdint>


// Flags para o registrado F
enum class Flag : uint8_t {

    Z = 0x80, // Zero
    N = 0x40, // Subtract
    H = 0x20, // Half Carry
    C = 0x10  // Carry

};

struct Registradores {

    uint8_t a = 0;
    uint8_t f = 0;

    uint8_t b = 0;
    uint8_t c = 0;

    uint8_t d = 0;
    uint8_t e = 0;

    uint8_t h = 0;
    uint8_t l = 0;

    uint16_t sp = 0;
    uint16_t pc = 0;

    // Os registradores podem se juntar 
    uint16_t getAF() const {
        return (static_cast<uint16_t>(a) << 8) | f;
    }

    uint16_t getBC() const {
        return (static_cast<uint16_t>(b) << 8) | c;
    }

    uint16_t getDE() const {
        return (static_cast<uint16_t>(d) << 8) | e;
    }

    uint16_t getHL() const {
        return (static_cast<uint16_t>(h) << 8) | l;
    }

    void setAF(uint16_t valor) {
        a = valor >> 8;
        f = valor & 0xF0; 
    }

    void setBC(uint16_t valor) {
        b = valor >> 8;
        c = valor & 0xFF;
    }

    void setDE(uint16_t valor) {
        d = valor >> 8;
        e = valor & 0xFF;
    }

    void setHL(uint16_t valor) {
        h = valor >> 8;
        l = valor & 0xFF;
    }

    bool getFlag(Flag flag) const {
        return (f & static_cast<uint8_t>(flag)) != 0;
    }

    void setFlag(Flag flag, bool estado) {

        uint8_t mascara = static_cast<uint8_t>(flag);

        if(estado) {
            f |= mascara;
        } else {
            f &= ~mascara;
        }

        f &= 0xF0;
    }

};
