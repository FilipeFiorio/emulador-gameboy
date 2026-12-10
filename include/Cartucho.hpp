#pragma once

#include <string>
#include <vector>
#include <cstdint>

struct CabecalhoCartucho {
    std::string titulo;

    uint8_t tipoCartucho = 0;
    uint8_t tamanhoRom = 0;
    uint8_t tamanhoRam = 0;
    uint8_t CabecalhoChecksum = 0;
};


class Cartucho {

    private:
    
        std::vector<uint8_t> rom;

        CabecalhoCartucho cabecalho;

        void parserCabecalho();

        bool validarChecksum() const;

    public:

        const CabecalhoCartucho &getCabecalho() const;

        bool carregarROM(const std::string &caminho);

        // O const após os parâmetros indica que o método não altera o cartucho.
        uint8_t lerByte(uint16_t endereco) const;

        std::size_t getTamanho() const;

        bool isCarregado() const;
        
};
