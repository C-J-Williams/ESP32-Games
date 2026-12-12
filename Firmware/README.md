# Firmware

This folder contains the Arduino firmware for the ESP32 Games Machine.

## Upload Instructions

Before uploading the firmware, ensure the following settings are configured in the Arduino IDE:

- **Board:** ESP32 Dev Module
- **Partition Scheme:** No FS 4MB (2MB APP x2)
- **Erase All Flash Before Sketch Upload:** Enabled (Yes)

**Important:** The partition scheme is configured for the ESP32 board using the 4MB flash chip. Selecting a different partition scheme may cause upload issues or prevent the firmware from operating correctly. This is also only relevant if you purchased the exact chip from the Hardware readme. Otherwise make the changes necessary for your board.

## Asset Credits & Acknowledgements

The following assets have been used in this project. Credit and thanks go to their respective creators.

### Winning Cup Asset
- **Source:** Pixel Adventure
- **Creator:** Pixel Frog
- **Website:** https://pixelfrog-assets.itch.io/pixel-adventure-1

### Platformer Assets & Sounds
- **Source:** Brackeys Platformer Bundle
- **Website:** https://brackeysgames.itch.io/brackeys-platformer-bundle

Assets used:
- Coin sound
- Explosion sound
- Hurt sound
- Jump sound
- Power-up sound
- Platformer tiles:
  - Dirt
  - Grass
  - Coloured bottles (various colours)
  - Platforms
  - Lava
  - Water
  - Slime
  - Coloured monsters (various colours)

### Fart Sound
- **Creator:** Blackstar
- **Source:** https://www.myinstants.com/en/instant/fart/

### Brass1 (Sad Sound)
- **Creator:** jeageroni
- **Source:** https://jeageroni.itch.io/free-action-platformer-sound-effects

### Pong Assets
- **Source:** pixel-carvel
- **Asset:** Pong ball
- **Website:** https://pixel-carvel.itch.io/pixel-pong-assets

### Snake Assets
- **Created by:** Cameron Williams
- **Generated using:** Microsoft Copilot AI
- **Date:** 17/08/2026

Assets created:
- Snake body
- Fruit
- Brick
- Barrier
- Title bar

### Main Title Screen & Game Titles
- **Created by:** Aayush Shah
- **Generated using:** Adobe Express AI
- **Date:** 02/09/2026

Assets created:
- Main Title Screen
- Naughts and Crosses Title
- Ping Pong Title

---

Thank you to all the creators whose assets have helped make this project possible.
