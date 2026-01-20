#include "maze.h"
#include "path_marker.h"
#include "queue.h"
#include "wall_segment.h"
#include <cmath>
#include <cstdlib>
#include <stdexcept>

Maze::Maze(int w, int h) : width(w), height(h), path(nullptr) {
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Размеры должны быть положительными");

    // Выделение памяти под двумерные массивы visited и parent
    visited = new Array<bool>*[height]; // visited[y][x] — посещена ли ячейка (x, y) при поиске пути
    parent = new Array<Point>*[height]; // parent[y][x] — откуда мы пришли в ячейку (x, y) (для
                                        // восстановления пути)
    for (int y = 0; y < height; ++y) {
        visited[y] = new Array<bool>(width);
        parent[y] = new Array<Point>(width);
        for (int x = 0; x < width; ++x) {
            visited[y]->head[x] = false;        // изначально ни одна ячейка не посещена
            parent[y]->head[x] = Point(-1, -1); // родитель не определён
        }
    }

    // Инициализация массива строк лабиринта (пока пуст)
    rows = Array<Array<Cell>*>(0);
}

Maze::~Maze() {
    // Освобождение path
    if (path != nullptr) {
        delete path;
        path = nullptr;
    }

    // Освобождение rows: массив указателей на Array<Cell>
    if (rows.head != nullptr) {
        for (int y = 0; y < height; ++y) {
            if (rows.head[y] != nullptr) {
                delete rows.head[y];
                rows.head[y] = nullptr;
            }
        }
        delete[] rows.head;
        rows.head = nullptr;
        rows.len = 0;
    }

    // Освобождение visited
    if (visited != nullptr) {
        for (int y = 0; y < height; ++y) {
            if (visited[y] != nullptr) {
                delete visited[y];
                visited[y] = nullptr;
            }
        }
        delete[] visited;
        visited = nullptr;
    }

    // Освобождение parent
    if (parent != nullptr) {
        for (int y = 0; y < height; ++y) {
            if (parent[y] != nullptr) {
                delete parent[y];
                parent[y] = nullptr;
            }
        }
        delete[] parent;
        parent = nullptr;
    }
}

bool Maze::findPath(int sx, int sy, int fx, int fy) {
    // Проверка, что старт и финиш находятся внутри лабиринта
    if (sx < 0 || sx >= width || sy < 0 || sy >= height || fx < 0 || fx >= width || fy < 0 ||
        fy >= height) {
        return false;
    }

    // Сброс вспомогательных структур перед новым поиском
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            visited[y]->head[x] = false;
            parent[y]->head[x] = Point(-1, -1);
        }
    }

    // очередь и посещение стартовой точки
    Queue q;
    q.push(Point(sx, sy));
    visited[sy]->head[sx] = true;

    // Направления: вверх, вниз, влево, вправо
    int dx[4] = {0, 0, -1, 1}; // изменение по x
    int dy[4] = {-1, 1, 0, 0}; // изменение по y

    while (!q.empty()) {
        Point cur = q.front();
        q.pop();

        // Если достигли финиша — восстанавливаем путь
        if (cur.x == fx && cur.y == fy) {
            if (path)
                delete path; // Удаляем старый путь, если был
            path = new Array<Point>(0);

            // Обратное восстановление от финиша к старту
            Point p = cur;
            while (!(p.x == -1 && p.y == -1)) {
                path->addToEnd(p);
                p = parent[p.y]->head[p.x];
            }

            // Разворот пути
            Array<Point>* rev = new Array<Point>(path->len);
            for (int i = 0; i < path->len; ++i) {
                rev->head[i] = path->head[path->len - 1 - i];
            }
            delete path;
            path = rev;
            return true;
        }

        // Перебор соседей в 4 направлениях
        for (int dir = 0; dir < 4; ++dir) {
            int nx = cur.x + dx[dir];
            int ny = cur.y + dy[dir];

            // Проверка границ
            if (nx < 0 || nx >= width || ny < 0 || ny >= height)
                continue;
            if (visited[ny]->head[nx])
                continue;

            // Проверка проходимости: можно ли пройти из cur в (nx, ny)?
            bool passable = false;
            if (dir == 0) // вверх: нужно отсутствие нижней стены у (nx, ny)
                passable = !rows.head[ny]->head[nx].bottom_wall;
            else if (dir == 1) // вниз: нужно отсутствие нижней стены у cur
                passable = !rows.head[cur.y]->head[cur.x].bottom_wall;
            else if (dir == 2) // влево: нужно отсутствие правой стены у (nx, ny)
                passable = !rows.head[ny]->head[nx].right_wall;
            else if (dir == 3) // вправо: нужно отсутствие правой стены у cur
                passable = !rows.head[cur.y]->head[cur.x].right_wall;

            if (passable) {
                visited[ny]->head[nx] = true;
                parent[ny]->head[nx] = cur; // Запоминаем, откуда пришли
                q.push(Point(nx, ny));
            }
        }
    }
    return false; // Путь не найден
}