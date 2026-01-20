#pragma once
#include "drawable.h"
#include "point.h"
#include <cmath>

class WallSegment : public Drawable {
  private:
    float x1, y1; // начало отрезка
    float x2, y2; // конец отрезка

  public:
    WallSegment(float x1, float y1, float x2, float y2) : x1(x1), y1(y1), x2(x2), y2(y2) {}

    // стены - прямоугольник в 2 пикселя
    void draw(sf::RenderWindow& window) const override {
        // Вычисляем вектор от начала к концу
        float dx = x2 - x1;
        float dy = y2 - y1;
        float length = std::sqrt(dx * dx + dy * dy);

        if (length < 1e-5f) // нулевая длинна
            return;

        // Создаём прямоугольник: ширина = длина отрезка, высота = 2 пикселя
        sf::RectangleShape line;
        line.setSize(sf::Vector2f(length, 2.0f));
        line.setPosition(x1, y1);

        // Вычисляем угол поворота в градусах (atan2 в радианах)
        float angle = std::atan2(dy, dx) * 180.0f / 3.1415926535f;
        line.setRotation(angle);

        line.setFillColor(sf::Color::Black);

        window.draw(line);
    }
};