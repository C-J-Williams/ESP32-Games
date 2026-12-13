# ESP32 Games Machine – Documentation

This folder contains supporting documentation and guides for the ESP32 Games Machine project.

The aim is to provide useful information to anyone interested in building, customising or developing their own version of the Games Machine.

The guides cover hardware selection, creating game graphics and producing sound effects for use in the project.

## Documentation Guides

### Construction Guide
**[Construction.md](Construction.md)**

Step-by-step instructions for assembling the Games Machine PCB, with photos of every stage. It covers soldering the SMD parts, fitting the modules, mounting the screen, wiring the joystick and speaker, and connecting the battery.

### 1. Hardware
**[Hardware.md](Hardware.md)**

Information about the electronic components used in the Games Machine, including component descriptions, specifications and supplier references.

Covers the hardware required to assemble the project and provides guidance on sourcing suitable components.

### 2. Graphics
**[Graphics.md](Graphics.md)**

A guide to creating and preparing graphics for the Games Machine.

Covers the process of designing, resizing and converting images for use on the ESP32, including game sprites, backgrounds and other graphical elements.

### 3. Sounds
**[Sounds.md](Sounds.md)**

A guide to creating and preparing sound effects for the Games Machine.

Covers audio editing, converting sound files into suitable formats and incorporating sounds into the ESP32 firmware.

### 4. Partitions
**[Partitions.csv](partitions.csv)**

This is the partition map if you are using the 16MB ESP32. Simply place it in the folder with the firmware and in the Arduino IDE choose the Custom Partition option. If you are not using the 16MB ESP32 placing the file in your firmware folder will stop the IDE from compiling.

---

## Contributing

These documents are intended to make the project easier to understand, reproduce and customise.

As the project develops, additional guides and instructions may be added to help with further development and customisation.

If you are building your own Games Machine, these documents are a good place to start.
