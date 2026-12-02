# Имитационная модель «Остановка маршрутных такси»

Приложение считает работу остановки дискретно-событийной моделью и показывает очередь спрайтами. Расчёт в `src/Simulation` не зависит от SFML. Теория модели — в `theory.md`.

## Ввод

Средние интервалы в минутах:

- λ утро, λ день, λ вечер — между появлениями пассажиров;
- μ — между маршрутками, один интервал на все периоды;
- N — сколько людей на остановке ещё допустимо;
- флажок «Конечная».

Вместимость маршрутки по умолчанию 13 мест. Прогон длится 720 минут: утро 180, день 360, вечер 180.

## Вывод

- среднее время пребывания уехавших пассажиров;
- средняя и максимальная очередь в момент прихода маршрутки;
- сколько пассажиров пришло, уехало и сколько было рейсов;
- наибольший интервал маршруток от 0,5 до 30 минут с шагом 0,5, при котором максимальная очередь не выше N. Если такого нет, программа пишет, что интервал не найден.

## Допущения

- Интервалы пассажиров и маршруток экспоненциальные.
- На конечной маршрутка приходит пустой.
- На промежуточной число свободных мест — нормальное со средним `0.35·вместимость` и СКО `0.20·вместимость`, усечённое до `[0, вместимость]`.
- Посадка мгновенная, очередь FIFO, пассажиры не уходят.

## Зависимости

Общие для всех систем:

- компилятор C++17;
- CMake 3.28 или новее (это требование SFML 3.1);
- Git (CMake скачивает SFML при первой конфигурации).

SFML отдельно ставить не нужно.

### Windows

- Visual Studio 2022 или новее с компонентом «Разработка классических приложений на C++» (MSVC и Windows SDK);
- CMake: `cmake --version` в «x64 Native Tools Command Prompt»;
- Git for Windows.

### Linux (Debian, Ubuntu и близкие)

Заголовки, которые SFML собирает из исходников:

```bash
sudo apt update
sudo apt install -y \
    build-essential git cmake \
    libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
    libfreetype-dev libflac-dev libvorbis-dev \
    libgl1-mesa-dev libegl1-mesa-dev
```

Если `cmake --version` меньше 3.28, поставьте более новый CMake (Kitware APT, `snap install cmake --classic` или `pip install cmake`).

На Fedora пакеты те же по смыслу: `gcc-c++ cmake git`, `libXrandr-devel`, `libXcursor-devel`, `libXi-devel`, `systemd-devel`, `freetype-devel`, `flac-devel`, `libvorbis-devel`, `mesa-libGL-devel`, `mesa-libEGL-devel`.

### macOS

```bash
xcode-select --install
brew install cmake git
```

`brew install cmake` даёт версию новее 3.28.

## Сборка

Из корня проекта, одинаково на Windows, Linux и macOS:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -j
```

На Windows с генератором Visual Studio конфигурация задаётся вторым вызовом (`--config Release`), флаг `-DCMAKE_BUILD_TYPE` на неё не влияет.

Исполняемый файл:

- Linux и macOS: `./build/bus_stop`
- Windows, генератор Visual Studio: `build\Release\bus_stop.exe`

Рядом с программой CMake копирует `resources/`: `arial.ttf`, `passenger.png`, `minibus.png`, `stop_sign.png`, `street_bg.png`. Запускать нужно из каталога, где лежит этот набор, либо из него же после копирования.

Каталог `build/` в репозиторий не входит.

## Файлы

| Файл | Назначение |
|---|---|
| `src/Simulation.h`, `src/Simulation.cpp` | Модель, метрики, подбор интервала, журнал событий |
| `src/UI.h`, `src/UI.cpp` | Поля ввода и текст результатов |
| `src/Scene.h`, `src/Scene.cpp` | Нижняя панель: очередь и маршрутка по журналу |
| `src/main.cpp` | Окно и связь формы с моделью |
| `src/Config.h` | Размеры окна и цвета |
| `theory.md` | Теория очереди и распределений |
| `docs/` | Графики к `theory.md` |
| `resources/` | Шрифт и спрайты |
