#pragma once
#include "point.h"

// структура ячейки лабиринта
struct Cell {
    int set_id;       //  -1 ячейка  не принадлежит ни одному множеству
    bool right_wall;  // true — стена справа, false — проход
    bool bottom_wall; // true — стена снизу, false — проход

    Cell() : set_id(-1), right_wall(true), bottom_wall(true) {}
};