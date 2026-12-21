#include "Controle.hpp"
#include "Memoria.hpp"

uint8_t Controle::obterEstado() const {

    uint8_t estado = 0x0F;

    if(!(selecao & 0x10)) {
        estado &= direcionais;
    }

    if(!(selecao & 0x20)) {
        estado &= acoes;
    }

    return estado;

}

uint8_t Controle::lerByte() const {

    return 0xC0 | selecao | obterEstado();

}

void Controle::escreverByte(uint8_t valor) {

    uint8_t estadoAnterior = obterEstado();

    selecao = valor & 0x30;

    detectarBorda(estadoAnterior);

}

void Controle::solicitarInterrupcao() {

    uint8_t interrupcoes = memoria->lerByte(0xFF0F, OrigemAcesso::Interno);

    interrupcoes |= 0x10;

    memoria->escreverByte(0xFF0F, interrupcoes, OrigemAcesso::Interno);

}

void Controle::detectarBorda(uint8_t estadoAnterior) {

    uint8_t estadoAtual = obterEstado();

    uint8_t bordasDescidas = estadoAnterior & ~estadoAtual & 0x0F;

    if(bordasDescidas != 0) {
        solicitarInterrupcao();
    }

}

void Controle::pressionar(Botao botao) {

    uint8_t estadoAnterior = obterEstado();

    uint8_t codigo = static_cast<uint8_t>(botao);

    uint8_t mascara = 1 << (codigo & 0x03);

    if(codigo < 4) {
        direcionais &= ~mascara;
    } else {
        acoes &= ~mascara;
    }

    detectarBorda(estadoAnterior);

}

void Controle::soltar(Botao botao) {


    uint8_t codigo = static_cast<uint8_t>(botao);

    uint8_t mascara = 1 << (codigo & 0x03);

    if(codigo < 4) {
        direcionais |= mascara;
    } else {
        acoes |= mascara;
    }

}

void Controle::soltarTodos() {

    direcionais = 0x0F;
    acoes = 0x0F;

}

