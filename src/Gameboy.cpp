#include <chrono>
#include <thread>
#include <iostream>
#include <cstdint>
#include <format>

#include <SDL3/SDL_error.h>

#include <SDL3/SDL_log.h>
#include "Gameboy.hpp"
#include "Tela.hpp"

bool Gameboy::executar() {

    Tela tela;

    if (!tela.inicializar()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());
        return false;
    }

    cpu.reset();

    bool executando = true;

    sincronizador.reset();

    using Relogio = std::chrono::steady_clock;

    auto inicioMedicao = Relogio::now();
    uint64_t ciclosMedidos = 0;
    uint64_t framesMedidos = 0;

    while (executando) {

        processarEventos(executando);

        if(!executando) {
            break;
        }

        if(pausado) {
            sincronizador.reset();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            continue;
        }

        sincronizador.atualizar();

        int ciclosLote = 0;

        const int MAX_CICLOS_LOTE = 8192;

        while (sincronizador.podeExecutar() && ciclosLote < MAX_CICLOS_LOTE) {

            int ciclos = executarCicloEmulacao();

            if (ciclos < 0) {
                return false;
            }

            if(ciclos == 0) {
                sincronizador.reset();
                break;
            }

            sincronizador.consumirCiclos(ciclos);
            ciclosMedidos += ciclos;

            ciclosLote += ciclos;

            if(ppu.isFramePronto()) {
                break;
            }

        }

        if(ppu.isFramePronto()) {
            ppu.consumirFrame();
            if (!tela.renderizar(ppu.getFramebuffer().data())) {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", SDL_GetError());
                return false;
            }
            framesMedidos++;
        }

        if(!sincronizador.podeExecutar()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        auto agora = Relogio::now();

        double segundos = std::chrono::duration<double>(agora - inicioMedicao).count();

        if(segundos >= 1.0) {
            double fps = framesMedidos / segundos;
            double frequencia = ciclosMedidos / segundos;
            double percentual = frequencia / Sincronizador::FREQUENCIA_CPU * 100.0;

            tela.setTitulo(std::format("Game Boy DMG-01 - FPS: {:.2f} - {:.1f}%", fps, percentual));

            inicioMedicao = agora;
            ciclosMedidos = 0;
            framesMedidos = 0;
        }

    }

    return true;

}

bool Gameboy::carregarROM(const std::string &caminho) {

    return cartucho.carregarROM(caminho);
    
}

std::optional<Botao> Gameboy::mapearTecla(SDL_Scancode tecla) const {

    switch (tecla) {

        case SDL_SCANCODE_RIGHT:
            return Botao::Direita;
        
        case SDL_SCANCODE_LEFT:
            return Botao::Esquerda;

        case SDL_SCANCODE_UP:
            return Botao::Cima;

        case SDL_SCANCODE_DOWN:
            return Botao::Baixo;

        case SDL_SCANCODE_Z:
            return Botao::A;

        case SDL_SCANCODE_X:
            return Botao::B;

        case SDL_SCANCODE_BACKSPACE:
            return Botao::Select;

        case SDL_SCANCODE_RETURN:
            return Botao::Start;

        default:
            return std::nullopt;

    }

}

void Gameboy::processarEventos(bool &executando) {

    SDL_Event evento;

    while(SDL_PollEvent(&evento)) {

        switch (evento.type) {

            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                executando = false;
                break;
            
            case SDL_EVENT_WINDOW_FOCUS_LOST:
                controle.soltarTodos();
                break;

            case SDL_EVENT_KEY_DOWN: {
                
                if(evento.key.repeat) {
                    break;
                }

                if(evento.key.scancode == SDL_SCANCODE_ESCAPE) {
                    executando = false;
                    break;  
                }

                auto botao = mapearTecla(evento.key.scancode);

                if(botao.has_value()) {
                    controle.pressionar(*botao);
                    cpu.acordar();
                }

                switch (evento.key.scancode) {

                    case SDL_SCANCODE_F1:

                        sincronizador.setVelocidade(0.5);

                        break;

                    case SDL_SCANCODE_F2:

                        sincronizador.setVelocidade(1.0);

                        break;

                    case SDL_SCANCODE_F3:

                        sincronizador.setVelocidade(2.0);

                        break;

                    case SDL_SCANCODE_F4:

                        sincronizador.setVelocidade(4.0);

                        break;

                    case SDL_SCANCODE_F5:

                        pausado = !pausado;

                        sincronizador.reset();

                        break;

                    default:

                        break;

                }

                break;
            
            }
            case SDL_EVENT_KEY_UP: {
                
                auto botao = mapearTecla(evento.key.scancode);

                if(botao.has_value()) {
                    controle.soltar(*botao);
                }

                break;

            }
        
        }

    }

}

int Gameboy::executarCicloEmulacao() {

    int ciclos = cpu.step();

    for(int i = 0; i < ciclos; i++) {
        timer.step(1);
        dma.step(1);
        ppu.step(1);
    }

    return ciclos;

}
