#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include "Direction.h"
#include "GameState.h"
#include "Snake.h"
#include <vector>
#include <random>

int randomX()
{
    static std::random_device rd;
    static std::mt19937 generator(rd());

    std::uniform_int_distribution<int> distribution(0, 39);

    return distribution(generator) * 20;
}

int randomY()
{
    static std::random_device rd;
    static std::mt19937 generator(rd());

    std::uniform_int_distribution<int> distribution(0, 29);

    return distribution(generator) * 20;
}

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800, 600 }),
        "Snake"
    );

    Snake snake;

    sf::RectangleShape food({ 20.f, 20.f });
    food.setPosition({ 400.f, 300.f });

    sf::Clock moveClock;
    const float moveInterval = 0.12f;

    GameState gameState = GameState::Playing;

    int score = 0;


    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            snake.setDirection(Direction::Right);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            snake.setDirection(Direction::Left);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
            snake.setDirection(Direction::Up);
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            snake.setDirection(Direction::Down);

        if (gameState == GameState::GameOver &&
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
        {
            snake.reset();

            score = 0;

            do {
                food.setPosition({
                    static_cast<float>(randomX()),
                    static_cast<float>(randomY())
                    });
            } while (snake.occupiesPosition(food.getPosition()));

            gameState = GameState::Playing;

            moveClock.restart();

            window.setTitle("Snake | Score: 0");
        }

        if (gameState == GameState::Playing &&
            moveClock.getElapsedTime().asSeconds() >= moveInterval)
        {
            snake.move();

            if (snake.hitsWall(800.f, 600.f) ||
                snake.hitsItself())
            {
                gameState = GameState::GameOver;
                window.setTitle(
                    "Snake - GAME OVER | Score: " +
                    std::to_string(score) +
                    " | Press R to restart"
                );
            }

            if (snake.getHead().getPosition() == food.getPosition())
            {
                snake.grow();
                score++;

                do {
                    food.setPosition({
                        static_cast<float>(randomX()),
                        static_cast<float>(randomY())
                        });
                } while (snake.occupiesPosition(food.getPosition()));
            }

            moveClock.restart();
        }

        window.clear();

        snake.draw(window);
        window.draw(food);

        window.display();
    }
}


