#pragma once
#include "drawable.h"
#include <SFML/Graphics.hpp>

class PathMarker : public Drawable {
  protected:
    float cx;
    float cy;
    float radius; // Радиус маркера в пикселях

  public:
    PathMarker(float x, float y, float r) : cx(x), cy(y), radius(r) {}

    virtual void draw(sf::RenderWindow& window) const override = 0;
};

class StartMarker : public PathMarker { // начальная точка
  public:
    StartMarker(float x, float y) : PathMarker(x, y, 5.0f) {}

    void draw(sf::RenderWindow& window) const override {
        sf::CircleShape dot(radius);
        dot.setFillColor(sf::Color::Red);
        dot.setPosition(cx - radius, cy - radius); // центрируем по (cx, cy)
        window.draw(dot);
    }
};

class EndMarker : public PathMarker { // конечная точка
  public:
    EndMarker(float x, float y) : PathMarker(x, y, 5.0f) {}

    void draw(sf::RenderWindow& window) const override {
        sf::CircleShape dot(radius);
        dot.setFillColor(sf::Color::Green);
        dot.setPosition(cx - radius, cy - radius);
        window.draw(dot);
    }
};