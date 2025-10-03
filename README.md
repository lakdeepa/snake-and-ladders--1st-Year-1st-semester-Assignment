# 🎲 Snake and Ladders / Maze Runner (C Implementation)

This project is my **university assignment** implementation of the Snake and Ladders (Maze Runner) game written in **C**.  
It simulates a 3-player game where each player navigates a maze with stairs, poles, walls, and special effects while trying to capture the flag.

---

## 📖 Features
- Multiple players (**A, B, C**) with unique starting positions.  
- **Movement Dice (1–6)** and **Direction Dice (N, E, S, W)**.  
- Implements advanced rules:
  - Stairs (up & down movement between floors).  
  - Poles (sliding between floors).  
  - Walls as obstacles.  
  - “Bawana” special area with effects (Food Poisoning, Disoriented, Triggered, Happy, Random Points).  
  - Player capture system.  
  - Randomized consumable/multiplier cell properties.    
- Proper handling of invalid cases (like diagonal walls, invalid flag format).

---

## 🛠️ Project Structure
```
├── main.c        # Entry point
├── logic.c       # Core game logic
├── type.h        # Structs, enums, constants, declarations
├── Snake and Ladders.pdf  # Assignment specification
├── stairs.txt    # Maze stairs configuration
├── poles.txt     # Maze poles configuration
├── walls.txt     # Maze walls configuration
├── flag.txt      # Flag location
├── seed.txt      # Random seed
└── log.txt       # Game output (auto-generated)
```

---

## 🚀 How to Run
1. Clone this repository:
   ```bash
   git clone https://github.com/YOUR-USERNAME/snake-and-ladders.git
   cd snake-and-ladders
   ```

2. Compile the project:
   ```bash
   gcc main.c logic.c -o maze_game
   ```

3. Run the game:
   ```bash
   ./maze_game
   ```

4. Game logs will be written to `log.txt`.

---

## 📂 Input Files
- **stairs.txt** → Stairs definitions `[startFloor, startWidth, startLength, endFloor, endWidth, endLength]`
- **poles.txt** → Poles definitions `[startFloor, endFloor, width, length]`
- **walls.txt** → Walls definitions `[floor, startWidth, startLength, endWidth, endLength]`
- **flag.txt** → Flag position `[floor, width, length]`
- **seed.txt** → Seed for random number generator

---

## 📸 Example Output
```
==================== ROUND 1 ====================

Player A is at the starting area and rolls 6 on the movement dice and is placed on [0, 5, 12] of the maze.
Player B is at the starting area and rolls 4 on the movement dice cannot enter the maze.
Player C is at the starting area and rolls 6 on the movement dice and is placed on [0, 9, 17] of the maze.
```

---

## 📌 Notes
- Developed as a **1st year assignment**.  
- Focused on correctness and efficient use of memory.  
- Demonstrates modular programming and file-based input handling in C.  

---

## 📜 License
This project is for **educational purposes**. Feel free to fork or reuse with credit.  
