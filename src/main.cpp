#include <SFML/Graphics.hpp>
#include <optional>

#include "Config.h"
#include "Scene.h"
#include "UI.h"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

static int run() {
    sf::RenderWindow window(sf::VideoMode({cfg::WINDOW_W, cfg::WINDOW_H}), L"Симуляция автобусной остановки");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
        return -1;

    UI ui(font);
    Scene scene(font);
    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            else
                ui.handleEvent(*event, window);
        }

        if (ui.isRunPressed()) {
            ui.resetRunFlag();
            if (scene.isPlaying()) {
                scene.stop();
            } else if (const std::optional<SimParams> params = ui.readParams()) {
                const SimResult result = Simulation::run(*params);
                ui.showResult(result);
                scene.setHistory(result.history, params->durationMin);
            } else {
                ui.showMessage(L"Введите положительные числа во все поля.");
            }
        }

        scene.update(clock.restart().asSeconds());
        ui.setRunning(scene.isPlaying());
        ui.setModelTime(scene.timeMin());

        window.clear(cfg::BG);
        ui.draw(window);
        scene.draw(window);
        window.display();
    }
    return 0;
}

int main() {
    return run();
}

#if defined(_WIN32)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    return run();
}
#endif
