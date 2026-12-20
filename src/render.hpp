#pragma once
#include <SFML/Graphics.hpp>

#include "configuration.hpp"
#include "game.hpp"

class Render {
    sf::Font font{"../../fonts/LiberationSans-Regular.ttf"};
    Game& game;
    sf::Clock clock;
    int prevFrameCount = 0;
    int currentFrameCount = 0;

    sf::VertexArray vertices;
public:
    float scale = 1.0f;
    sf::Vector2f shift {0, 0};

    Render(Game& game)
        : game(game),
          vertices(sf::PrimitiveType::Triangles, conf::lines * conf::columns * 6) // 6 vertices per cell (2 triangles)
    {}

    void render(sf::RenderWindow& window) {
        #pragma omp parallel for
        for (int32_t i = 0; i < conf::lines; i++){
            for (int32_t j = 0; j < conf::columns; j++){
                uint32_t idx = (i * conf::columns + j) * 6;

                sf::Vector2f const pos{
                    j * conf::cell_size.x * scale + shift.x,
                    i * conf::cell_size.y * scale + shift.y
                };
                // Triangle 1: Top-Left, Top-Right, Bottom-Right
                vertices[idx + 0].position = pos;
                vertices[idx + 1].position = pos + sf::Vector2f{conf::cell_size.x * scale, 0.0f};
                vertices[idx + 2].position = pos + sf::Vector2f{conf::cell_size.x * scale, conf::cell_size.y * scale};
                // Triangle 2: Top-Left, Bottom-Right, Bottom-Left
                vertices[idx + 3].position = pos;
                vertices[idx + 4].position = pos + sf::Vector2f{conf::cell_size.x * scale, conf::cell_size.y * scale};
                vertices[idx + 5].position = pos + sf::Vector2f{0.0f, conf::cell_size.y * scale};

                const short cell = game.grid[i][j];
                const uint8_t c = static_cast<uint8_t>(cell * 200);
                for (uint32_t k =0; k < 6; ++k) {
                    vertices[idx + k].color = {c, c, c};
                }
            }
        }
        // Render all cells in one draw call
        window.draw(vertices);

        if (clock.getElapsedTime().asSeconds() >= 1.0f){
            prevFrameCount = currentFrameCount;
            currentFrameCount = 0;
            clock.restart();
        } else {
            currentFrameCount++;
        }
        sf::Text text {
            font,
            "fps: " + std::to_string(prevFrameCount),
            12
        };
        text.setFillColor(sf::Color::Red);
        text.setPosition({10, static_cast<float>(conf::window_size.y) - 20});
        window.draw(text);
    }
};