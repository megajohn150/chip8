#include "chip8.h"
#include <cctype>
#include <cstdint>
#include <fstream>
#include <ios>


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
int cycles = 0;

void Chip8::Cycle(){
    cycles++;
    //fetch
    uint8_t firstByte = memory[PC];
    PC+=1;
    uint8_t secondByte = memory[PC];
    uint16_t opcode = (firstByte << 8) | secondByte;
    PC+=1;
    std::cout << "Cycle: " << cycles << "\n";
    std::cout << "Current instruction: 0x" << std::hex << std::uppercase << opcode << "\n";
    //decode
    switch(opcode & 0xF000){
    case 0xA000: {
        uint16_t NNN = opcode & 0x0FFF;
        I = NNN;
        std::cout << "Done: I = 0x" << std::hex << std::uppercase << I << "\n";
        break;
    }
    case 0x6000: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;
        V[X] = NN;
        std::cout << "Done: V[" << static_cast<int>(X) << "] = " << static_cast<int>(NN) << "\n";
        break;
    }
    default:
        std::cout << "instruction unknown\n";
        break;
    }
    std::cout << "\n";
}