#include <fstream>
#include <iostream>
#include <iterator>

#include "Cartucho.hpp"

// Lê a ROM no caminho indicado e retorna verdadeiro se a leitura for bem-sucedida.
bool Cartucho::carregarROM(const std::string &caminho) {

    rom.clear();

    // Leitura do arquivo
    std::ifstream arquivo(caminho, std::ios::binary);

    // Não conseguiu abrir o arquivo
    if(!arquivo.is_open()) {
        std::cout << "Não foi possível abrir o arquivo: " << caminho << "\n";
        return false;
    }

    // Guarda o arquivo no vetor ROM (memória do computador).
    rom.assign(std::istreambuf_iterator<char>(arquivo), std::istreambuf_iterator<char>());

    // Verifica se o tamanho é menor que 0x150 (tamanho do cabeçalho)
    if(arquivo.bad() || rom.size() < 0x150) {
        std::cout << "Erro ao ler ROM.\n";
        rom.clear();
        return false;
    }

    const uint8_t tipoCartucho = rom[0x147];
    const uint8_t tamanhoRom = rom[0x148];
    const uint8_t tamanhoRam = rom[0x149];

    //identifica se usa algum MBC, 0x00 é ROM only
    if(tipoCartucho != 0x00) {
        std::cerr << "Tipo do ROM nao suportado!!!\n";

        rom.clear();

        return false;
    }

    if(tamanhoRom != 0x00 || tamanhoRam != 0x00 || rom.size() != 0x8000) { 
        std::cerr << "Tamanho de ROM ou tamanho de RAM invalido!!!\n";

        rom.clear();

        return false;
    }

    if(!validarChecksum()) {
        std::cerr << "Checksum do cabecalho invalido!!!\n";
    }

    return true;

}

uint8_t Cartucho::lerByte(uint16_t endereco) const {

    if(endereco >= rom.size()) {
        return 0xFF;
    }

    return rom[endereco];
}


bool Cartucho::validarChecksum() const {

    uint8_t checksum = 0;

    for(uint16_t i = 0x0134; i <= 0x014C; i++) {
        checksum = checksum - rom[i] - 1;
    }

    return checksum == rom[0x014D];

}

