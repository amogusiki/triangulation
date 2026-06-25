#include "directcalc.hpp"
#include <iomanip>

// Расчет линий от сенсоров
void DirectCalculations::CalculateLines(std::vector<Sensor> sources, Point &size)
{
    Line l;
    double x1, x2, y1, y2;
    float s = size.x + size.y;
    for (int i = 0; i < sources.size(); i++)
    {
        x1 = sources[i].coords.x;
        y1 = sources[i].coords.y;
        x2 = x1 + s * cos(sources[i].a);
        y2 = y1 + s * sin(sources[i].a);

        // Коэффициенты уравнения прямой Ax + By + C = 0
        l.A = y1 - y2;
        l.B = x2 - x1;
        l.C = x1 * y2 - x2 * y1;

        lines.push_back(l);
    }
}

// Расчет точек пересечения линий
void DirectCalculations::CalculatePoints()
{
    Point P;
    double det;
    for (int i = 0; i < lines.size(); i++)
    {
        for (int j = 0; j < lines.size(); j++)
        {
            if (i < j)
            {
                // Определитель матрицы коэффициентов
                det = lines[i].A * lines[j].B - lines[j].A * lines[i].B;
                if (det < pow(10, -10))
                {
                    std::cerr << "Lines " << i << " and " << j << " are parallel" << std::endl;
                    return;
                }
                // Решение системы уравнений методом Крамера
                P.x = (lines[j].C * lines[i].B - lines[i].C * lines[j].B) / det;
                P.y = (lines[j].A * lines[i].C - lines[i].A * lines[j].C) / det;
                points.push_back(P);
            }
        }
    }
}

// Расчет итоговых координат (среднее арифметическое)
void DirectCalculations::CalculateCoords(std::vector<Sensor> sources)
{
    double x = 0.0, y = 0.0;
    for (int i = 0; i < points.size(); i++)
    {
        x += points[i].x;
        y += points[i].y;
    }
    Coords.x = x / points.size();
    Coords.y = y / points.size();
}

// Сохранение точек пересечения
void DirectCalculations::SavePoints(const std::string &filename)
{
    std::ofstream out(filename);
    out << std::fixed << std::setprecision(15);
    for (int i = 0; i < points.size(); i++)
    {
        out << points[i].x << " " << points[i].y << std::endl;
    }
    out.close();
}

// Сохранение коэффициентов линий
void DirectCalculations::SaveLines(const std::string &filename)
{
    std::ofstream out(filename);
    out << std::fixed << std::setprecision(15);
    for (int i = 0; i < lines.size(); i++)
    {
        out << lines[i].A << " " << lines[i].B << " " << lines[i].C << " " << std::endl;
    }
    out.close();
}

// Сохранение итоговых координат
void DirectCalculations::SaveCoords(const std::string &filename)
{
    std::ofstream out(filename);
    out << std::fixed << std::setprecision(15);
    out << Coords.x << " " << Coords.y << std::endl;
    out.close();
}