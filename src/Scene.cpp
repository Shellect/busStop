#include "Scene.h"

#include "Config.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <string>

namespace {
constexpr float kMinutesPerSecond = 24.f;
constexpr int kMaxVisible = 8;
constexpr float kPersonH = 92.f;
constexpr float kBusH = 78.f;
}

namespace {
bool loadRepeat(std::optional<sf::Texture>& slot, const std::string& path, bool repeat) {
    sf::Texture texture;
    if (!texture.loadFromFile(path))
        return false;
    texture.setRepeated(repeat);
    slot = std::move(texture);
    return true;
}

}

Scene::Scene(sf::Font& font)
    : font_(font),
      panel_(sf::Vector2f(cfg::BOTTOM_PANEL_W, cfg::BOTTOM_PANEL_H)),
      clockText_(font, L"", 16),
      extraText_(font, L"", 18) {
    loadRepeat(passengerTex_, "passenger.png", false);
    loadRepeat(busTex_, "minibus.png", false);
    loadRepeat(signTex_, "stop_sign.png", false);
    loadRepeat(streetTex_, "street_bg.png", true);

    panel_.setPosition({cfg::BOTTOM_PANEL_X, cfg::BOTTOM_PANEL_Y});
    panel_.setFillColor(cfg::PANEL_BG);
    panel_.setOutlineThickness(1.f);
    panel_.setOutlineColor(cfg::OUTLINE);

    clockText_.setFillColor(sf::Color::Black);
    clockText_.setPosition({cfg::BOTTOM_PANEL_X + 16.f, cfg::BOTTOM_PANEL_Y + 12.f});
    extraText_.setFillColor(sf::Color::Black);
    extraText_.setPosition({cfg::BOTTOM_PANEL_X + 16.f, cfg::BOTTOM_PANEL_Y + 34.f});
}

void Scene::stop() {
    playing_ = false;
}

void Scene::setHistory(const std::vector<SimEvent>& history, double durationMin) {
    history_ = history;
    durationMin_ = std::max(durationMin, 1.0);
    timeMin_ = 0;
    playing_ = true;
}

void Scene::update(float dtSeconds) {
    if (!playing_)
        return;
    timeMin_ += static_cast<double>(dtSeconds) * kMinutesPerSecond;
    if (timeMin_ >= durationMin_) {
        timeMin_ = durationMin_;
        playing_ = false;
    }
}

int Scene::queueAt(double t) const {
    int q = 0;
    for (const SimEvent& e : history_) {
        if (e.timeMin > t)
            break;
        q = e.queueAfter;
    }
    return q;
}

const SimEvent* Scene::nextTaxi(double t) const {
    for (const SimEvent& e : history_) {
        if (e.type == EventType::Taxi && e.timeMin >= t)
            return &e;
    }
    return nullptr;
}

const SimEvent* Scene::prevTaxi(double t) const {
    const SimEvent* found = nullptr;
    for (const SimEvent& e : history_) {
        if (e.type == EventType::Taxi && e.timeMin <= t)
            found = &e;
        else if (e.timeMin > t)
            break;
    }
    return found;
}

void Scene::draw(sf::RenderWindow& window) {
    window.draw(panel_);

    const sf::Vector2f innerPos{cfg::BOTTOM_PANEL_X + 8.f, cfg::BOTTOM_PANEL_Y + 8.f};
    const sf::Vector2f innerSize{cfg::BOTTOM_PANEL_W - 16.f, cfg::BOTTOM_PANEL_H - 16.f};
    // В street_bg.png тротуар занимает строки 258–276 из 360, проезжая часть начинается с 282.
    const float streetScale = innerSize.y / 360.f;
    const float sidewalkFeetY = innerPos.y + 276.f * streetScale;
    const float roadWheelsY = innerPos.y + 300.f * streetScale;
    if (streetTex_) {
        const auto texSize = streetTex_->getSize();
        const float scale = streetScale;
        sf::Sprite street(*streetTex_);
        street.setScale({scale, scale});
        street.setTextureRect(sf::IntRect(
            {0, 0},
            {static_cast<int>(innerSize.x / scale), static_cast<int>(texSize.y)}));
        street.setPosition(innerPos);
        window.draw(street);
    }

    if (signTex_) {
        sf::Sprite sign(*signTex_);
        const auto size = signTex_->getSize();
        const float scale = 150.f / static_cast<float>(size.y);
        sign.setScale({scale, scale});
        sign.setPosition({cfg::BOTTOM_PANEL_X + 500.f, sidewalkFeetY - 150.f});
        window.draw(sign);
    }

    std::wostringstream clock;
    clock << L"Модельное время: " << std::fixed << std::setprecision(0) << timeMin_ << L" мин";
    clockText_.setString(clock.str());
    window.draw(clockText_);

    const int queue = queueAt(timeMin_);
    const int shown = std::min(queue, kMaxVisible);
    const float baseY = sidewalkFeetY - kPersonH;

    if (passengerTex_) {
        sf::Sprite person(*passengerTex_);
        const auto size = passengerTex_->getSize();
        const float scale = kPersonH / static_cast<float>(size.y);
        person.setScale({scale, scale});
        const float step = std::max(36.f, static_cast<float>(size.x) * scale * 0.38f);
        for (int i = 0; i < shown; ++i) {
            person.setPosition({cfg::BOTTOM_PANEL_X + 36.f + step * static_cast<float>(i), baseY});
            window.draw(person);
        }
    } else {
        sf::CircleShape dot(10.f);
        dot.setFillColor(sf::Color(40, 90, 160));
        for (int i = 0; i < shown; ++i) {
            dot.setPosition({cfg::BOTTOM_PANEL_X + 40.f + 28.f * static_cast<float>(i), baseY + 50.f});
            window.draw(dot);
        }
    }

    extraText_.setString(L"В очереди: " + std::to_wstring(queue));
    window.draw(extraText_);

    float busX = cfg::BOTTOM_PANEL_X + cfg::BOTTOM_PANEL_W + 20.f;
    const float stopX = cfg::BOTTOM_PANEL_X + 470.f;
    const SimEvent* upcoming = nextTaxi(timeMin_);
    const SimEvent* recent = prevTaxi(timeMin_);
    if (upcoming && upcoming->timeMin - timeMin_ < 3.0) {
        const float u = static_cast<float>((3.0 - (upcoming->timeMin - timeMin_)) / 3.0);
        busX = cfg::BOTTOM_PANEL_X + cfg::BOTTOM_PANEL_W - u * (cfg::BOTTOM_PANEL_W - 450.f);
    } else if (recent && timeMin_ - recent->timeMin < 1.5) {
        busX = stopX;
    }

    if (busTex_ && busX < cfg::BOTTOM_PANEL_X + cfg::BOTTOM_PANEL_W) {
        sf::Sprite bus(*busTex_);
        const auto size = busTex_->getSize();
        const float scale = kBusH / static_cast<float>(size.y);
        bus.setScale({scale, scale});
        bus.setPosition({busX, roadWheelsY - kBusH});
        window.draw(bus);
    } else if (!busTex_ && busX < cfg::BOTTOM_PANEL_X + cfg::BOTTOM_PANEL_W) {
        sf::RectangleShape body({120.f, 48.f});
        body.setPosition({busX, roadWheelsY - 48.f});
        body.setFillColor(cfg::YELLOW);
        window.draw(body);
    }
}
