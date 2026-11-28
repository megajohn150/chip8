# CHIP-8

My CHIP-8 emulator written in C++. I'm building it to understand how a CPU works.

## What works

- `Chip8` class: 4 KB of memory, V0-VF registers, I, PC, stack, timers
- loading a ROM from a file at address `0x200`

No instructions or drawing yet. For now the program only loads the IBM logo ROM and prints whether it worked.

## Build

Requires CMake and a C++17 compiler.

```bash
cmake -S chip8 -B build
make -C build
./build/chip8
```

## Roadmap

- [ ] instructions needed for the IBM logo and drawing in the terminal
- [ ] remaining instructions
- [ ] timers and keyboard
- [ ] debugger

## Credits

- Tobias V. Langhoff, [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- `2-ibm-logo.ch8` comes from [chip8-test-suite](https://github.com/Timendus/chip8-test-suite) by Timendus
