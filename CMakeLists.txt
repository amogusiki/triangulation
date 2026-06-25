cmake_minimum_required(VERSION 3.10)
project(Triangulation)

# Настройка C++ стандарта
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Путь к исходникам
set(SOURCE_DIR ${CMAKE_SOURCE_DIR}/src)

# Исходные файлы программы
set(SOURCES
    ${SOURCE_DIR}/sensors.cpp
    ${SOURCE_DIR}/directcalc.cpp
    ${SOURCE_DIR}/prob.cpp
)

# Заголовочные файлы
set(HEADERS
    ${SOURCE_DIR}/sensors.hpp
    ${SOURCE_DIR}/directcalc.hpp
    ${SOURCE_DIR}/prob.hpp
)

# Основная программа
add_executable(triangulation 
    ${SOURCE_DIR}/main.cpp 
    ${SOURCES} 
    ${HEADERS}
)

# Добавляем папку src в пути поиска заголовков
target_include_directories(triangulation PRIVATE ${SOURCE_DIR})

# Опции сборки
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Подключаем тесты
add_subdirectory(tests)

# Для отладки (опционально)
# message(STATUS "Source directory: ${SOURCE_DIR}")
# message(STATUS "Sources: ${SOURCES}")