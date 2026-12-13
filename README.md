# ESP32 Game Machine

A custom-built handheld game machine powered by an ESP32, designed and built from the ground up as a complete hardware and software project. This was designed with primary aged students to develop skills with coding, hardware development, design iteration and soldering.

The project combines a custom electronics design with a 320 × 240 colour TFT display, joystick and physical controls, audio output, and a custom 3D-printed enclosure. The goal was to make the machine as easy to assemble and as cheap to make as possible using mostly off the shelf components. The ESP32 provides enough processing power and memory to run colourful games with animated graphics, sprites, sound effects and responsive controls.

The machine is designed to be a flexible platform for developing and experimenting with different games. Graphics and other game assets can be stored directly in the ESP32's flash memory, allowing games to load their own backgrounds, sprites and animations without the need for an SD card.

This project was originally designed to work with a N16R2 it uses the custom partition map included in the Documentation folder, this however requires the module to be removed from the Development Board and be replaced. If you have a hot air station this is easily done. This project will work with a standard N4xx but will be limited in the number of games and sound effects that can be loaded. It is also very important that when using a N4xx you don't copy the partition.csv file into the firmware folder. If you do everything will compile and upload perfectly but the board will never boot.

The hardware has been designed specifically for the project while the software is structured so that new games and features can be added as the project develops.

### Requirements to Build
- ESP32 WR-32 Development Board
- ESP32-WROOM-32E Series Modules N16R2 `if wanted, needs to replace the N4XX module`
- 2.0 inch TFT screen SPI 240x320 ST7789
- MAX98357 Audio amplifier
- 23mm 8ohm 2w speaker
- PSP-1000 joystick
- 2 cell BMS
- Custom PCB
- Various components `see the BOM`
- Hook-up wire

### Building It
Full step-by-step assembly instructions with photos are in the **[Construction Guide](Documentation/Construction.md)**.


This is the final version of the code but it will continue to evolve as new games, hardware features and software capabilities are developed.
