#pragma once
#include "maze.h"
#include "maze_generation_strategy.h"

class MazeFactory {
  public:
    static Maze* createMaze(int w, int h, const MazeGenerationStrategy& strategy);
};