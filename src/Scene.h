#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

#include "Simulation.h"

class Scene {
public:
    explicit Scene(sf::Font& font);

    void setHistory(const std::vector<SimEvent>& history, double durationMin);
    void stop();
    bool isPlaying() const { return playing_; }
    void update(float dtSeconds);
    void draw(sf::RenderWindow& window);
    double timeMin() const { return timeMin_; }

private:
    sf::Font& font_;
    std::optional<sf::Texture> passengerTex_;
    std::optional<sf::Texture> busTex_;
    std::optional<sf::Texture> signTex_;
    std::optional<sf::Texture> streetTex_;
    std::vector<SimEvent> history_;
    double durationMin_ = 720.0;
    double timeMin_ = 0;
    bool playing_ = false;

    sf::RectangleShape panel_;
    sf::Text clockText_;
    sf::Text extraText_;

    int queueAt(double t) const;
    const SimEvent* nextTaxi(double t) const;
    const SimEvent* prevTaxi(double t) const;
};
