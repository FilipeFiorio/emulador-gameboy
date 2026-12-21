#pragma once

#include <string>
#include <vector>
#include <cstdint>


class Cartucho {

private:
    
    std::vector<uint8_t> rom;
    bool validarChecksum() const;

public:

    bool carregarROM(const std::string &caminho);

    uint8_t lerByte(uint16_t endereco) const;

};
