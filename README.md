# 🗺️ Xonix: 2D Multiplayer Territory Capture

An arcade-style, grid-based territory capture game inspired by classic titles like *Xonix* and *Qix*. Developed in **C++** using the **SFML (Simple and Fast Multimedia Library)**, this game features dynamic area-capture mechanics, progressive enemy AI, and supports both single-player survival and local two-player competitive modes.

## 🌟 Features
* **Flood-Fill Capture Algorithm:** Implemented a recursive flood-fill algorithm across a 25x40 grid to calculate enclosed territory. Dynamically scales score multipliers based on the total area captured in a single move.
* **Advanced Enemy AI:** Enemies progress from simple linear bouncing to complex, unpredictable movements utilizing trigonometric math (sine/cosine for circular and sinusoidal flight paths).
* **Local Multiplayer Mode:** Play head-to-head on the same keyboard! Features simultaneous 2-player competitive gameplay with individual power-ups, dedicated UI overlays, and territory tracking.
* **Persistent Leaderboard:** Utilizes C++ File I/O to read, sort, and store top-5 high scores, displaying them on a custom interactive leaderboard menu.
* **Power-Ups & Scaling Difficulty:** Collectible power-ups allow players to freeze enemies temporarily. The game dynamically increases enemy speed and spawn rates as the match progresses.
* **Audiovisual Integration:** Fully synchronized SFML audio cues for territory capture, enemy collisions, UI navigation, and power-up activations.

## 🛠️ Technologies Used
* **Language:** C++
* **Graphics & Audio:** SFML 2.5+
* **Algorithms Applied:** Recursion (Flood-fill), Trigonometric Pathfinding, Matrix/Grid Traversal.
* **Concepts:** Data Structures (Structs/Arrays), File I/O, Game State Management.

## 🎮 Controls

### Player 1
* **Movement:** `Up`, `Down`, `Left`, `Right` Arrows
* **Activate Power-Up:** `Spacebar`

### Player 2 (Multiplayer Mode)
* **Movement:** `W`, `A`, `S`, `D`
* **Activate Power-Up:** `G`

## 🕹️ Gameplay Mechanics
* **Objective:** Claim as much empty space on the grid as possible by drawing lines from one safe edge to another. 
* **The Danger:** If an enemy touches you—or touches the line you are currently drawing before you safely close the shape—you lose!
* **Scoring Bonus:** Capturing exceptionally large chunks of territory at once triggers threshold bonuses, granting 2x or 4x score multipliers.
* **High Scores:** If you achieve a top-5 score, you will be prompted to enter your name, and your score will be permanently saved to the leaderboard.

## 🚀 Installation & Setup

### Prerequisites
1. A C++ compiler (GCC, Clang, or MSVC).
2. [SFML](https://www.sfml-dev.org/download.php) installed and configured on your system.

### Compiling (Visual Studio / Windows)
1. Clone this repository:
   ```bash
   git clone [https://github.com/yourgithub/xonix-territory-game.git](https://github.com/yourgithub/xonix-territory-game.git)](https://github.com/Hadii-1/Xonix-Remake.git)
Open the project in Visual Studio.

Ensure SFML is linked properly in your project settings:

C/C++ -> General -> Additional Include Directories: path\to\sfml\include

Linker -> General -> Additional Library Directories: path\to\sfml\lib

Linker -> Input -> Additional Dependencies: sfml-graphics.lib; sfml-window.lib; sfml-system.lib; sfml-audio.lib;

Build and Run. (Note: Ensure the images/, sounds/, .ttf font files, and score.txt are in the same directory as your compiled .exe or working directory).
