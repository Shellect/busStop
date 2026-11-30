cmake_minimum_required(VERSION 3.16)

project(BusStop
    VERSION 1.0.0
    DESCRIPTION "Имитационная модель остановки маршрутных такси"
    LANGUAGES CXX
    )

# --- Стандарт C++ --------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Пути проекта --------------------------------------------------------
set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(RES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resources")

if(NOT EXISTS "${SRC_DIR}/main.cpp")
    message(FATAL_ERROR "Не найден ${SRC_DIR}/main.cpp. Проверьте структуру проекта.")
endif()

# --- Политики для чистого вывода ----------------------------------------
if(POLICY CMP0077)
    cmake_policy(SET CMP0077 NEW)
endif()

include(FetchContent)

# Отключаем лишний вывод при скачивании
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.1.0
    GIT_SHALLOW    ON
    EXCLUDE_FROM_ALL
    SYSTEM
)

FetchContent_MakeAvailable(SFML)

# --- Целевой исполняемый файл -------------------------------------------
add_executable(bus_stop
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/UI.cpp
    ${SRC_DIR}/Slider.cpp
    ${SRC_DIR}/Scene.cpp
    ${SRC_DIR}/Simulation.cpp
)

# Заголовки лежат в src/ — добавляем в include-путь
target_include_directories(bus_stop PRIVATE
    ${SRC_DIR}
)

target_link_libraries(bus_stop PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

# --- Копирование ресурсов рядом с бинарником ----------------------------
# Копируем ВСЁ содержимое resources/ в каталог сборки, чтобы
# программа могла открывать "arial.ttf" по относительному пути.
if(EXISTS "${RES_DIR}")
    add_custom_command(TARGET bus_stop POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${RES_DIR}"
            "$<TARGET_FILE_DIR:bus_stop>"
        COMMENT "Копирование ресурсов в каталог сборки"
    )
else()
    message(WARNING "Каталог resources/ не найден — шрифт нужно положить рядом с бинарником вручную.")
endif()

# --- Флаги компилятора ---------------------------------------------------
if(MSVC)
    target_compile_options(bus_stop PRIVATE /W4 /utf-8)
    set_target_properties(bus_stop PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
else()
    target_compile_options(bus_stop PRIVATE -Wall -Wextra -Wpedantic)
endif()

