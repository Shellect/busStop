#include "UI.h"
#include "Config.h"

UI::UI(sf::Font &font)
    : font_(font),
      topPanel_(sf::Vector2f(cfg::TOP_PANEL_W, cfg::TOP_PANEL_H)),
      inputMorning_(sf::Vector2f(40, 20)),
      inputDay_(sf::Vector2f(40, 20)),
      inputEvening_(sf::Vector2f(40, 20)),
      checkbox_(sf::Vector2f(20, 20)),
      checkMarkBox_(sf::Vector2f(14, 14)),
      runButton_(sf::Vector2f(250, 80)),
      textMorning_(font, L"Человек в минуту утром", 18),
      textDay_(font, L"Человек в минуту днем", 18),
      textEvening_(font, L"Человек в минуту вечером", 18),
      textTerminal_(font, L"Конечная", 18),
      textRun_(font, L"Запустить\nсимуляцию", 20),
      valueMorning_(font, "", 16),
      valueDay_(font, "", 16),
      valueEvening_(font, "", 16),
      sliderMorning_(font, 0.5f, 5.0f, 2.0f, 0.1f,
                     {420.f, 100.f}, 200.f,
                     L"Пассажиры утром (чел/мин)"),
      sliderDay_(font, 0.5f, 10.0f, 5.0f, 0.1f,
                 {420.f, 160.f}, 200.f,
                 L"Пассажиры днём (чел/мин)"),
      sliderEvening_(font, 0.5f, 5.0f, 2.5f, 0.1f,
                     {420.f, 220.f}, 200.f,
                     L"Пассажиры вечером (чел/мин)")
{
    layout();

    topPanel_.setFillColor(cfg::PANEL_BG);
    topPanel_.setOutlineThickness(1);
    topPanel_.setOutlineColor(cfg::OUTLINE);

    for (auto *r : {&inputMorning_, &inputDay_, &inputEvening_})
    {
        r->setFillColor(sf::Color::White);
        r->setOutlineThickness(1);
        r->setOutlineColor(sf::Color::Black);
    }

    checkbox_.setFillColor(sf::Color::White);
    checkbox_.setOutlineThickness(1);
    checkbox_.setOutlineColor(sf::Color::Black);

    checkMarkBox_.setFillColor(sf::Color::Black);

    runButton_.setFillColor(sf::Color::White);
    runButton_.setOutlineThickness(2);
    runButton_.setOutlineColor(cfg::GREEN);

    for (auto *t : {&textMorning_, &textDay_, &textEvening_, &textTerminal_})
        t->setFillColor(sf::Color::Black);
    textRun_.setFillColor(sf::Color(0, 180, 0));
    for (auto *t : {&valueMorning_, &valueDay_, &valueEvening_})
        t->setFillColor(sf::Color::Black);
}

void UI::layout()
{
    topPanel_.setPosition({cfg::TOP_PANEL_X, cfg::TOP_PANEL_Y});
    inputMorning_.setPosition({650, 80});
    inputDay_.setPosition({650, 120});
    inputEvening_.setPosition({650, 160});
    checkbox_.setPosition({100, 220});
    checkMarkBox_.setPosition({103, 223});
    runButton_.setPosition({440, 190});

    textMorning_.setPosition({420, 78});
    textDay_.setPosition({420, 118});
    textEvening_.setPosition({420, 158});
    textTerminal_.setPosition({130, 220});
    textRun_.setPosition({480, 205});

    valueMorning_.setPosition({655, 82});
    valueDay_.setPosition({655, 122});
    valueEvening_.setPosition({655, 162});
}

void UI::handleEvent(const sf::Event &event, const sf::RenderWindow &window)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse(static_cast<float>(mb->position.x),
                           static_cast<float>(mb->position.y));

        // Клик по полям ввода
        if (inputMorning_.getGlobalBounds().contains(mouse))
            activeField_ = 0;
        else if (inputDay_.getGlobalBounds().contains(mouse))
            activeField_ = 1;
        else if (inputEvening_.getGlobalBounds().contains(mouse))
            activeField_ = 2;
        else
            activeField_ = -1;

        // Чекбокс
        if (checkbox_.getGlobalBounds().contains(mouse))
            terminalChecked_ = !terminalChecked_;

        // Кнопка запуска
        if (runButton_.getGlobalBounds().contains(mouse))
            runPressed_ = true;
    }

    if (const auto *te = event.getIf<sf::Event::TextEntered>())
    {
        if (activeField_ < 0)
            return;
        std::string *target = nullptr;
        if (activeField_ == 0)
            target = &morning_;
        else if (activeField_ == 1)
            target = &day_;
        else
            target = &evening_;
        if (!target)
            return;

        auto ch = static_cast<char32_t>(te->unicode);
        if (ch == 8)
        { // backspace
            if (!target->empty())
                target->pop_back();
        }
        else if (ch >= 32 && ch < 127 && target->size() < 10)
        {
            *target += static_cast<char>(ch);
        }
        updateTexts();
    }
}

void UI::updateTexts()
{
    valueMorning_.setString(morning_);
    valueDay_.setString(day_);
    valueEvening_.setString(evening_);
}

void UI::draw(sf::RenderWindow &window)
{
    window.draw(topPanel_);
    window.draw(inputMorning_);
    window.draw(inputDay_);
    window.draw(inputEvening_);
    window.draw(checkbox_);
    if (terminalChecked_)
        window.draw(checkMarkBox_);
    window.draw(runButton_);

    window.draw(textMorning_);
    window.draw(textDay_);
    window.draw(textEvening_);
    window.draw(textTerminal_);
    window.draw(textRun_);

    window.draw(valueMorning_);
    window.draw(valueDay_);
    window.draw(valueEvening_);
}