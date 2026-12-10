#pragma once

class Memoria;

class PPU {

    private:

        Memoria &memoria;

    public:

        // Construtor da classe PPU, recebe uma referencia da memoria
        PPU(Memoria &memoriaCompartilhada) : memoria(memoriaCompartilhada) {};

};
