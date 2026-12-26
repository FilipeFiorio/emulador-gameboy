#pragma once

#include <chrono>

class Sincronizador {

public:

    static constexpr double FREQUENCIA_CPU = 4194304.0;

    Sincronizador();

    void reset();
    void atualizar();

    void acumularTempo(double segundos);

    void consumirCiclos(int ciclos);

    bool podeExecutar() const;


    void setVelocidade(double multiplicador);


private:

    using Relogio = std::chrono::steady_clock;
    Relogio::time_point ultimoInstante;

    double saldoCiclos = 0.0;
    double velocidade = 1.0;

    static constexpr double TEMPO_MAX = 0.05;


};
