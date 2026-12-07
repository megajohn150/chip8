#include "chip8.h"
#include <cctype>
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <cstdlib>

Chip8::Chip8(): I{0}, PC{0x200},sp{0}, delayTimer{0}, soundTimer{0} {
    for(int i = 0; i < 4096; i++){
        memory[i] = 0;
    };
    for(int i = 0; i < 16; i++){
        V[i] = 0;
        stack[i] = 0;
    };
    clearDisplay();
    cycles = 0;
}

void Chip8::clearDisplay(){
    for(int x = 0; x < 64; x++){
        for(int y = 0; y < 32; y++){
            display[x][y] = false;
        }
    }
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
    uint8_t X = (opcode & 0x0F00) >> 8;
    uint8_t Y = (opcode & 0x00F0) >> 4;
    uint8_t N = opcode & 0x000F;
    uint8_t NN = opcode & 0x00FF;
    uint16_t NNN = opcode & 0x0FFF;
    switch(opcode & 0xF000){
    // 1st instruction: 0xANNN - wirtes NNN to I
    case 0xA000: {
        I = NNN;
        std::cout << "Done: I = 0x" << std::hex << std::uppercase << I << "\n";
        break;
    }
    // 2nd instruction: 0x6XNN - writes NN to V[X]
    case 0x6000: {
        V[X] = NN;
        std::cout << "Done: V[" << static_cast<int>(X) << "] = " << static_cast<int>(NN) << "\n";
        break;
    }
    // 3rd instruction: 0x7XNN - add NN to V[X]
    case 0x7000: {
        uint8_t before = V[X];
        V[X] += NN;
        std::cout << "Done: V[" << static_cast<int>(X) << "] = 0x" << static_cast<int>(before) << " + 0x"
          << static_cast<int>(NN) << " -> 0x"
          << static_cast<int>(V[X]) << "\n";
        break;
    }
    // 4th instruction: 0x1NNN - writes NNN to PC
    case 0x1000: {
        PC = NNN;
        std::cout << "Done: PC = 0x" << std::hex << std::uppercase << PC << "\n";
        break;
    }
    // 5th & 8th inscrution
    case 0x0000: {
        if(opcode == 0x00E0){ // 5th instruction: 0x00E0 - clears display
            clearDisplay();
            std::cout << "Display cleared\n";
        }
        else if(opcode == 0x00EE){ // 8th instruction: 0x00EE - returns stack[sp] to PC
            sp--;
            PC = stack[sp];
        }
        else{
            std::cout << "instruction unknown\n";
        }
        break;
    }
    // 6th instruction: 0xDXYN - draws display
    case 0xD000: {
        std::cout << "X: " << static_cast<int>(X) << "  |  Y: " << static_cast<int>(Y) <<
                    "  |  N: " << static_cast<int>(N) << "\n";
        uint8_t startingVX = V[X] % 64;
        uint8_t startingVY = V[Y] % 32;
        V[0xF] = 0;
        for(int row = 0; row < N; row++){
            uint8_t sprite = memory[I + row];
            for(int col = 0; col < 8; col++){
                if ((sprite & (0x80 >> col)) != 0){
                    int x = startingVX + col;
                    int y = startingVY + row;
                    if(x >= 64 || y >= 32) break;
                    bool& pixel = display[x][y];
                    bool before = pixel;
                    pixel = !pixel;
                    if(before) V[0xF] = 1; // checking collision
                }
            }
        }
        drawDisplay();
        break;
    }
    // 7th instruction: 0x2NNN - pushes current PC to stack, PC = NNN
    case 0x2000: {
        stack[sp] = PC;
        sp++;
        PC = NNN;
        break;
    }
    // 9th instruction: 0x3XNN - skip next inscrution if V[X] == NN
    case 0x3000: {
        if(V[X] == NN) PC+=2;
        break;
    }
    // 10th instruction: 0x4XNN - skip next inscrution if V[X] != NN
    case 0x4000: {
        if(V[X] != NN) PC+=2;
        break;
    }
    // 11th instruction: 0x5XY0 - skip next inscrution if V[X] == V[Y];
    case 0x5000: {
        if(V[X] == V[Y]) PC+=2;
        break;
    }
    // 12th instruction: 0x9XY0 - skip next inscrution if V[X] != V[Y];
    case 0x9000: {
        if(V[X] != V[Y]) PC+=2;
        break;
    }
    // 13th instruction: 0x8XY_ family
    case 0x8000: {
        switch(N){
        case 0: {
            V[X] = V[Y];
            break;
        }
        case 1: { // OR
            V[X] |= V[Y];
            break;
        }
        case 2: { // AND
            V[X] &= V[Y];
            break;
        }
        case 3: { // XOR
            V[X] ^= V[Y];
            break;
        }
        case 4: { // overflow flag while adding
            uint16_t sum = V[X] + V[Y];
            V[X] = sum;
            V[0xF] = (V[X] < sum) ? 1 : 0;
            break;
        }
        case 5: { // overflow flag while subscracting 
            bool borrow = V[X] < V[Y];
            V[X] -= V[Y];
            V[0xF] = (!borrow) ? 1 : 0;
            break;
        }
        case 6: { // move 1 from the right side
            uint8_t leftover = ((V[X]) & 0b00000001);
            V[X] = V[X] >> 1;
            V[0xF] = leftover;
            break;
        }
        case 7: { // overflow flag while flipped subscracting 
            bool borrow = V[X] > V[Y];
            V[X] = V[Y] - V[X];
            V[0xF] = (!borrow) ? 1 : 0;
            break;
        }
        case 0xE: { // move 1 from the left side
            uint8_t leftover = (((V[X]) & 0b10000000) >> 7);
            V[X] = V[X] << 1;
            V[0xF] = leftover;
            break;
        }
        default: {
            std::cout << "instruction unknown\n";
            break;
        }
        }
        break;
    }
    // 14th instruction: 0xFX__ family
    case 0xF000: {
        switch(NN){
        case 0x1E: { // add V[X] to I
            I += V[X];
            std::cout << static_cast<int>(V[X]) << " added to I\n";
            break;
        }
        case 0x55: { // copy V[i] to memory[I + i] while 'i' is 0-X
            for(int i = 0; i <= X; i++){
                memory[I + i] = V[i];
            }
            std::cout << "Stored V0-V" << static_cast<int>(X) << " in memory\n";
            break;
        }
        case 0x65: { // copy memory[I + i] to V[i] while 'i' is 0-X
            for(int i = 0; i <= X; i++){
                V[i] = memory[I + i];
            }
            std::cout << "Loaded V0-V" << static_cast<int>(X) << " from memory\n";
            break;
        }
        case 0x33: { // BCD: V[X] digits (hundreds, tens, ones) to memory[I], [I+1], [I+2]
            memory[I] = V[X] / 100; // hundreds
            memory[I + 1] = (V[X] % 100) / 10; // tens
            memory[I + 2] = V[X] % 10; // ones
            std::cout << "Stored digits of " << static_cast<int>(V[X]) << " at memory[I..I+2]\n";
            break;
        }
        default: {
            std::cout << "instruction unknown\n";
            break;
        }
        }
        break;
    }
    case 0xC000: { // CXNN: V[X] = random number masked with NN
        V[X] = rand() & NN;
        std::cout << "V" << static_cast<int>(X) << " set to random value masked with " << static_cast<int>(NN) << "\n";
        break;
    }
    default:
        std::cout << "instruction unknown\n";
        break;
    }
    std::cout << "\n";
}