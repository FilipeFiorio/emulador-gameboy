#pragma once

#include "CPU.hpp"
#include "Memoria.hpp"
#include "Cartucho.hpp"
#include "PPU.hpp"

// Reunir todos os componentes do gameboy
class Gameboy {

    private:

        // Criando o objeto memoria;
        Memoria memoria;

        //Criando o objeto par simular um cartucho
        Cartucho cartucho;

        // Criando objeto CPU e PPU, ambos utilizando a mesma memoria;
        CPU cpu{memoria};
        PPU ppu{memoria};

    public:

        bool carregarROM(const std::string &caminho);

        bool executar();

};