# 🎮 Snow Bros - Console Edition

A classic arcade-style platformer game built entirely in C++ using Windows Console API. Defeat enemies by freezing them with snowballs across multiple challenging levels!

![Game Version](https://img.shields.io/badge/version-1.0.0-blue.svg)
![C++](https://img.shields.io/badge/C%2B%2B-11-brightgreen.svg)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)
![License](https://img.shields.io/badge/license-MIT-orange.svg)

## 📋 Table of Contents
- [Features](#-features)
- [Screenshots](#-screenshots)
- [Prerequisites](#-prerequisites)
- [Installation](#-installation)
- [How to Play](#-how-to-play)
- [Game Mechanics](#-game-mechanics)
- [Controls](#-controls)
- [Level Design](#-level-design)
- [Technical Details](#-technical-details)
- [Project Structure](#-project-structure)
- [Contributing](#-contributing)
- [Known Issues](#-known-issues)
- [Future Enhancements](#-future-enhancements)
- [License](#-license)
- [Acknowledgments](#-acknowledgments)

## ✨ Features

- 🎯 **3 Unique Levels** - Progressive difficulty with challenging platforming
- 👾 **Smart Enemy AI** - Enemies patrol, jump, and adapt to difficulty
- 🧊 **Freeze Mechanics** - Hit enemies 3 times to defeat them
- 👑 **Epic Boss Battle** - Face the ultimate challenge in Level 3
- 🎨 **Colorful ASCII Graphics** - Vibrant console-based visuals
- 🎮 **Smooth Physics** - Realistic gravity and collision detection
- 📊 **Score System** - Track your performance and compete for high scores
- ⏸️ **Pause Functionality** - Take a break anytime with ESC key
- 🎵 **Multiple Enemy Types** - Each with unique visual designs
- 🏆 **Progressive Difficulty** - Enemies get faster each level

## 📸 Screenshots

## Main Menu

![main menu](https://github.com/user-attachments/assets/df43c342-a532-4e72-a6ef-a034e4bfdc70)

## Instructions Page

![instructions](https://github.com/user-attachments/assets/4afe518b-59c3-42c4-937b-d61532bfa78f)


## Map

![map](https://github.com/user-attachments/assets/3ab21b64-f511-402a-8b44-c032e1743a7f)

## Next Level

![next-level](https://github.com/user-attachments/assets/37c70e50-7301-4287-8cff-ab824bf17fd1)

## Winning screen

![Winning-screen](https://github.com/user-attachments/assets/1cd8c1d9-8f1f-4ae8-a09b-8c74453d373d)


## Game Over screen

![Game-over](https://github.com/user-attachments/assets/477a7f43-7ec0-4725-a7e5-dd6cc6399a34)


## 🔧 Prerequisites

- **Operating System:** Windows (7, 8, 10, 11)
- **Compiler:** Any C++ compiler supporting C++11 or later
  - MinGW (g++)
  - Microsoft Visual C++
  - Code::Blocks with GCC
- **Console:** Windows Command Prompt or Windows Terminal
- **Libraries:** Standard C++ libraries + Windows API

## 📥 Installation

### Method 1: Clone Repository
```bash
# Clone the repository
git clone https://github.com/anas081/snow-bros-console.git

# Navigate to project directory
cd snow-bros-console

# Compile the game
g++ snow_bros.cpp -o snow_bros.exe

# Run the game
snow_bros.exe
```

### Method 2: Download Release

1. Go to the [Releases](https://github.com/anas081/snow-bros-console/releases) page
2. Download the latest `snow_bros.exe`
3. Double-click to run

### Method 3: Manual Compilation

**Using MinGW/g++:**
```bash
g++ -std=c++11 snow_bros.cpp -o snow_bros.exe
```

**Using MSVC (Visual Studio):**
```bash
cl /EHsc snow_bros.cpp
```

**Using Code::Blocks:**
1. Create new project
2. Add `snow_bros.cpp` to project
3. Build & Run (F9)

## 🎮 How to Play

### Game Objective
Defeat all enemies in each level by freezing them with snowballs. Complete all 3 levels and defeat the final boss to win!

### Starting the Game
1. Run `snow_bros.exe`
2. Select `1` from the main menu to start
3. Use arrow keys and space to play
4. Press `ESC` to pause anytime

### Gameplay Tips
- 💡 **Hit enemies 3 times** to defeat them completely
- 💡 **Jump through platforms** by pressing up while under them
- 💡 **Avoid enemy contact** - you only have 3 lives!
- 💡 **Boss requires 25 hits** - be patient and strategic
- 💡 **Enemies get faster** each level - adapt your strategy

## 🎯 Game Mechanics

### Freeze System
```
Enemy Hit 1: Enemy shows first freeze marker
Enemy Hit 2: Enemy becomes more frozen
Enemy Hit 3: Enemy is defeated (+100 points)
```

### Lives System
- Start with **3 lives**
- Lose 1 life when touching enemies
- Lose 1 life when falling off map
- Game Over when lives = 0

### Scoring
| Action | Points |
|--------|--------|
| Hit enemy (not defeated) | +20 |
| Defeat enemy (3rd hit) | +100 |
| Hit boss | +10 |

## 🕹️ Controls

| Key | Action |
|-----|--------|
| `←` | Move Left |
| `→` | Move Right |
| `↑` | Jump |
| `SPACE` | Shoot Snowball |
| `ESC` | Pause/Resume |
| `Q` | Quit to Menu |

**Menu Controls:**
- Type `1`, `2`, or `3` and press Enter
- Type `Y` to continue after game over/win

## 🗺️ Level Design

### Level 1: Beginner Arena
- **Enemies:** 3 Normal Enemies
- **Layout:** Wide platforms for easy navigation
- **Difficulty:** Easy
- **Strategy:** Learn basic mechanics

### Level 2: Intermediate Challenge
- **Enemies:** 5 Normal Enemies
- **Layout:** Multi-level complex platforms
- **Difficulty:** Medium
- **Strategy:** Use platforms for tactical advantage

### Level 3: Boss Battle
- **Enemy:** 1 Boss (25 HP)
- **Layout:** Open arena with side platforms
- **Difficulty:** Hard
- **Strategy:** Boss chases you - keep moving!

## 🔬 Technical Details

### Technologies Used
```cpp
#include <iostream>    // Input/Output
#include <windows.h>   // Console API & Graphics
#include <conio.h>     // Keyboard Input
#include <cmath>       // Math Operations
#include <time.h>      // Random Generation
#include <string>      // String Operations
```

### Architecture
- **Paradigm:** Procedural Programming with Structured Data
- **Screen Resolution:** 120 x 40 characters
- **Frame Rate:** ~30 FPS
- **Memory:** Stack-based allocation (no dynamic memory)

### Key Algorithms
1. **Gravity Physics:** Acceleration-based falling system
2. **Collision Detection:** AABB (Axis-Aligned Bounding Box)
3. **Enemy AI:** Patrol-based with random jumping
4. **Boss AI:** Player-chasing behavior with aggressive jumps
5. **Platform System:** Pass-through platform mechanics

### Performance
- **Lines of Code:** ~1200+
- **Functions:** 40+
- **Structs:** 5 main data structures
- **Max Enemies:** 10 simultaneous
- **Max Snowballs:** 50 simultaneous

## 📁 Project Structure
```
snow-bros-console/
│
├── snow_bros.cpp          # Main game source code
├── README.md              # This file
├── LICENSE                # MIT License
├── .gitignore            # Git ignore rules
│
├── docs/                  # Documentation
│   ├── DOCUMENTATION.md   # Detailed technical docs
│   └── GAMEPLAY.md        # Gameplay guide
│
├── assets/                # Game assets (if any)
│   └── screenshots/       # Game screenshots
│
└── releases/              # Compiled executables
    └── snow_bros.exe      # Latest release
```

## 🤝 Contributing

Contributions are welcome! Here's how you can help:

1. **Fork the repository**
2. **Create a feature branch**
```bash
   git checkout -b feature/AmazingFeature
```
3. **Commit your changes**
```bash
   git commit -m 'Add some AmazingFeature'
```
4. **Push to the branch**
```bash
   git push origin feature/AmazingFeature
```
5. **Open a Pull Request**

### Contribution Ideas
- 🎨 Add new enemy types
- 🗺️ Design new levels
- 🎵 Integrate sound effects
- 🏆 Implement high score system
- 🌐 Port to cross-platform (ncurses)
- 📱 Add mobile controls support

## ⚠️ Known Issues

- **Platform Dependency:** Currently Windows-only due to `windows.h` and `conio.h`
- **Console Resize:** Manual console resizing may break display
- **Color Support:** Requires console with ANSI color support
- **Frame Rate:** Not hardware-independent (uses Sleep function)

## 🚀 Future Enhancements

- [ ] **Power-Ups:** Speed boost, invincibility, multi-shot
- [ ] **More Levels:** Add levels 4-10
- [ ] **Save System:** Save/load high scores
- [ ] **Sound Effects:** Windows Beep API integration
- [ ] **Boss Variety:** Multiple boss types with unique attacks
- [ ] **Difficulty Modes:** Easy, Normal, Hard, Expert
- [ ] **Multiplayer:** 2-player co-op mode
- [ ] **Achievements:** Unlock system for special feats
- [ ] **Cross-Platform:** Port to Linux/Mac using ncurses
- [ ] **Config File:** Customizable controls and settings

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
```
MIT License

Copyright (c) 2026 Muhammad Anas

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 🙏 Acknowledgments

- **Original Snow Bros** - Toaplan (1990) for the inspiration
- **ASCII Art** - Community contributors for character designs
- **Windows Console API** - Microsoft for console manipulation capabilities
- **C++ Community** - For continuous learning resources
- **Game Development Patterns** - For algorithm inspirations

## 📞 Contact & Support

- **Developer:** Muhammad Anas
- **Email:** anasmuhammad113344@gmail.com
- **GitHub:** @anas081(https://github.com/anas081)
- **Issues:** Report a Bug(https://github.com/anas081/snow-bros-console/issues)
- **Discussions:** Join Discussion(https://github.com/anas081/snow-bros-console/discussions)

## ⭐ Star History

If you find this project useful, please consider giving it a star! ⭐

[![Star History Chart](https://api.star-history.com/svg?repos=anas081/snow-bros-console&type=Date)](https://star-history.com/#anas081/snow-bros-console&Date)

## 📊 Project Stats

![GitHub code size](https://img.shields.io/github/languages/code-size/anas081/snow-bros-console)
![GitHub repo size](https://img.shields.io/github/repo-size/anas081/snow-bros-console)
![GitHub language count](https://img.shields.io/github/languages/count/anas081/snow-bros-console)
![GitHub top language](https://img.shields.io/github/languages/top/anas081/snow-bros-console)
![GitHub last commit](https://img.shields.io/github/last-commit/anas081/snow-bros-console)

---

<div align="center">

**Made with ❤️ and C++**

[Report Bug](https://github.com/anas081/snow-bros-console/issues) · [Request Feature](https://github.com/anas081/snow-bros-console/issues) · [Give Feedback](https://github.com/anas081/snow-bros-console/discussions)

</div>
