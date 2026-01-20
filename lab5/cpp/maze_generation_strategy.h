#pragma once
#include "maze.h"

class MazeGenerationStrategy {
  public:
    virtual ~MazeGenerationStrategy() = default;
    virtual void generate(Maze& maze) const = 0;
};