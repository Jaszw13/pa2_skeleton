# COMP2011 PA2: Simplified MineSweeper Game Using Recursion
This is the solution for COMP2011 Fall 2024 PA2 (Hong Kong University of Science and Technology), a simplified Minesweeper game implemented with recursion in C++.

## Project Overview
The project implements a text-based Minesweeper game core logic using **recursion** (loops are prohibited for key recursive functions). Key features:
- Load mine map from a text file
- Explore cells recursively (reveal empty cells or mine counts)
- Check game win/lose conditions
- Interactive menu for game operations

## Key Recursive Functions
| Function | Description |
|----------|-------------|
| `fillMapUsingRecursion` | Fill a 2D map with a specified character via recursion |
| `countCharFromMapUsingRecursion` | Count target characters in a 2D map via recursion |
| `exploreMapUsingRecursion` | Explore the mine map (reveal cells) via recursion (core Minesweeper logic) |

## Compilation & Run
### Compile (Mac/Linux)
```bash
g++ pa2.cpp -o pa2
```

### Run
#### Method 1: Directly display output on terminal
```bash
# Mac/Linux
./pa2 < testcase/inputX.txt

# Windows (PowerShell)
Get-Content testcase/inputX.txt | ./pa2
```

#### Method 2: Redirect output to a file
```bash
# Mac/Linux
./pa2 < testcase/inputX.txt > myOutputX.txt

# Windows (PowerShell)
Get-Content testcase/inputX.txt | ./pa2 > myOutputX.txt
```

## Game Operations
1. Run the program, the menu will show 3 options:
   - `0`: Exit the game
   - `1`: Load mine map (enter the map file name when prompted)
   - `2`: Make a move (enter row/column to explore a cell)
2. Game win condition: All non-mine cells are explored
3. Game lose condition: Explore a cell with a mine (`*`)

## File Structure
```
pa2_skeleton/
├── pa2.cpp       # Main game logic (recursive functions + interactive menu)
├── testcase/     # Input test cases (e.g., input1.txt, input2.txt)
└── README.md     # Project documentation
```
