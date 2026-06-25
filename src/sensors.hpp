#pragma once
#include <iostream>
#include <string.h>
#include <vector>
#include <fstream>
#include <iomanip>

// Структура точки
struct Point
{
    double x;
    double y;
};

// Структура сенсора
struct Sensor
{
    std::string name;   // Имя сенсора
    Point coords;       // Координаты
    double a;           // Угол прихода волны
    double d;           // СКО ошибки
};

// Класс для работы с сенсорами
class Sensors
{
    std::vector<Sensor> sensors;
    double X, Y;

public:
    std::vector<Sensor> getSensors();           // Получить вектор сенсоров
    void getSize(Point &P);                     // Получить размер области
    int getAmount();                            // Получить количество сенсоров
    void LoadSensors(const std::string &filename); // Загрузить сенсоры из файла
    void SaveCoords(const std::string &filename);  // Сохранить координаты
};