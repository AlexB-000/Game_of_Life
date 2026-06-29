#pragma once
#include <SFML/Graphics.hpp>
#include <stdint.h>

namespace conf
{
//Window configuration
sf::Vector2u const window_size = {1000, 500};
sf::Vector2f const window_size_f = static_cast<sf::Vector2f>(window_size);

constexpr uint32_t max_allowed_framerate = 1000;
const float zoom_sensitivity = 1.2f; // Mouse wheel sensitivity for zooming
const float move_sensitivity = 10.0f; // Keyboard sensitivity for moving the view

// Grid configuration
constexpr int lines = 100;
constexpr int columns = 200;
sf::Vector2f const cell_size { window_size_f.x / columns, window_size_f.y / lines };

constexpr bool cyclic = true;
}
