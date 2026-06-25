# Поиск Google Test
find_package(GTest REQUIRED)

# Подключаем директории Google Test
include_directories(${GTEST_INCLUDE_DIRS})

# Путь к исходникам
set(SOURCE_DIR ${CMAKE_SOURCE_DIR}/src)

# Исходные файлы программы (переиспользуем из корневого CMake)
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

# Создаем исполняемый файл для тестов
add_executable(test_triangulation 
    ${CMAKE_CURRENT_SOURCE_DIR}/test_triangulation.cpp
    ${SOURCES}
    ${HEADERS}
)

# Добавляем пути для поиска заголовков
target_include_directories(test_triangulation PRIVATE 
    ${SOURCE_DIR}
    ${GTEST_INCLUDE_DIRS}
)

# Линкуем с Google Test
target_link_libraries(test_triangulation 
    ${GTEST_LIBRARIES} 
    pthread
)

# Добавляем тест в CTest (для запуска через make test)
add_test(NAME TriangulationTests COMMAND test_triangulation)

# Опции сборки для тестов
set_target_properties(test_triangulation PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
)

# Для отладки (опционально)
# message(STATUS "Test source: ${CMAKE_CURRENT_SOURCE_DIR}/test_triangulation.cpp")
# message(STATUS "Test include: ${SOURCE_DIR}")