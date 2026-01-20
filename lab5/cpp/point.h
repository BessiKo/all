#pragma once

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int xx, int yy) : x(xx), y(yy) {}
    bool operator==(const Point& other) const { return x == other.x && y == other.y; }
};