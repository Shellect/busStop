#pragma once
#include <SFML/Graphics.hpp>

namespace cfg
{
    constexpr unsigned WINDOW_W = 800;
    constexpr unsigned WINDOW_H = 650;

    // Верхняя панель
    constexpr float TOP_PANEL_X = 20.f;
    constexpr float TOP_PANEL_Y = 20.f;
    constexpr float TOP_PANEL_W = 760.f;
    constexpr float TOP_PANEL_H = 300.f;

    // Нижняя панель
    constexpr float BOTTOM_PANEL_X = 20.f;
    constexpr float BOTTOM_PANEL_Y = 340.f;
    constexpr float BOTTOM_PANEL_W = 760.f;
    constexpr float BOTTOM_PANEL_H = 280.f;

    // Цвета
    const sf::Color BG = sf::Color(240, 240, 240);
    const sf::Color PANEL_BG = sf::Color::White;
    const sf::Color OUTLINE = sf::Color(100, 100, 100);
    const sf::Color GREEN = sf::Color(0, 200, 0);
    const sf::Color YELLOW = sf::Color(180, 160, 0);
    const sf::Color RED = sf::Color(150, 0, 0);
    const sf::Color SUN = sf::Color(255, 220, 0);
}