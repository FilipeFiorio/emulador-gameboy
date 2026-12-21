#pragma once

#include <cstdint>

class Memoria;

enum class Botao : uint8_t {

    Direita = 0,
    Esquerda = 1,
    Cima = 2,
    Baixo = 3,

    A = 4,
    B = 5,
    Select = 6,
    Start = 7

};

class Controle {

private:

    Memoria *memoria;

    uint8_t direcionais = 0x0F;
    uint8_t acoes = 0x0F;   
    uint8_t selecao = 0x30;

    void detectarBorda(uint8_t estadoAnterior);
    void solicitarInterrupcao();
    
    uint8_t obterEstado() const;
    
public:

    Controle(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

    void escreverByte(uint8_t valor);
    void pressionar(Botao botao);
    void soltar(Botao botao);
    void soltarTodos();
    
    uint8_t lerByte() const;

};

