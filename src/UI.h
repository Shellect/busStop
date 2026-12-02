#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

#include "Simulation.h"

class UI {
public:
    explicit UI(sf::Font& font);

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);

    bool isTerminal() const { return terminalChecked_; }
    bool isRunPressed() const { return runPressed_; }
    void resetRunFlag() { runPressed_ = false; }

    std::optional<SimParams> readParams() const;
    void showResult(const SimResult& result);
    void showMessage(const std::wstring& text);
    void setRunning(bool running);
    void setModelTime(double timeMin);

private:
    sf::Font& font_;

    sf::RectangleShape topPanel_;
    sf::RectangleShape fields_[5];
    sf::RectangleShape checkbox_;
    sf::RectangleShape checkMark_;
    sf::RectangleShape runButton_;

    sf::Text labels_[5];
    sf::Text values_[5];
    sf::Text textTerminal_;
    sf::Text textRun_;
    sf::Text resultText_;
    sf::Text dayPartText_;

    std::string texts_[5];
    bool terminalChecked_ = false;
    bool runPressed_ = false;
    bool running_ = false;
    int activeField_ = -1;

    void layout();
    void updateFieldStrings();
};
