#pragma once
#include <SFML/Graphics.hpp>

#include "configuration.hpp"
#include "game.hpp"

struct Render {
    Game& game;

    float scale = 1.0f;
    sf::Vector2f shift {0, 0};

    Render(Game& game) : game(game) {}

    void render(sf::RenderWindow& window) {
        sf::RectangleShape shape{conf::cell_size};

        shape.setScale({scale, scale});

        for (int32_t i = 0; i < conf::lines; i++){
            for (int32_t j = 0; j < conf::columns; j++){
                const short cell = game.grid[i][j];

                sf::Vector2f const position{
                    j * conf::cell_size.x * scale + shift.x,
                    i * conf::cell_size.y * scale + shift.y};
                    
                shape.setPosition(position);

                auto const c = static_cast<uint8_t>(cell * 200);
                shape.setFillColor({c, c, c});

                window.draw(shape);
            }
        }
    }
};