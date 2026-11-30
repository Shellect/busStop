#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "Slider.h"

class UI
{
public:
    UI(sf::Font &font);

    void handleEvent(const sf::Event &event, const sf::RenderWindow &window);
    void draw(sf::RenderWindow &window);

    // Геттеры состояния
    bool isTerminal() const { return terminalChecked_; }
    bool isRunPressed() const { return runPressed_; }
    void resetRunFlag() { runPressed_ = false; }

    float morningPass() const { return sliderMorning_.value(); }
    float dayPass() const { return sliderDay_.value(); }
    float eveningPass() const { return sliderEvening_.value(); }

    // Значения из полей ввода (строки)
    const std::string &morningValue() const { return morning_; }
    const std::string &dayValue() const { return day_; }
    const std::string &eveningValue() const { return evening_; }

private:
    sf::Font &font_;

     Slider sliderMorning_, sliderDay_, sliderEvening_;

    // Панель
    sf::RectangleShape topPanel_;
    sf::RectangleShape inputMorning_, inputDay_, inputEvening_;
    sf::RectangleShape checkbox_;
    sf::RectangleShape checkMarkBox_;
    sf::RectangleShape runButton_;

    // Тексты
    sf::Text textMorning_, textDay_, textEvening_;
    sf::Text textTerminal_, textRun_;
    sf::Text valueMorning_, valueDay_, valueEvening_;

    // Состояние
    std::string morning_, day_, evening_;
    bool terminalChecked_ = false;
    bool runPressed_ = false;
    int activeField_ = -1; // 0 — утро, 1 — день, 2 — вечер

    void updateTexts();
    void layout();
};
