# Path-Planning
# Robot Path Planning in C++

A grid-based robot path planning program implemented in C++ using the **Breadth-First Search (BFS)** algorithm to find the shortest path between a starting position and a destination while avoiding randomly generated obstacles.

## Project Overview

This project simulates a robot navigating through a 10 × 10 grid. The user selects the robot's starting position, destination, and number of obstacles. The program then uses BFS to search for the shortest available route.

The resulting path is displayed directly on the grid.

## Features

- **10 × 10 Grid:** Represents the robot's navigation environment.
- **Random Obstacle Generation:** Generates obstacles at random positions.
- **User Input Validation:** Checks that starting and destination coordinates are within the grid and are different.
- **BFS Pathfinding:** Searches for the shortest path while avoiding obstacles.
- **Path Reconstruction:** Uses a parent array to trace the route from the destination back to the starting position.
- **Step Counter:** Calculates and displays the total number of moves in the shortest path.
- **No-Path Detection:** Identifies when the destination cannot be reached.

## How It Works

The program uses Breadth-First Search (BFS), an algorithm that explores neighboring grid cells level by level.

Since each movement has the same cost, BFS guarantees a shortest path when a route exists.

The algorithm uses:

- **Queue:** Stores grid positions waiting to be explored.
- **Visited Array:** Prevents the algorithm from visiting the same cell repeatedly.
- **Parent Array:** Records the previous position of each discovered cell, allowing the shortest path to be reconstructed.

## Grid Representation

| Symbol | Meaning |
|:---:|---|
| `S` | Starting position |
| `E` | Destination |
| `.` | Available cell |
| `#` | Obstacle |
| `*` | Shortest path |

## Technologies Used

- C++
- Standard Template Library (STL)
- Queue
- Pair
- Two-dimensional arrays
- Xcode

## How to Run

1. Clone this repository.
2. Open the Xcode project.
3. Build and run the program.
4. Enter the starting coordinates, destination coordinates, and number of obstacles when prompted.

## Future Improvements

- Visualize robot movement step by step.
- Implement additional pathfinding algorithms such as A*.
- Allow users to design their own obstacle layouts.
- Create a graphical interface for the grid.

## Example
<img width="416" height="311" alt="Screenshot 2026-12-23 at 05 19 14" src="https://github.com/user-attachments/assets/d01b63c6-d486-4531-a5e2-85ee1f188fae" />
