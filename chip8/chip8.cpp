#include "chip8.h"
#include <cstdint>
#include <fstream>


Chip8::Chip8(): I{0}, PC{0x200},sp{0}, delayTimer{0}, soundTimer{0} {
    for(int i = 0; i < 4096; i++){
        memory[i] = 0;
    };
    for(int i = 0; i < 16; i++){
        V[i] = 0;
        stack[i] = 0;
    };
}

bool Chip8::LoadROM(const std::string& s) {
    std::ifstream file(s, std::ios::binary);
    if (!file) {
        return false;
    }
    uint16_t position = 0x200;
    char byte;
    while (file.get(byte)) {
        if(position > 0xFFF){
            return false;
        }
        memory[position] = byte;
        position++;
    }
    return true;
}

void Chip8::Cycle(){
    uint8_t firstByte = memory[PC];
    PC+=1;
    uint8_t secondByte = memory[PC];
    uint16_t merged = (firstByte << 8) | secondByte;
    PC+=1;
    std::cout << "0x " << std::hex << merged << "\n";
}