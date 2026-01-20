#include "eller_strategy.h"
#include "maze_factory.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <ctime>
#include <iostream>

using namespace std;

const int CELL_SIZE = 30;
const float PATH_RADIUS = 3.0f;
const float STEP = 1.0f;

void drawMazeWithSFML(const Maze& maze) {
    const int WINDOW_WIDTH = 800;
    const int WINDOW_HEIGHT = 600;

    // максимально возможный размер клетки
    int cellSize = min(WINDOW_WIDTH / maze.width, WINDOW_HEIGHT / maze.height);
    if (cellSize < 5)
        cellSize = 5; // минимальный размер

    // фактический размер лабиринта в пикселях
    int mazeWidthPx = maze.width * cellSize;
    int mazeHeightPx = maze.height * cellSize;

    // центрируем лабиринт
    int offsetX = (WINDOW_WIDTH - mazeWidthPx) / 2;
    int offsetY = (WINDOW_HEIGHT - mazeHeightPx) / 2;

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Ideal as you maze <3",
                            sf::Style::Close | sf::Style::Titlebar);
    window.setFramerateLimit(60);

    // Параметры пути
    const float PATH_RADIUS = max(2.0f, cellSize / 6.0f);
    const float STEP = max(1.0f, cellSize / 8.0f);

    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::White);

        // стены
        for (int y = 0; y < maze.height; ++y) {
            for (int x = 0; x < maze.width; ++x) {
                float left = offsetX + x * cellSize;
                float top = offsetY + y * cellSize;
                const Cell& cell = maze.rows.head[y]->head[x];

                // Правая
                if (cell.right_wall) {
                    sf::RectangleShape wall(sf::Vector2f(2.0f, cellSize));
                    wall.setPosition(left + cellSize - 2.0f, top);
                    wall.setFillColor(sf::Color::Black);
                    window.draw(wall);
                }

                // Нижняя
                if (cell.bottom_wall) {
                    sf::RectangleShape wall(sf::Vector2f(cellSize, 2.0f));
                    wall.setPosition(left, top + cellSize - 2.0f);
                    wall.setFillColor(sf::Color::Black);
                    window.draw(wall);
                }
            }
        }

        // Внешние границы (если не покрыты внутренними)
        {
            sf::RectangleShape borders[4];
            borders[0] = sf::RectangleShape(sf::Vector2f(2, mazeHeightPx)); // левая
            borders[1] = sf::RectangleShape(sf::Vector2f(mazeWidthPx, 2));  // верх
            borders[2] = sf::RectangleShape(sf::Vector2f(2, mazeHeightPx)); // правая
            borders[3] = sf::RectangleShape(sf::Vector2f(mazeWidthPx, 2));  // низ

            borders[0].setPosition(offsetX, offsetY);
            borders[1].setPosition(offsetX, offsetY);
            borders[2].setPosition(offsetX + mazeWidthPx - 2, offsetY);
            borders[3].setPosition(offsetX, offsetY + mazeHeightPx - 2);

            for (auto& b : borders) {
                b.setFillColor(sf::Color::Black);
                window.draw(b);
            }
        }

        // Путь — кружки
        if (maze.path && maze.path->len > 0) {
            sf::Color pathColor(30, 144, 255);

            for (int i = 0; i < maze.path->len - 1; ++i) {
                float x1 = offsetX + maze.path->head[i].x * cellSize + cellSize / 2.0f;
                float y1 = offsetY + maze.path->head[i].y * cellSize + cellSize / 2.0f;
                float x2 = offsetX + maze.path->head[i + 1].x * cellSize + cellSize / 2.0f;
                float y2 = offsetY + maze.path->head[i + 1].y * cellSize + cellSize / 2.0f;

                float dx = x2 - x1;
                float dy = y2 - y1;
                float len = sqrt(dx * dx + dy * dy);
                if (len < 1e-5f)
                    continue;

                int steps = static_cast<int>(len / STEP) + 1;
                for (int s = 0; s <= steps; ++s) {
                    float t = static_cast<float>(s) / steps;
                    float px = x1 + t * dx;
                    float py = y1 + t * dy;

                    sf::CircleShape dot(PATH_RADIUS);
                    dot.setFillColor(pathColor);
                    dot.setPosition(px - PATH_RADIUS, py - PATH_RADIUS);
                    window.draw(dot);
                }
            }

            auto drawMarker = [&](Point p, sf::Color color) {
                float cx = offsetX + p.x * cellSize + cellSize / 2.0f;
                float cy = offsetY + p.y * cellSize + cellSize / 2.0f;
                sf::CircleShape dot(PATH_RADIUS + 2.0f);
                dot.setFillColor(color);
                dot.setPosition(cx - (PATH_RADIUS + 2.0f), cy - (PATH_RADIUS + 2.0f));
                window.draw(dot);
            };

            drawMarker(maze.path->head[0], sf::Color::Red);
            drawMarker(maze.path->head[maze.path->len - 1], sf::Color::Green);
        }

        window.display();
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    int w, h;
    cout << "Введите ширину и высоту лабиринта: ";
    cin >> w >> h;

    if (w <= 0 || h <= 0 || w > 50 || h > 50) {
        cerr << "Некорректные размеры (1–50).\n";
        return 1;
    }

    // Паттерн «Фабрика» + «Стратегия»
    EllerStrategy strategy;
    Maze* maze = MazeFactory::createMaze(w, h, strategy);

    int sx, sy, fx, fy;
    cout << "Введите старт (x y): ";
    cin >> sx >> sy;
    cout << "Введите финиш (x y): ";
    cin >> fx >> fy;

    if (sx < 0 || sx >= w || sy < 0 || sy >= h || fx < 0 || fx >= w || fy < 0 || fy >= h) {
        cerr << "Координаты вне диапазона [0, " << (w - 1) << "] x [0, " << (h - 1) << "]\n";
        delete maze;
        return 1;
    }

    if (maze->findPath(sx, sy, fx, fy)) {
        cout << "Путь найден :) \n";
    } else {
        cout << "Путь не найден :( \n";
    }

    drawMazeWithSFML(*maze);

    delete maze;
    return 0;
}