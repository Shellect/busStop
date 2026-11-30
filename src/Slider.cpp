#include "Slider.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

namespace {
    constexpr float TRACK_HEIGHT = 6.f;
    constexpr float KNOB_RADIUS  = 9.f;
    constexpr float PAD_LEFT     = 0.f;   // отступ дорожки от position_.x
    const sf::Color COLOR_TRACK  = sf::Color(200, 200, 200);
    const sf::Color COLOR_FILL   = sf::Color(0, 180, 0);
    const sf::Color COLOR_KNOB   = sf::Color(0, 140, 0);
    const sf::Color COLOR_TEXT   = sf::Color::Black;
}

Slider::Slider(sf::Font& font,
               float minValue, float maxValue, float initialValue,
               float step,
               sf::Vector2f position,
               float width,
               const std::wstring& label)
    : font_(font),
      minValue_(minValue), maxValue_(maxValue), step_(step),
      width_(width), position_(position),
      track_(sf::Vector2f(width, TRACK_HEIGHT)),
      fill_(sf::Vector2f(0.f, TRACK_HEIGHT)),
      knob_(KNOB_RADIUS),
      labelText_(font, label, 16),
      valueText_(font, L"", 16)
{
    track_.setFillColor(COLOR_TRACK);
    fill_.setFillColor(COLOR_FILL);
    knob_.setFillColor(COLOR_KNOB);
    knob_.setOutlineThickness(1.f);
    knob_.setOutlineColor(sf::Color::White);

    labelText_.setFillColor(COLOR_TEXT);
    valueText_.setFillColor(COLOR_TEXT);

    value_ = std::clamp(initialValue, minValue_, maxValue_);
    if (step_ > 0.f) clampValue();
    layout();
    updateVisuals();
}

void Slider::layout() {
    // Дорожка: вертикально центрируем относительно position_.y
    track_.setPosition({position_.x + PAD_LEFT + KNOB_RADIUS,
                        position_.y});
    fill_.setPosition(track_.getPosition());
    fill_.setSize({0.f, TRACK_HEIGHT});

    // Метка над дорожкой
    labelText_.setPosition({position_.x, position_.y - 26.f});
    // Значение справа от дорожки
    valueText_.setPosition({position_.x + width_ + KNOB_RADIUS * 2.f + 10.f,
                            position_.y - 10.f});
}

void Slider::clampValue() {
    value_ = std::clamp(value_, minValue_, maxValue_);
    if (step_ > 0.f) {
        // Округление к ближайшему шагу
        float steps = std::round((value_ - minValue_) / step_);
        value_ = minValue_ + steps * step_;
        value_ = std::clamp(value_, minValue_, maxValue_);
    }
}

float Slider::valueToX(float v) const {
    float t = (maxValue_ > minValue_)
                  ? (v - minValue_) / (maxValue_ - minValue_)
                  : 0.f;
    return track_.getPosition().x + t * width_;
}

float Slider::xToValue(float x) const {
    float t = (x - track_.getPosition().x) / width_;
    t = std::clamp(t, 0.f, 1.f);
    return minValue_ + t * (maxValue_ - minValue_);
}

void Slider::updateVisuals() {
    float knobX = valueToX(value_);
    knob_.setPosition({knobX - KNOB_RADIUS,
                       track_.getPosition().y + TRACK_HEIGHT * 0.5f - KNOB_RADIUS});

    // Заполненная часть от левого края до бегунка
    float fillW = knobX - track_.getPosition().x;
    fill_.setSize({fillW, TRACK_HEIGHT});

    // Отображение значения
    std::wostringstream oss;
    oss << std::fixed << std::setprecision(step_ > 0.f && step_ < 1.f ? 1 : 0)
        << value_;
    valueText_.setString(oss.str());
}

void Slider::setValue(float v) {
    value_ = v;
    clampValue();
    updateVisuals();
    if (onChange_) onChange_(value_);
}

void Slider::setPosition(sf::Vector2f p) {
    position_ = p;
    layout();
    updateVisuals();
}

void Slider::setLabel(const std::wstring& text) {
    labelText_.setString(text);
}

void Slider::handleEvent(const sf::Event& event, const sf::RenderWindow&) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        sf::Vector2f m(static_cast<float>(mb->position.x),
                       static_cast<float>(mb->position.y));
        if (mb->button == sf::Mouse::Button::Left && hitArea().contains(m)) {
            dragging_ = true;
            setValue(xToValue(m.x));
        }
    }
    else if (const auto* mm = event.getIf<sf::Event::MouseMoved>()) {
        if (dragging_) {
            sf::Vector2f m(static_cast<float>(mm->position.x),
                           static_cast<float>(mm->position.y));
            setValue(xToValue(m.x));
        }
    }
    else if (const auto* mb = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (mb->button == sf::Mouse::Button::Left)
            dragging_ = false;
    }
}

sf::FloatRect Slider::hitArea() const {
    // Немного расширяем область по вертикали, чтобы кликать было удобно
    sf::FloatRect tr = track_.getGlobalBounds();
    return sf::FloatRect({tr.position.x - KNOB_RADIUS, position_.y - 10.f},
                         {tr.size.x + KNOB_RADIUS * 2.f, 30.f});
}

void Slider::draw(sf::RenderWindow& window) {
    window.draw(labelText_);
    window.draw(track_);
    window.draw(fill_);
    window.draw(knob_);
    window.draw(valueText_);
}