#include <iostream>
#include "chip8.h"

using namespace std;

int main()
{
    string name = "2-ibm-logo.ch8";

    string prefixes[4] = {"", "../", "../../", "../../../"};

    Chip8 chip;
    for(int i = 0; i < 4; i++){
        if(chip.LoadROM(prefixes[i] + name)){
            cout << "Loaded ROM successfully\n";
            return 0;
        }
    }

    cout << "Error loading ROM\n";
    return 1;
}
