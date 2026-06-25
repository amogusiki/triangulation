#include "sensors.hpp"

// Загрузка сенсоров из файла
void Sensors::LoadSensors(const std::string &filename)
{
    std::ifstream data(filename);
    if (!data)
    {
        std::cerr << "Couldn't open: " << filename << std::endl;
        return;
    }

    int amount;
    data >> X;      // Ширина области
    data >> Y;      // Высота области
    data >> amount; // Количество сенсоров

    Sensor S;
    for (int i = 0; i < amount; i++)
    {
        data >> S.name;                 // Имя сенсора
        data >> S.coords.x >> S.coords.y; // Координаты
        data >> S.a;                    // Угол
        data >> S.d;                    // СКО
        sensors.push_back(S);
    }
    data.close();
}

// Сохранение координат (заглушка)
void Sensors::SaveCoords(const std::string &filename)
{
    Point S;
    S.x = 5.0;
    S.y = 6.0;
    std::ofstream out;
    out.open(filename);
    out << std::setprecision(16);
    out << S.x << std::endl;
    out.close();
}

// Получить вектор сенсоров
std::vector<Sensor> Sensors::getSensors()
{
    return sensors;
}

// Получить размер области
void Sensors::getSize(Point &P)
{
    P.x = X;
    P.y = Y;
}

// Получить количество сенсоров
int Sensors::getAmount(){
    return sensors.size();
}