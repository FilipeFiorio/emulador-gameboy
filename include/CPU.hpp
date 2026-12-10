#pragma once

class Memoria;

class CPU {
    
    // Atributos
    private:

        Memoria &memoria;

    // Métodos
    public:

        // Construtor da classe CPU, recebe uma referencia da memoria
        CPU(Memoria &memoriaCompartilhada) : memoria(memoriaCompartilhada) {};

};
