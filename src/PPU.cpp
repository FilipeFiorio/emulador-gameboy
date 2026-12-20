#include <algorithm>

#include "PPU.hpp"
#include "Memoria.hpp"

void PPU::reset() {

    framebuffer.fill(0);

    linhaJanela = 0;
    condicaoVerticalJanela = false;
    indicesBackground.fill(0);
    
    lcdc = 0x91;
    stat = 0;

    scy = 0;
    scx = 0;

    ly = 0;
    lyc = 0;

    bgp = 0xFC;
    obp0 = 0xFF;
    obp1 = 0xFF;

    wy = 0;
    wx = 0;

    modo = PPUMode::OAMScan;

    ciclosLinha = 0;
    framePronto = false;
    sinalSTAT = false;

    quantidadeSprites = 0;
    alturaSpritesLinha = 8;
    spritesLinha.fill(Sprite{});

    atualizarCondicaoVerticalJanela();
    atualizarSTAT();

}

bool PPU::lcdHabilitado() const {

    return (lcdc & 0x80) != 0;

}

PPUMode PPU::getModo() const {

    return modo;

}

bool PPU::isFramePronto() const {

    return framePronto;

}

void PPU::consumirFrame() {

    framePronto = false;

}

void PPU::solicitarInterrupcao(uint8_t mascara) {

    uint8_t flags = memoria->lerByte(0xFF0F, OrigemAcesso::Interno);

    flags |= mascara;

    memoria->escreverByte(0xFF0F, flags, OrigemAcesso::Interno);

}

void PPU::atualizarSTAT() {

    bool coincidencia = ly == lyc;

    bool novoSinal = lcdHabilitado() && (
        (modo == PPUMode::HBlank && (stat & 0x08)) ||
        (modo == PPUMode::VBlank && (stat & 0x10)) ||
        (modo == PPUMode::OAMScan && (stat & 0x20)) ||
        (coincidencia && (stat & 0x40))
    );

    if(novoSinal && !sinalSTAT) {
        solicitarInterrupcao(0x02);
    }

    sinalSTAT = novoSinal;

}

void PPU::alterarModo(PPUMode novoModo) {

    modo = novoModo;

    atualizarSTAT();

}

void PPU::finalizarLinha() {

    ciclosLinha = 0;

    ly++;

    if (ly == LINHAS_VISIVEIS) {
        modo = PPUMode::VBlank;
        framePronto = true;
        solicitarInterrupcao(0x01);
    } else if (ly == TOTAL_LINHAS) {
        ly = 0;
        modo = PPUMode::OAMScan;
        linhaJanela = 0;
        condicaoVerticalJanela = false;

    } else if (ly < LINHAS_VISIVEIS) {
        modo = PPUMode::OAMScan;
    }

    if (ly < LINHAS_VISIVEIS) {
        atualizarCondicaoVerticalJanela();
    }

    atualizarSTAT();

}

void PPU::step(int ciclos) {

    if(!lcdHabilitado()) {
        return;
    }

    for(int i = 0; i < ciclos; i++) {
        ciclosLinha++;

        if(ciclosLinha == CICLOS_LINHA) {
            finalizarLinha();
            continue;
        }

        if(ly >= LINHAS_VISIVEIS) {
            continue;
        }

        if(ciclosLinha == FIM_OAM) {
            selecionarSprites();
            alterarModo(PPUMode::Drawing);
        } else if(ciclosLinha == FIM_DRAWING) {
            renderizarLinha();
            alterarModo(PPUMode::HBlank);
        }
    }

}

uint8_t PPU::lerByte(uint16_t endereco) const {

    switch (endereco) {

        case 0xFF40:
            return lcdc;

        case 0xFF41:
            return 0x80 | (stat & 0x78) | (ly == lyc ? 0x04 : 0x00) | static_cast<uint8_t>(modo);

        case 0xFF42:
            return scy;

        case 0xFF43:
            return scx;

        case 0xFF44:
            return ly;

        case 0xFF45:
            return lyc;

        case 0xFF47:
            return bgp;

        case 0xFF48:
            return obp0;

        case 0xFF49:
            return obp1;

        case 0xFF4A:
            return wy;

        case 0xFF4B:
            return wx;

        default:
            return 0xFF;

    }

}

