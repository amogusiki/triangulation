#pragma once
#include "sensors.hpp"
#include <vector>
#include <cmath>

// Структура точки вероятности
struct ProbPoint
{
    Point coords;   // Координаты точки
    double prob;    // Значение вероятности
};

// Класс для вероятностных вычислений
class ProbabilisticCalculations
{
    std::vector<std::vector<ProbPoint>> grid; // Сетка вероятностей

public:
    double ProbabilityFunction(double d, double s);                    // Функция правдоподобия
    void MakeGrid(const std::string &filename, int N);               // Создание сетки
    void CalculateProbability(std::vector<Sensor> sources);          // Расчет вероятностей
    void SaveMaxProbability(const std::string &filename);            // Сохранение максимума
    void SaveProbability(const std::string &filename);               // Сохранение всей сетки
    void Test(int i, int j);                                         // Тестовая функция
};