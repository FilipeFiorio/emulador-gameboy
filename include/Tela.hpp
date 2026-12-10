#pragma once

class SDL_Window;

// Abre a janela do emulador e aguarda o pedido de fechamento.
class Tela {
    
    private:
    
        SDL_Window *janela = nullptr;

    public:

        // Construtor padrao;
        Tela() = default;

        // Destrutor
        ~Tela();

        // Uma cópia faria dois objetos tentarem fechar a mesma janela.
        Tela(const Tela &outra) = delete;
        Tela &operator=(const Tela &outra) = delete;

        bool inicializar();
        bool aguardarFechamento();

};