void PPU::escreverByte(uint16_t endereco, uint8_t valor) {

    switch (endereco) {

        case 0xFF40: {

            bool estavaHabilitado = lcdHabilitado();

            lcdc = valor;

            bool estaHabilitado = lcdHabilitado();

            if (estavaHabilitado && !estaHabilitado) {
                ly = 0;
                ciclosLinha = 0;
                modo = PPUMode::HBlank;
                framePronto = false;
                framebuffer.fill(0);
                indicesBackground.fill(0);
                linhaJanela = 0;
                condicaoVerticalJanela = false;
            } else if (!estavaHabilitado && estaHabilitado) {
                ly = 0;
                ciclosLinha = 0;
                modo = PPUMode::OAMScan;
                linhaJanela = 0;
                condicaoVerticalJanela = false;
                atualizarCondicaoVerticalJanela();

            }

            atualizarSTAT();

            break;

        }

        case 0xFF41:
            stat = valor & 0x78;
            atualizarSTAT();
            break;

        case 0xFF42:
            scy = valor;
            break;

        case 0xFF43:
            scx = valor;
            break;

        case 0xFF44:
            break;

        case 0xFF45:
            lyc = valor;
            atualizarSTAT();
            break;

        case 0xFF47:
            bgp = valor;
            break;

        case 0xFF48:
            obp0 = valor;
            break;

        case 0xFF49:
            obp1 = valor;
            break;

        case 0xFF4A:
            wy = valor;
            break;

        case 0xFF4B:
            wx = valor;
            break;

    }

}

const PPU::Framebuffer& PPU::getFramebuffer() const {
    return framebuffer;
}

uint8_t PPU::lerPixelTile(uint16_t enderecoTile, uint8_t x, uint8_t y) const {

    uint16_t enderecoLinha = enderecoTile + y * 2;

    uint8_t byteBaixo = memoria->lerByte(enderecoLinha, OrigemAcesso::PPU);
    uint8_t byteAlto = memoria->lerByte(enderecoLinha + 1, OrigemAcesso::PPU);
    uint8_t bit = 7 - x;

    uint8_t corBaixa = (byteBaixo >> bit) & 0x01;
    uint8_t corAlta = (byteAlto >> bit) & 0x01;

    return (corAlta << 1) | corBaixa;

}

uint8_t PPU::aplicarPaleta(uint8_t indiceCor, uint8_t paleta) const {

    return (paleta >> (indiceCor * 2)) & 0x03;

}

uint16_t PPU::obterEnderecoTile(uint8_t indiceTile) const {

    if(lcdc & 0x10) {
        return 0x8000 + indiceTile * 16;
    }

    int8_t indiceSigned = static_cast<int8_t>(indiceTile);

    return 0x9000 + indiceSigned * 16;

}

void PPU::renderizarBackground() {

    if (ly >= ALTURA) {
        return;
    }

    bool backgroundHabilitado = (lcdc & 0x01) != 0;

    uint16_t mapaBase = (lcdc & 0x08) ? 0x9C00 : 0x9800;

    uint8_t backgroundY = static_cast<uint8_t>(ly + scy);
    uint8_t tileY = backgroundY / 8;
    uint8_t pixelY = backgroundY % 8;

    for (int x = 0; x < LARGURA; x++) {
        int indiceFramebuffer = ly * LARGURA + x;

        if (!backgroundHabilitado) {
            indicesBackground[x] = 0;
            framebuffer[indiceFramebuffer] = 0;
            continue;
        }

        uint8_t backgroundX = static_cast<uint8_t>(x + scx);
        uint8_t tileX = backgroundX / 8;
        uint8_t pixelX = backgroundX % 8;

        uint16_t enderecoMapa = mapaBase + tileY * 32 + tileX;

        uint8_t indiceTile = memoria->lerByte(enderecoMapa, OrigemAcesso::PPU);

        uint16_t enderecoTile = obterEnderecoTile(indiceTile);

        uint8_t indiceCor = lerPixelTile(enderecoTile, pixelX, pixelY);
        indicesBackground[x] = indiceCor;
        uint8_t tonalidade = aplicarPaleta(indiceCor, bgp);

        framebuffer[indiceFramebuffer] = tonalidade;
    }

}

void PPU::renderizarLinha() {

    if(!lcdHabilitado() || ly >= ALTURA) {
        return;
    }

    renderizarBackground();
    renderizarJanela();
    renderizarSprites();

}

void PPU::atualizarCondicaoVerticalJanela() {

    if(lcdHabilitado() && ly < ALTURA && ly == wy) {
        condicaoVerticalJanela = true;
    }

}

