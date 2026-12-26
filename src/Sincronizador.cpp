#include <algorithm>
#include <cmath>

#include "Sincronizador.hpp"

Sincronizador::Sincronizador() {

    reset();

}

void Sincronizador::reset() {

    ultimoInstante = Relogio::now();
    saldoCiclos = 0.0; 

}

void Sincronizador::atualizar() {

    auto agora = Relogio::now();

    double segundos = std::chrono::duration<double>(agora - ultimoInstante).count();

    ultimoInstante = agora;

    acumularTempo(segundos);

}

void Sincronizador::acumularTempo(double segundos) {

    if(!std::isfinite(segundos) || segundos <= 0.0) {
        return;
    }

    segundos = std::min(segundos, TEMPO_MAX);

    double novosCiclos = segundos * FREQUENCIA_CPU * velocidade;

    saldoCiclos += novosCiclos;

    double limite = TEMPO_MAX * FREQUENCIA_CPU * velocidade;

    saldoCiclos = std::min(limite, saldoCiclos);

}

void Sincronizador::consumirCiclos(int ciclos) {

    if(ciclos > 0) {
        saldoCiclos -= ciclos;
    }

}

bool Sincronizador::podeExecutar() const {

    return saldoCiclos >= 1.0;

}

void Sincronizador::setVelocidade(double multiplicador) {

    if(!std::isfinite(multiplicador)) {
        return;
    }

    velocidade = std::clamp(multiplicador, 0.25, 4.0);

    reset();

}

