#include "UI.h"

#include "Config.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

namespace {
const wchar_t* kLabels[5] = {
    L"\u03BB \u0443\u0442\u0440\u043E",
    L"\u03BB \u0434\u0435\u043D\u044C",
    L"\u03BB \u0432\u0435\u0447\u0435\u0440",
    L"\u03BC",
    L"N",
};

std::optional<double> parsePositive(const std::string& raw) {
    if (raw.empty())
        return std::nullopt;
    std::string s = raw;
    for (char& c : s) {
        if (c == ',')
            c = '.';
    }
    try {
        size_t used = 0;
        const double v = std::stod(s, &used);
        if (used != s.size() || !(v > 0.0))
            return std::nullopt;
        return v;
    } catch (...) {
        return std::nullopt;
    }
}

std::wstring formatMinutes(double v) {
    std::wostringstream os;
    os << std::fixed << std::setprecision(1) << v;
    return os.str();
}

void drawRounded(sf::RenderWindow& window, sf::Vector2f pos, sf::Vector2f size, float radius, sf::Color fill) {
    radius = std::min(radius, std::min(size.x, size.y) * 0.5f);
    sf::CircleShape corner(radius);
    corner.setPointCount(28);
    corner.setFillColor(fill);

    sf::RectangleShape horizontal({size.x - radius * 2.f, size.y});
    horizontal.setPosition({pos.x + radius, pos.y});
    horizontal.setFillColor(fill);

    sf::RectangleShape vertical({size.x, size.y - radius * 2.f});
    vertical.setPosition({pos.x, pos.y + radius});
    vertical.setFillColor(fill);

    window.draw(horizontal);
    window.draw(vertical);
    corner.setPosition(pos);
    window.draw(corner);
    corner.setPosition({pos.x + size.x - radius * 2.f, pos.y});
    window.draw(corner);
    corner.setPosition({pos.x, pos.y + size.y - radius * 2.f});
    window.draw(corner);
    corner.setPosition({pos.x + size.x - radius * 2.f, pos.y + size.y - radius * 2.f});
    window.draw(corner);
}
}  // namespace

UI::UI(sf::Font& font)
    : font_(font),
      topPanel_(sf::Vector2f(cfg::TOP_PANEL_W, cfg::TOP_PANEL_H)),
      checkbox_(sf::Vector2f(20, 20)),
      checkMark_(sf::Vector2f(14, 14)),
      runButton_(sf::Vector2f(230, 64)),
      textTerminal_(font, L"Конечная", 18),
      textRun_(font, L"Запустить симуляцию", 20),
      resultText_(font, L"", 16),
      dayPartText_(font, L"Время суток: —", 18),
      labels_{
          sf::Text(font, kLabels[0], 18),
          sf::Text(font, kLabels[1], 18),
          sf::Text(font, kLabels[2], 18),
          sf::Text(font, kLabels[3], 18),
          sf::Text(font, kLabels[4], 18),
      },
      values_{
          sf::Text(font, "", 16),
          sf::Text(font, "", 16),
          sf::Text(font, "", 16),
          sf::Text(font, "", 16),
          sf::Text(font, "", 16),
      } {
    texts_[0] = "2";
    texts_[1] = "1";
    texts_[2] = "1.5";
    texts_[3] = "8";
    texts_[4] = "10";

    for (int i = 0; i < 5; ++i)
        fields_[i].setSize({90.f, 28.f});

    layout();
    updateFieldStrings();

    topPanel_.setFillColor(cfg::PANEL_BG);
    topPanel_.setOutlineThickness(1);
    topPanel_.setOutlineColor(cfg::OUTLINE);

    for (auto& field : fields_) {
        field.setFillColor(sf::Color::White);
        field.setOutlineThickness(1);
        field.setOutlineColor(sf::Color::Black);
    }

    checkbox_.setFillColor(sf::Color::White);
    checkbox_.setOutlineThickness(1);
    checkbox_.setOutlineColor(sf::Color::Black);
    checkMark_.setFillColor(sf::Color::Black);

    runButton_.setFillColor(sf::Color::White);
    runButton_.setOutlineThickness(2);
    runButton_.setOutlineColor(cfg::GREEN);

    for (auto& label : labels_)
        label.setFillColor(sf::Color::Black);
    for (auto& value : values_)
        value.setFillColor(sf::Color::Black);
    textTerminal_.setFillColor(sf::Color::Black);
    textRun_.setFillColor(sf::Color(0, 140, 0));
    resultText_.setFillColor(sf::Color::Black);
    dayPartText_.setFillColor(sf::Color::Black);
}

void UI::layout() {
    topPanel_.setPosition({cfg::TOP_PANEL_X, cfg::TOP_PANEL_Y});
    for (int i = 0; i < 5; ++i) {
        const float y = 48.f + static_cast<float>(i) * 40.f;
        labels_[i].setPosition({40.f, y});
        fields_[i].setPosition({130.f, y});
        values_[i].setPosition({136.f, y + 4.f});
    }
    checkbox_.setPosition({40.f, 252.f});
    checkMark_.setPosition({43.f, 255.f});
    textTerminal_.setPosition({70.f, 250.f});
    runButton_.setPosition({500.f, 48.f});
    textRun_.setPosition({518.f, 66.f});
    resultText_.setPosition({420.f, 130.f});
    dayPartText_.setPosition({420.f, 250.f});
}

