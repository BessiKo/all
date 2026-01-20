#pragma once
#include "array.h"
#include "cell.h"
#include "point.h"
#include <cstdlib>

class Maze {
  public:
    int width, height;
    Array<Array<Cell>*> rows; // массив узазаиелей на строки
    Array<Point>* path;       // Найденный путь между стартом и финишем
    Array<bool>** visited; // visited[y][x] = true`, если ячейка (x, y) уже посещена при поиске пути
    Array<Point>** parent; // оординаты предка ячейки (x, y) в дереве обхода

    Maze(int w, int h);
    ~Maze();
    bool findPath(int sx, int sy, int fx, int fy);
};