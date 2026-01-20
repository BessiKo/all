#include "maze_factory.h"

Maze* MazeFactory::createMaze(int w, int h, const MazeGenerationStrategy& strategy) {
    // Создаём пустой лабиринт указанного размера
    Maze* maze = new Maze(w, h);

    //  Применяем переданную стратегию для заполнения лабиринта
    strategy.generate(*maze);

    // Возвращаем готовый объект
    return maze;
}