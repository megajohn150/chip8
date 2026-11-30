#include <iostream>
#include "chip8.h"

using namespace std;

int main()
{
    string name = "2-ibm-logo.ch8";

    string prefixes[4] = {"", "../", "../../", "../../../"};

    Chip8 chip;
    bool loaded = false;
    for(int i = 0; i < 4; i++){
        loaded = chip.LoadROM(prefixes[i] + name);
        if(loaded) break;
    }
    if(!loaded){
        cout << "Error loading ROM\n";
        return 1;
    }

    cout << "Loaded ROM successfully\n\n";

    for (int i = 0; i < 25; i++){
        chip.Cycle();
    }
    std::cout << "\n\n\n";
    chip.drawDisplay();

    return 0;
}
