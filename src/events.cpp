#include "events.hpp"

void processEvents(sf::Window &window, Game &game, Render &render, uint32_t &max_framerate, bool &running)
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Escape)
                    window.close();

                else if (keyPressed->code == sf::Keyboard::Key::Space)
                    running = !running;

                else if (keyPressed->code == sf::Keyboard::Key::F) // reset the grid to a filled state (set all cells to live)
                    game.grid = filledGrid(1);

                else if (keyPressed->code == sf::Keyboard::Key::C) // clear the grid (set all cells to dead)
                    game.grid = filledGrid(0);

                else if (keyPressed->code == sf::Keyboard::Key::R) // reset the grid to a random state
                    game.grid = randomGrid(0.5f);                  // 50% chance of being alive
                // else if (keyPressed->code >= 75 && keyPressed->code <= 84){
                //     grid = randomGrid((keyPressed->code - 75) / 10.0f); // 0-9 keys to set the chance of being alive
                // }
            }
        }
        else if (const auto &mouseWheelScroll = event->getIf<sf::Event::MouseWheelScrolled>())
        {
            // get the local mouse position (relative to the window)
            sf::Vector2i localPosition = sf::Mouse::getPosition(window);

            sf::Vector2f worldPosition = {
                (localPosition.x - render.shift.x) / render.scale,
                (localPosition.y - render.shift.y) / render.scale};

            // Zoom in or out
            render.scale *= pow(conf::zoom_sensitivity, mouseWheelScroll->delta);
            if (render.scale <= 1){
                render.scale = 1;
                render.shift = {0, 0};
            } else {
                // Adjust the camera shift based on the mouse position
                render.shift =  sf::Vector2f(localPosition) - worldPosition * render.scale;
            }
        }
    }

    // Move events
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift))
        {
            // if shift is pressed, increase the speed of the program
            max_framerate += 5;
            if (max_framerate > conf::max_allowed_framerate)
                max_framerate = conf::max_allowed_framerate;
            window.setFramerateLimit(max_framerate);
            std::cout << "max fps : " << max_framerate << std::endl;
        }
        else
            render.shift.y += conf::move_sensitivity; // move up
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift))
        {
            // if shift is pressed, decrease the speed of the program
            if (max_framerate < 6)
                max_framerate = 6;
            max_framerate -= 5;
            window.setFramerateLimit(max_framerate);
            std::cout << "max fps : " << max_framerate << std::endl;
        }
        else
            render.shift.y -= conf::move_sensitivity; // move down
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        render.shift.x += conf::move_sensitivity; // move left
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        render.shift.x -= conf::move_sensitivity; // move right

    //MARK: mouse events
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) || sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
    {
        // get the local mouse position (relative to the window)
        sf::Vector2i localPosition = sf::Mouse::getPosition(window);

        // ignore if the mouse is outside the window
        if (localPosition.x < 0 || localPosition.y < 0)
            return;
        if (localPosition.x > conf::window_size.x || localPosition.y > conf::window_size.y)
            return;

        // convert to grid coordinates
        int i = (localPosition.y - render.shift.y) / conf::cell_size.y / render.scale;
        int j = (localPosition.x - render.shift.x) / conf::cell_size.x / render.scale;

        // check if the coordinates are within the grid bounds
        if (i >= 0 && i < conf::lines && j >= 0 && j < conf::columns)
        {
            game.grid[i][j] = !game.grid[i][j]; // toggle between alive (1) and dead (0)

            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}