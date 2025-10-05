# Минимальная требуемая версия CMake
cmake_minimum_required(VERSION 3.16)

# Название проекта и версия
project(Stopwatch VERSION 1.0 LANGUAGES CXX)

# Установка стандарта C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включение автоматической обработки Qt (MOC, UIC, RCC)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Поиск необходимых компонентов Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Список исходных файлов
set(SOURCES
    main.cpp
    mainwindow.cpp
    stopwatch.cpp
)

# Список заголовочных файлов
set(HEADERS
    mainwindow.h
    stopwatch.h
)

# Список UI форм
set(FORMS
    mainwindow.ui
)

# Создание исполняемого файла
add_executable(Stopwatch
    ${SOURCES}
    ${HEADERS}
    ${FORMS}
)

# Подключение Qt библиотек
target_link_libraries(Stopwatch PRIVATE
    Qt6::Widgets
)

# Установка свойств для Windows и macOS
set_target_properties(Stopwatch PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
