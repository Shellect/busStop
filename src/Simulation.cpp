#include "Simulation.h"

#include <algorithm>
#include <cmath>
#include <queue>
#include <random>

namespace {

// Какое среднее действует в момент t.
// Сутки зациклены: если прогон длиннее 720 минут, утро наступает снова.
// fmod даёт остаток от деления, то есть положение внутри текущих суток.
double periodMean(double t, double morning, double day, double evening) {
    const double x = std::fmod(std::max(t, 0.0), Simulation::kDayLength);
    if (x < Simulation::kMorning)
        return morning;
    if (x < Simulation::kMorning + Simulation::kDay)
        return day;
    return evening;
}

// Сколько человек может забрать подъехавшая маршрутка.
// На конечной салон пустой: мест ровно capacity.
// На промежуточной занятость случайна. Берём нормальное распределение:
// чаще всего свободно около 35% салона, разброс — 20% вместимости.
// Нормальное распределение выдаёт дробные и даже отрицательные числа,
// поэтому округляем и обрезаем до отрезка [0, capacity].
int freeSeats(const SimParams& params, std::mt19937& rng) {
    if (params.isTerminal || params.capacity <= 0)
        return std::max(params.capacity, 0);

    const double mean = params.capacity * 0.35;
    const double sd = params.capacity * 0.20;
    std::normal_distribution<double> normal(mean, sd);
    const int seats = static_cast<int>(std::lround(normal(rng)));
    return std::clamp(seats, 0, params.capacity);
}

// Случайная пауза до следующего такого же события.
// Экспоненциальное распределение — стандартная модель «живого» потока:
// люди и маршрутки не ходят ровно по часам, а среднее при этом равно mean.
// В конструктор передаётся интенсивность (1/среднее), не само среднее.
// Нижняя граница 0.001 не даёт нулевому или отрицательному вводу
// уйти в бесконечную интенсивность.
double sampleGap(double mean, std::mt19937& rng) {
    const double safe = std::max(mean, 1e-3);
    std::exponential_distribution<double> exp(1.0 / safe);
    return exp(rng);
}

// Один прогон. Параметры не меняет.
// Очередь хранит не «объекты пассажиров», а моменты их прихода:
// больше о человеке для расчёта ожидания знать не нужно.
SimResult simulate(const SimParams& params) {
    SimResult result;
    if (params.durationMin <= 0 || params.capacity < 0)
        return result;

    // mt19937 — обычный генератор псевдослучайных чисел.
    // С одним и тем же seed последовательность пауз повторяется.
    std::mt19937 rng(params.seed);
    std::queue<double> waiting;

    // Среднее для пассажира и для маршрутки в зависимости от времени суток.
    auto passMean = [&](double t) {
        return periodMean(t, params.morningPass, params.dayPass, params.eveningPass);
    };
    auto taxiMean = [&](double t) {
        return periodMean(t, params.morningTaxi, params.dayTaxi, params.eveningTaxi);
    };

    // Календарь из двух будущих событий. Новое событие того же вида
    // планируем только когда обработали предыдущее.
    double nextPass = sampleGap(passMean(0), rng);
    double nextTaxi = sampleGap(taxiMean(0), rng);
    double waitSum = 0;          // Сумма ожиданий тех, кто уехал.
    long long queueSum = 0;      // Сумма длин очереди по всем рейсам.

    while (true) {
        // Ближайшее событие — то, у которого время меньше.
        // При равенстве сначала пассажир: он успевает встать в очередь
        // до посадки в маршрутку того же момента.
        const bool passFirst = nextPass <= nextTaxi;
        const double t = passFirst ? nextPass : nextTaxi;
        if (t >= params.durationMin)
            break;

        if (passFirst) {
            waiting.push(t);
            ++result.passengers;
            result.history.push_back(SimEvent{t, EventType::Passenger, static_cast<int>(waiting.size()), 0, 0});
            // Следующий пассажир придёт через новую случайную паузу.
            // Среднее берём уже в момент t: утро могло смениться днём.
            nextPass = t + sampleGap(passMean(t), rng);
            continue;
        }

        // Очередь смотрим ДО посадки. Именно это число сравнивают с N:
        // «сколько людей застала маршрутка».
        const int seats = freeSeats(params, rng);
        const int before = static_cast<int>(waiting.size());
        result.maxQueueAtTaxi = std::max(result.maxQueueAtTaxi, before);
        queueSum += before;
        ++result.taxis;

        // FIFO: садятся те, кто пришёл раньше. front — голова очереди.
        // Если мест меньше, чем людей, хвост остаётся ждать следующую.
        int boarded = 0;
        while (!waiting.empty() && boarded < seats) {
            const double arrived = waiting.front();
            waiting.pop();
            waitSum += t - arrived;     // Время ухода минус время прихода.
            ++boarded;
            ++result.served;
        }

        result.history.push_back(SimEvent{t, EventType::Taxi, static_cast<int>(waiting.size()), boarded, seats});
        nextTaxi = t + sampleGap(taxiMean(t), rng);
    }

    // Деление только если знаменатель не ноль.
    // Пустой день (никто не уехал или не было рейсов) оставляет средние нулями.
    if (result.served > 0)
        result.avgWaitMin = waitSum / result.served;
    if (result.taxis > 0)
        result.avgQueueAtTaxi = static_cast<double>(queueSum) / result.taxis;
    return result;
}

}  // namespace

// Сначала день с интервалом пользователя — это цифры на экране.
// Потом отдельно подбираем интервал. Копия params нужна, потому что
// подбор подменяет интервалы маршруток и не должен портить исходный набор.
SimResult Simulation::run(const SimParams& params) {
    SimResult result = simulate(params);
    SimParams search = params;
    result.recommendedInterval = requiredIntervalForN(search);
    return result;
}

// Ищем максимальный допустимый интервал.
// Идём от частых рейсов к редким и запоминаем последний, который ещё уложился в N.
// Последний подходящий и есть самый редкий: дальше очередь уже выше порога
// либо шаг закончился на 30 минутах.
// Один и тот же seed у всех шагов, иначе сравнение интервалов
// смешивалось бы с разной случайностью.
// Если не подошёл ни один шаг, best остаётся -1.
double Simulation::requiredIntervalForN(SimParams params) {
    double best = -1;
    for (int step = 1; step <= 60; ++step) {
        const double interval = step * 0.5;
        params.morningTaxi = interval;
        params.dayTaxi = interval;
        params.eveningTaxi = interval;
        const SimResult trial = simulate(params);
        if (trial.maxQueueAtTaxi <= params.nTarget)
            best = interval;
    }
    return best;
}
