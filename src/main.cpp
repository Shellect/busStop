#include <SFML/Graphics.hpp>
#include <optional>
#include "Config.h"
#include "UI.h"

int main(int argc, char const *argv[])
{
    sf::RenderWindow window(
        sf::VideoMode({cfg::WINDOW_W, cfg::WINDOW_H}),
        L"Симуляция автобусной остановки");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
        return -1;

    UI ui(font);

    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else
                ui.handleEvent(*event, window);

            window.clear(cfg::BG);
            ui.draw(window);
            window.display();
        }
    }

    return 0;
}
