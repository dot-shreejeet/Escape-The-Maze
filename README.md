**Escape The Maze – A C + Raylib Maze Game**

Escape The Maze is a maze navigation game built in C using Raylib.
Each run generates a new maze using a depth-first search (DFS) algorithm.
Your objective is to reach the exit while avoiding enemies and managing the countdown timer.

**Features**

-Procedurally generated maze using DFS

-Smooth tile-based player movement

-Enemies with random wandering behavior

-Collision detection for enemies and goal

-Countdown timer with win/lose conditions

-Option to restart the game after finishing

**How It Works**

-The maze is stored as a dynamic 2D array where 1 represents a wall and 0 represents a path.

-DFS generates the maze by recursively exploring randomized directions.

-Player and enemies use grid positions with smooth interpolation for movement.

-Collisions are detected using distance calculations.

-The exit tile is located in the bottom-right corner of the maze.

**Libraries Used**

-Raylib for graphics rendering, input, window handling, and randomness

-Raymath for vector operations used in movement

-Standard C libraries for memory allocation, timing, and randomization

**Gameplay**

-Move through the maze to reach the yellow exit tile.

-Avoid enemies, as collisions reduce player lives.

-Losing all lives or running out of time results in game over.

-Press ENTER to restart after win or loss.
