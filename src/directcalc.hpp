#pragma once
#include <vector>
#include <cmath>
#include "sensors.hpp"

// Структура линии
struct Line
{
    double A, B, C;
};

// Класс для вычислений прямой триангуляции
class DirectCalculations
{
    std::vector<Line> lines;    // Линии от сенсоров
    std::vector<Point> points;  // Точки пересечения
    Point Coords;               // Результирующие координаты

public:
    void CalculateLines(std::vector<Sensor> sources, Point &size); // Расчет линий
    void CalculatePoints();                                        // Расчет точек пересечения
    void CalculateCoords(std::vector<Sensor> sources);             // Расчет итоговых координат
    void SaveLines(const std::string &filename);                   // Сохранение линий
    void SavePoints(const std::string &filename);                  // Сохранение точек
    void SaveCoords(const std::string &filename);                  // Сохранение координат
};