#include "Snake.h"
#include <algorithm>
#include "GameState.h"
#include "Direction.h"

Snake::Snake()
    : snakeHead({ gridSize, gridSize }),
    direction(Direction::Right)
{
    reset();
}

void Snake::move() {
	direction = nextDirection;
    if (!snakeBody.empty()) {
        for (std::size_t i = snakeBody.size() - 1; i > 0; --i) {
            snakeBody[i].setPosition(
                snakeBody[i - 1].getPosition()
            );
        }

        snakeBody[0].setPosition(
            snakeHead.getPosition()
        );
    }

    switch (direction) {
    case Direction::Right:
        snakeHead.move({ gridSize, 0.f });
        break;

    case Direction::Left:
        snakeHead.move({ -gridSize, 0.f });
        break;

    case Direction::Up:
        snakeHead.move({ 0.f, -gridSize });
        break;

    case Direction::Down:
        snakeHead.move({ 0.f, gridSize });
        break;
    }
}

void Snake::setDirection(Direction newDirection)
{
    if (newDirection == Direction::Right &&
        direction == Direction::Left)
        return;

    if (newDirection == Direction::Left &&
        direction == Direction::Right)
        return;

    if (newDirection == Direction::Up &&
        direction == Direction::Down)
        return;

    if (newDirection == Direction::Down &&
        direction == Direction::Up)
        return;

    nextDirection = newDirection;
}

Direction Snake::getDirection() const {
	return direction;
}

void Snake::grow() {
    sf::RectangleShape newSegment({ gridSize, gridSize });

    if (!snakeBody.empty()) {
        newSegment.setPosition(
            snakeBody.back().getPosition()
        );
    }
    else {
        newSegment.setPosition(
            snakeHead.getPosition()
        );
    }

    snakeBody.push_back(newSegment);
}

bool Snake::hitsWall(float width, float height) const {
    return snakeHead.getPosition().x < 0.f ||
        snakeHead.getPosition().x >= width ||
        snakeHead.getPosition().y < 0.f ||
        snakeHead.getPosition().y >= height;
}

bool Snake::hitsItself() const {
    return std::any_of(
        snakeBody.begin(),
        snakeBody.end(),
        [this](const sf::RectangleShape& segment) {
            return segment.getPosition() ==
                snakeHead.getPosition();
        }
    );
}

bool Snake::occupiesPosition(const sf::Vector2f& position) const {
	if (snakeHead.getPosition() == position) {
		return true;
	}
	return std::any_of(
		snakeBody.begin(),
		snakeBody.end(),
		[&position](const sf::RectangleShape& segment) {
			return segment.getPosition() == position;
		}
	);
}

void Snake::reset() {
    snakeHead.setPosition({ 400.f, 300.f });

    snakeBody.clear();

    direction = Direction::Right;
    nextDirection = Direction::Right;

    for (int i = 0; i < 3; ++i)
    {
        sf::RectangleShape segment({
            gridSize,
            gridSize
            });

        segment.setPosition({
            380.f - i * gridSize,
            300.f
            });

        snakeBody.push_back(segment);
    }
}


void Snake::draw(sf::RenderWindow& window) const {
	window.draw(snakeHead);
	for (const auto& segment : snakeBody) {
		window.draw(segment);
	}
}
const sf::RectangleShape& Snake::getHead() const {
	return snakeHead;
}