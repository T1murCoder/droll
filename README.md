# droll

**droll** is a modular, command-line interface (CLI) dice roller designed for Dungeons & Dragons 5th Edition and other tabletop RPGs. 

## Description

This project allows you to quickly roll dice directly from your terminal without distractions. It supports standard dice notation, advantage/disadvantage mechanics, and provides formatted output.

## Features

### Implemented
- **Standard Dice Notation:** Support for parsing and rolling complex formulas (e.g., `2d6 + 4`, `1d20 - 1`, `3d8`).
- **Advantage and Disadvantage:** Support for Advantage (`-adv`) and Disadvantage (`-dis`) rolls (rolls 2d20 and drops the lowest/highest).
- **Default roll:** Running the command without arguments automatically performs a standard 1d20 roll.
- **Visual Feedback:** Simple text-based animation during the roll and colored output for critical successes (Natural 20) and failures (Natural 1).

### Planned
- **Character Stats Generation:** Generate ability scores using the standard D&D 5e method (roll 4d6, drop the lowest, repeat 6 times).
- **Presets (Macros):** A system to save frequently used formulas under unique aliases (e.g., saving `8d6` as `fireball`).
- **History & Logging:** Saving roll results to a local file (`config.json` / logs).
- **Configuration:** Ability to disable animations or change color themes via config files.

## Usage

Run the executable from your terminal `./droll`.

### Basic Roll (1d20)
Rolls a single twenty-sided die.
```bash
./droll
```

### Custom Formula
Rolls based on the provided notation.
```bash
./droll 2d6
./droll 1d8 + 3
./droll 4d4 - 1
```

### Advantage & Disadvantage
Applies D&D 5e mechanics (rolls 2d20 and keeps the highest/lowest).
```bash
./droll -adv
./droll --advantage
./droll -dis
./droll --disadvantage
```

### Disable Animation
Skips the rolling effect for instant results.
```bash
./droll 1d20 --no-anim
```

### Help
Displays the help menu with available commands.
```bash
./droll help
```

## Requirements

- **C++ Compiler:** GCC, Clang, or MSVC supporting C++17 or higher.
- **CMake:** Version 3.15 or higher.
- **Build System:** Make, Ninja, or Visual Studio.

## Build Instructions

1. **Clone the repository:**
   ```bash
   git clone <repository_url>
   cd droll
   ```

2. **Create a build directory:**
   ```bash
   mkdir build
   cd build
   ```

3. **Configure the project with CMake:**
   ```bash
   cmake ..
   ```

4. **Build the executable:**
   ```bash
   cmake --build .
   ```

5. **Run:**
    ```bash
    ./droll
    ```