#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

class Slider {
public:
    // min/max — границы диапазона, step — шаг округления (0 — без округления)
    Slider(sf::Font& font,
           float minValue, float maxValue, float initialValue,
           float step = 0.f,
           sf::Vector2f position = {0.f, 0.f},
           float width = 200.f,
           const std::wstring& label = L"");

    // Обработка событий (мышь): клик и перетаскивание
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);

    void draw(sf::RenderWindow& window);

    float value() const { return value_; }
    void setValue(float v);                 // программно
    void setPosition(sf::Vector2f p);
    void setLabel(const std::wstring& text);

    // Колбэк на изменение значения (опционально)
    void setOnChange(std::function<void(float)> cb) { onChange_ = std::move(cb); }

private:
    sf::Font& font_;

    sf::FloatRect hitArea() const;

    // Геометрия
    float minValue_, maxValue_, step_;
    float width_;
    sf::Vector2f position_;

    // Элементы
    sf::RectangleShape track_;   // фон дорожки
    sf::RectangleShape fill_;    // заполненная часть
    sf::CircleShape    knob_;    // бегунок
    sf::Text           labelText_;
    sf::Text           valueText_;

    float value_ = 0.f;
    bool  dragging_ = false;

    std::function<void(float)> onChange_;

    void layout();
    void clampValue();
    void updateVisuals();
    float xToValue(float x) const;
    float valueToX(float v) const;
};