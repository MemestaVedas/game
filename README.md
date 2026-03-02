# Hollow Knight PvP Clone

A 2D action-combat game inspired by Hollow Knight, featuring PvP mechanics and AI opponents.

## ⚔️ Game Features
- **Fast-paced Combat:** Slashing, parrying, and spell-casting.
- **AI Opponents:** Challenging AI players to practice against.
- **Fluid Movement:** Precise jumping, dashing, and wall-sliding.
- **Modern Tech:** Built with C++ and SFML 2.6.1.

---

## 🚀 Getting Started

### 📋 Prerequisites
To build and run this game, you'll need:
1. **C++ Compiler:** MinGW-w64 (preferred) or Visual Studio 2022.
2. **CMake:** Version 3.10 or higher.
3. **SFML 2.6.1:** The library used for graphics, audio, and input.

### 🛠️ Setup Instructions
1. **Download SFML:**
   - Go to [SFML Downloads](https://www.sfml-dev.org/download/sfml/2.6.1/).
   - Download the **64-bit** version for your compiler (GCC for MinGW, or Visual C++ for VS).
   - Extract it to: `lib/SFML-2.6.1/` inside the project folder.

2. **Run Setup:**
   - Double-click `setup.bat`. This script checks for SFML and prepares the build system.

### 🏗️ Building the Game
1. **Run Build Script:**
   - Double-click `build.bat`.
   - This will create a `build/` folder and compile the game into an executable.

---

## 🎮 How to Play
Once built, run the game from `build/HollowKnightPvP.exe` (or `build/Release/HollowKnightPvP.exe`).

### Default Controls:
| Action | Key |
| :--- | :--- |
| **Move** | Arrow Keys / WASD |
| **Jump** | Space |
| **Attack** | X / J |
| **Dash** | Z / K |
| **Spell** | C / L |
| **Heal** | V / H |

---

## 📂 Project Structure
- `src/`: Core logic and implementation.
- `include/`: Header files and class definitions.
- `assets/`: Textures, sounds, and fonts.
- `lib/`: External dependencies (SFML).
- `build.bat` & `setup.bat`: Windows automation scripts.

---

## 🌿 Git for Beginners
If you are new to Git, here are the most important commands:

- **Check Status:** `git status` (See what's changed)
- **Save Changes:** 
  1. `git add .` (Prepare all changes)
  2. `git commit -m "Your message"` (Save the changes)
- **View History:** `git log --oneline`

---

*Enjoy the duel!* 🦋