void UI::updateFieldStrings() {
    for (int i = 0; i < 5; ++i)
        values_[i].setString(texts_[i]);
}

void UI::handleEvent(const sf::Event& event, const sf::RenderWindow&) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button != sf::Mouse::Button::Left)
            return;
        const sf::Vector2f mouse(static_cast<float>(mb->position.x), static_cast<float>(mb->position.y));
        activeField_ = -1;
        for (int i = 0; i < 5; ++i) {
            if (fields_[i].getGlobalBounds().contains(mouse))
                activeField_ = i;
        }
        if (checkbox_.getGlobalBounds().contains(mouse))
            terminalChecked_ = !terminalChecked_;
        if (runButton_.getGlobalBounds().contains(mouse))
            runPressed_ = true;
    }

    if (const auto* te = event.getIf<sf::Event::TextEntered>()) {
        if (activeField_ < 0)
            return;
        std::string& target = texts_[activeField_];
        const auto ch = static_cast<char32_t>(te->unicode);
        if (ch == 8) {
            if (!target.empty())
                target.pop_back();
        } else if ((ch >= '0' && ch <= '9') || ch == '.' || ch == ',') {
            if (target.size() < 8)
                target += static_cast<char>(ch);
        }
        updateFieldStrings();
    }
}

std::optional<SimParams> UI::readParams() const {
    SimParams params;
    const auto morning = parsePositive(texts_[0]);
    const auto day = parsePositive(texts_[1]);
    const auto evening = parsePositive(texts_[2]);
    const auto taxi = parsePositive(texts_[3]);
    const auto n = parsePositive(texts_[4]);
    if (!morning || !day || !evening || !taxi || !n)
        return std::nullopt;

    params.morningPass = *morning;
    params.dayPass = *day;
    params.eveningPass = *evening;
    params.morningTaxi = *taxi;
    params.dayTaxi = *taxi;
    params.eveningTaxi = *taxi;
    params.isTerminal = terminalChecked_;
    params.nTarget = static_cast<int>(*n);
    if (params.nTarget < 1)
        return std::nullopt;
    return params;
}

void UI::showResult(const SimResult& result) {
    std::wostringstream os;
    os << std::fixed << std::setprecision(1);
    os << L"Среднее пребывание: " << result.avgWaitMin << L" мин\n";
    os << L"Очередь средняя / макс.: " << result.avgQueueAtTaxi << L" / " << result.maxQueueAtTaxi << L"\n";
    os << L"Пришло / уехало / рейсов: " << result.passengers << L" / " << result.served << L" / " << result.taxis << L"\n";
    if (result.recommendedInterval < 0)
        os << L"Интервал для N: не найден (1–30 мин)";
    else
        os << L"Достаточный интервал: " << formatMinutes(result.recommendedInterval) << L" мин";
    resultText_.setString(os.str());
}

void UI::setModelTime(double timeMin) {
    const double x = std::fmod(std::max(timeMin, 0.0), Simulation::kDayLength);
    const wchar_t* part = L"вечер";
    if (x < Simulation::kMorning)
        part = L"утро";
    else if (x < Simulation::kMorning + Simulation::kDay)
        part = L"день";
    dayPartText_.setString(std::wstring(L"Время суток: ") + part);
}

void UI::showMessage(const std::wstring& text) {
    resultText_.setString(text);
}

void UI::setRunning(bool running) {
    if (running_ == running)
        return;
    running_ = running;
    if (running_) {
        textRun_.setString(L"Остановить");
        textRun_.setPosition({560.f, 66.f});
        textRun_.setFillColor(cfg::RED);
    } else {
        textRun_.setString(L"Запустить симуляцию");
        textRun_.setPosition({518.f, 66.f});
        textRun_.setFillColor(sf::Color(0, 140, 0));
    }
}

void UI::draw(sf::RenderWindow& window) {
    window.draw(topPanel_);
    for (int i = 0; i < 5; ++i) {
        if (i == activeField_)
            fields_[i].setOutlineColor(cfg::GREEN);
        else
            fields_[i].setOutlineColor(sf::Color::Black);
        window.draw(fields_[i]);
        window.draw(labels_[i]);
        window.draw(values_[i]);
    }
    window.draw(checkbox_);
    if (terminalChecked_)
        window.draw(checkMark_);
    window.draw(textTerminal_);
    const sf::Vector2f buttonPos = runButton_.getPosition();
    const sf::Vector2f buttonSize = runButton_.getSize();
    const sf::Color accent = running_ ? cfg::RED : cfg::GREEN;
    drawRounded(window, {buttonPos.x + 2.f, buttonPos.y + 6.f}, buttonSize, 22.f, sf::Color(accent.r, accent.g, accent.b, 55));
    drawRounded(window, {buttonPos.x - 2.f, buttonPos.y - 2.f}, {buttonSize.x + 4.f, buttonSize.y + 4.f}, 24.f, accent);
    drawRounded(window, buttonPos, buttonSize, 22.f, sf::Color(248, 255, 248));

    sf::CircleShape gloss(1.f);
    gloss.setPointCount(32);
    gloss.setScale({buttonSize.x * 0.36f, 11.f});
    gloss.setFillColor(sf::Color(255, 255, 255, 190));
    gloss.setPosition({buttonPos.x + 28.f, buttonPos.y + 8.f});
    window.draw(gloss);

    window.draw(textRun_);
    window.draw(resultText_);
    window.draw(dayPartText_);
}
