#pragma once

#include "CPU.hpp"
#include "Memoria.hpp"
#include "Cartucho.hpp"
#include "PPU.hpp"

// Reunir todos os componentes do gameboy
class Gameboy {

    private:

        //Criando o objeto par simular um cartucho
        Cartucho cartucho;

        // Criando objeto memoria (usa cartucho por isso deve ser criado dps)
        Memoria memoria;

        // Criando objeto CPU e PPU, ambos utilizando a mesma memoria;
        CPU cpu{memoria};
        PPU ppu{memoria};

    public:

        Gameboy(): memoria(cartucho), cpu(memoria), ppu(memoria) {};

        bool carregarROM(const std::string &caminho);

        bool executar();

};
