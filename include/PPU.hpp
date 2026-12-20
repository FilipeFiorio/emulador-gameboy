#pragma once

#include <cstdint>
#include <array>

class Memoria;

enum class PPUMode : uint8_t {

    HBlank = 0,
    VBlank = 1,
    OAMScan = 2,
    Drawing = 3

};

class PPU {

public:

    static const int LARGURA = 160;
    static const int ALTURA = 144;

    PPU(Memoria &memoriaCompartilhada) : memoria(&memoriaCompartilhada) {};

    void reset();

    void step(int ciclos);

    bool lcdHabilitado() const;

    PPUMode getModo() const;

    bool isFramePronto() const;

    void consumirFrame();

    uint8_t lerByte(uint16_t endereco) const;

    void escreverByte(uint16_t endereco, uint8_t valor);

    using Framebuffer = std::array<uint8_t, LARGURA * ALTURA>;

    const Framebuffer &getFramebuffer() const;

private:

    Memoria *memoria;

    uint8_t lcdc = 0x91;
    uint8_t stat = 0;
    uint8_t scy = 0;
    uint8_t scx = 0;
    uint8_t ly = 0;
    uint8_t lyc = 0;
    uint8_t bgp = 0xFC;
    uint8_t obp0 = 0xFF;
    uint8_t obp1 = 0xFF;
    uint8_t wy = 0;
    uint8_t wx = 0;

    PPUMode modo = PPUMode::OAMScan;

    int ciclosLinha = 0;

    bool framePronto = false;
    bool sinalSTAT = false;

    static const int CICLOS_LINHA = 456;
    static const int LINHAS_VISIVEIS = 144;
    static const int TOTAL_LINHAS = 154;
    static const int FIM_OAM = 80;
    static const int FIM_DRAWING = 252;

    Framebuffer framebuffer{};
    std::array<uint8_t, LARGURA> indicesBackground{};

    uint8_t linhaJanela = 0;

    struct Sprite {

        uint8_t x;
        uint8_t y;
        uint8_t tile;
        uint8_t flags;
        uint8_t indiceOAM;

    };

    static const int TOTAL_SPRITES = 40;
    static const int MAX_SPRITES_LINHA = 10;
    static const uint16_t BASE_OAM = 0xFE00;

    std::array<Sprite, MAX_SPRITES_LINHA> spritesLinha{};

    int quantidadeSprites = 0;
    int alturaSpritesLinha = 8;

    bool condicaoVerticalJanela = true;

    void alterarModo(PPUMode novoModo);
    void atualizarSTAT();
    void solicitarInterrupcao(uint8_t mascara);
    void finalizarLinha();

    uint8_t lerPixelTile(uint16_t enderecoTile, uint8_t x, uint8_t y) const;
    uint8_t aplicarPaleta(uint8_t indiceCor, uint8_t paleta) const;

    uint16_t obterEnderecoTile(uint8_t indiceTile) const;

    void renderizarBackground();
    void renderizarLinha();
    void renderizarJanela();
    void renderizarSprites();

    void atualizarCondicaoVerticalJanela();

    int obterAlturaSprite() const;
    void selecionarSprites();

    uint8_t lerPixelSprite(const Sprite& sprite, int x) const;

};
