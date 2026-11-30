#ifndef CHIP8_H
#define CHIP8_H
#include <string>
#include <cstdint>
#include <iostream>

class Chip8 {
private:
    uint16_t I;
    uint8_t memory[4096];

    uint8_t V[16];
    uint16_t PC;

    uint16_t stack[16];
    uint8_t sp;

    uint8_t delayTimer;
    uint8_t soundTimer;
    
    int cycles;
    //display
    bool display[64][32];

public:
    Chip8();
    void clearDisplay();
    void drawDisplay();
    void Cycle();
    bool LoadROM(const std::string& s);
};


#endif