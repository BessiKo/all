#pragma once
#include "maze_generation_strategy.h"

class EllerStrategy : public MazeGenerationStrategy {
  public:
    void generate(Maze& maze) const override;
};