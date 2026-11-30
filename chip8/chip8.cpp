#include "chip8.h"
#include <cctype>
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>


Chip8::Chip8(): I{0}, PC{0x200},sp{0}, delayTimer{0}, soundTimer{0} {
    for(int i = 0; i < 4096; i++){
        memory[i] = 0;
    };
    for(int i = 0; i < 16; i++){
        V[i] = 0;
        stack[i] = 0;
    };
    clearDisplay();
}

void Chip8::clearDisplay(){
    for(int x = 0; x < 64; x++){
        for(int y = 0; y < 32; y++){
            display[x][y] = false;
        }
    }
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
    std::cout << std::dec <<  "Cycle: " << cycles << "\n";
    std::cout << "Current instruction: 0x" << std::hex << std::uppercase << opcode << "\n";
    //decode
    switch(opcode & 0xF000){
    // 1st instruction: 0xANNN - wirtes NNN to I
    case 0xA000: {
        uint16_t NNN = opcode & 0x0FFF;
        I = NNN;
        std::cout << "Done: I = 0x" << std::hex << std::uppercase << I << "\n";
        break;
    }
    // 2nd instruction: 0x6XNN - writes NN to V[X]
    case 0x6000: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;
        V[X] = NN;
        std::cout << "Done: V[" << static_cast<int>(X) << "] = " << static_cast<int>(NN) << "\n";
        break;
    }
    // 3rd instruction: 0x7XNN - add NN to V[X]
    case 0x7000: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;
        uint8_t before = V[X];
        V[X] += NN;
        std::cout << "Done: V[" << static_cast<int>(X) << "] = 0x" << static_cast<int>(before) << " + 0x"
          << static_cast<int>(NN) << " -> 0x"
          << static_cast<int>(V[X]) << "\n";
        break;
    }
    // 4th instruction: 0x1NNN - writes NNN to PC
    case 0x1000: {
        uint16_t NNN = opcode & 0x0FFF;
        PC = NNN;
        std::cout << "Done: PC = 0x" << std::hex << std::uppercase << PC << "\n";
        break;
    }
    // 5th instruction: 0x00E0 - clears display
    case 0x0000: {
        if(opcode == 0x00E0){
            clearDisplay();
            std::cout << "Display cleared\n";
        }
        else{
            std::cout << "not implemented yet\n";
        }
        break;
    }
    // 6th instruction: 0xDXYN - draws display
    case 0xD000: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        uint8_t N = opcode & 0x000F;
        std::cout << "X: " << static_cast<int>(X) << "  |  Y: " << static_cast<int>(Y) <<
                    "  |  N: " << static_cast<int>(N) << "\n";

        uint8_t startingVX = V[X] % 64;
        uint8_t startingVY = V[Y] % 32;
        V[0xF] = 0;
        for(int row = 0; row < N; row++){
            uint8_t sprite = memory[I + row];
            for(int col = 0; col < 8; col++){
                if ((sprite & 0x80 >> col) != 0){
                    // std::cout << "#";
                    int x = startingVX + col;
                    int y = startingVY + row;
                    if(x >= 64 || y >= 32) break;
                    bool& pixel = display[x][y];
                    bool before = pixel;
                    pixel = !pixel;
                    if(before) V[0xF] = 1; // checing colision
                }
                else{
                    // std::cout << ".";
                }
            }
            // std::cout << "\n";
        }
        break;
    }
    default:
        std::cout << "instruction unknown\n";
        break;
    }
    std::cout << "\n";
}

void Chip8::drawDisplay(){
    for(int y = 0; y < 32; y++){
        for(int x = 0; x < 64; x++){
            if(display[x][y]){
                std::cout << "#";
            }
            else{
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }
};