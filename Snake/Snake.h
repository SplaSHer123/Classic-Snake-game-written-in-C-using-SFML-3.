#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Direction.h"


class Snake {
private:
	sf::RectangleShape snakeHead;
	std::vector<sf::RectangleShape> snakeBody;
    Direction direction;
    Direction nextDirection;
	float gridSize = 20.f;

public:
    Snake();

    void move();
    void setDirection(Direction newDirection);
	Direction getDirection() const;

    void grow();

    bool hitsWall(float width, float height) const;
    bool hitsItself() const;

	bool occupiesPosition(const sf::Vector2f& position) const;

    void reset();

    void draw(sf::RenderWindow& window) const;


    const sf::RectangleShape& getHead() const;
};