void PPU::renderizarJanela() {

    if (ly >= ALTURA) {
        return;
    }

    if (!lcdHabilitado()) {
        return;
    }

    if (!(lcdc & 0x01)) {
        return;
    }

    if (!(lcdc & 0x20)) {
        return;
    }

    if (!condicaoVerticalJanela) {
        return;
    }

    int inicioX = static_cast<int>(wx) - 7;

    if (inicioX >= LARGURA) {
        return;
    }

    uint16_t mapaBase = (lcdc & 0x40) ? 0x9C00 : 0x9800;

    uint8_t windowY = linhaJanela;
    uint8_t tileY = windowY / 8;
    uint8_t pixelY = windowY % 8;

    int primeiroPixel = inicioX < 0 ? 0 : inicioX;

    for (int x = primeiroPixel; x < LARGURA; x++) {

        uint8_t windowX = static_cast<uint8_t>(x - inicioX);
        uint8_t tileX = windowX / 8;
        uint8_t pixelX = windowX % 8;

        uint16_t enderecoMapa = mapaBase + tileY * 32 + tileX;

        uint8_t indiceTile = memoria->lerByte(enderecoMapa, OrigemAcesso::PPU);

        uint16_t enderecoTile = obterEnderecoTile(indiceTile);

        uint8_t indiceCor = lerPixelTile(enderecoTile, pixelX, pixelY);

        indicesBackground[x] = indiceCor;

        uint8_t tonalidade = aplicarPaleta(indiceCor, bgp);

        framebuffer[ly * LARGURA + x] = tonalidade;

    }

    linhaJanela++;

}

int PPU::obterAlturaSprite() const {

    return (lcdc & 0x04) ? 16 : 8;

}

void PPU::selecionarSprites() {

    quantidadeSprites = 0;
    alturaSpritesLinha = obterAlturaSprite();

    if (ly >= ALTURA) {
        return;
    }

    for (int i = 0; i < TOTAL_SPRITES; i++) {

        if (quantidadeSprites >= MAX_SPRITES_LINHA) {
            break;
        }

        uint16_t endereco = BASE_OAM + i * 4;

        uint8_t y = memoria->lerByte(endereco, OrigemAcesso::PPU);

        int spriteY = static_cast<int>(y) - 16;

        if (ly < spriteY || ly >= spriteY + alturaSpritesLinha) {
            continue;
        }

        Sprite sprite{};

        sprite.y = y;
        sprite.x = memoria->lerByte(endereco + 1, OrigemAcesso::PPU);

        sprite.tile = memoria->lerByte(endereco + 2, OrigemAcesso::PPU);

        sprite.flags = memoria->lerByte(endereco + 3, OrigemAcesso::PPU);

        sprite.indiceOAM = static_cast<uint8_t>(i);

        spritesLinha[quantidadeSprites++] = sprite;

    }

    std::sort(
        spritesLinha.begin(),
        spritesLinha.begin() + quantidadeSprites,

        [](const Sprite& a, const Sprite& b) {

            if (a.x != b.x) {

                return a.x < b.x;

            }

            return a.indiceOAM < b.indiceOAM;

        }
    );

}

uint8_t PPU::lerPixelSprite(const Sprite& sprite, int x) const {

    int altura = alturaSpritesLinha;

    int spriteX = static_cast<int>(sprite.x) - 8;
    int spriteY = static_cast<int>(sprite.y) - 16;

    int pixelX = x - spriteX;
    int pixelY = static_cast<int>(ly) - spriteY;

    if (pixelX < 0 || pixelX >= 8 || pixelY < 0 || pixelY >= altura) {
        return 0;
    }

    if (sprite.flags & 0x20) {
        pixelX = 7 - pixelX;
    }

    if (sprite.flags & 0x40) {
        pixelY = altura - 1 - pixelY;
    }

    uint8_t indiceTile = sprite.tile;

    if (altura == 16) { 
        indiceTile &= 0xFE;
        indiceTile += pixelY / 8;
        pixelY %= 8;
    }

    uint16_t enderecoTile = 0x8000 + indiceTile * 16;

    return lerPixelTile(enderecoTile,static_cast<uint8_t>(pixelX), static_cast<uint8_t>(pixelY));

}

void PPU::renderizarSprites() {

    if (ly >= ALTURA) {
        return;
    }

    if (!(lcdc & 0x02)) {
        return;
    }

    for (int x = 0; x < LARGURA; x++) {

        for (int i = 0; i < quantidadeSprites; i++) {

            const Sprite &sprite = spritesLinha[i];

            uint8_t indiceCor = lerPixelSprite(sprite, x);

            if (indiceCor == 0) {
                continue;
            }

            bool atrasBackground = (sprite.flags & 0x80) != 0;

            if (atrasBackground && indicesBackground[x] != 0) {
                break;
            }

            uint8_t paleta = (sprite.flags & 0x10) ? obp1 : obp0;
            uint8_t tonalidade = aplicarPaleta(indiceCor, paleta);

            framebuffer[ly * LARGURA + x] = tonalidade;

            break;

        }

    }

}
