#include "prob.hpp"

// Функция правдоподобия (Гауссовское распределение)
double ProbabilisticCalculations::ProbabilityFunction(double d, double s)
{
    double P = exp((-d * d) / (2 * s*s));
    return P;
}

// Создание сетки на основе точек прямой триангуляции
void ProbabilisticCalculations::MakeGrid(const std::string &filename, int N)
{
    std::vector<Point> DirectPoints;
    std::ifstream data(filename);
    if (!data)
    {
        std::cerr << "Couldn't open: " << filename << std::endl;
        return;
    }

    // Чтение точек прямой триангуляции
    Point DirectPoint;
    int i=0;
    while(data>>DirectPoint.x && data>>DirectPoint.y){
        DirectPoints.push_back(DirectPoint);
        i++;
    }

    // Поиск минимальных и максимальных координат
    Point Max, Min;
    Max.x = DirectPoints[0].x; Max.y = DirectPoints[0].y; Min.x = DirectPoints[0].x; Min.y = DirectPoints[0].y;

    for(int i=1; i<DirectPoints.size();i++){
        if(DirectPoints[i].x>Max.x){
            Max.x=DirectPoints[i].x;
        }
        if(DirectPoints[i].y>Max.y){
            Max.y=DirectPoints[i].y;
        }
        if(DirectPoints[i].x<Min.x){
            Min.x=DirectPoints[i].x;
        }
        if(DirectPoints[i].y<Min.y){
            Min.y=DirectPoints[i].y;
        }
    }
    Point size;
    size.x = Max.x - Min.x; size.y = Max.y - Min.y;

    // Начальная точка сетки
    Point P0;
    P0.x = Min.x - 2*size.x;
    P0.y = Min.y - 2*size.y;

    // Шаг сетки
    float dx = 5*size.x / N;
    float dy = 5*size.y / N;
    Point P;
    P.x = P0.x;
    P.y = P0.y;
    ProbPoint PP;
    std::vector<ProbPoint> points;
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            PP.coords.x = P.x;
            PP.coords.y = P.y;
            PP.prob = 1.0;
            points.push_back(PP);
            P.x += dx;
        }
        grid.push_back(points);
        points.clear();
        P.x = P0.x;
        P.y += dy;
    }
}

// Расчет вероятностей для всех точек сетки
void ProbabilisticCalculations::CalculateProbability(std::vector<Sensor> sources)
{
    double a, dx, dy;
    for (int j = 0; j < grid[0].size(); j++)
    {
        for (int i = 0; i < grid[0].size(); i++)
        {
            for (int k = 0; k < sources.size(); k++)
            {
                // Расчет угла до сенсора
                dx = grid[j][i].coords.x - sources[k].coords.x;
                dy = grid[j][i].coords.y - sources[k].coords.y;
                a = atan2(dy, dx);
                // Перемножение вероятностей от всех сенсоров
                grid[j][i].prob *= ProbabilityFunction(a - sources[k].a, sources[k].d);
            }
        }
    }
}

// Сохранение точки с максимальной вероятностью
void ProbabilisticCalculations::SaveMaxProbability(const std::string &filename)
{
    Point coords = grid[0][0].coords;
    double maxp = grid[0][0].prob;
    for (int j = 0; j < grid[0].size(); j++)
    {
        for (int i = 1; i < grid[0].size(); i++)
        {
            if (grid[j][i].prob > maxp)
            {
                maxp = grid[j][i].prob;
                coords = grid[j][i].coords;
            }
        }
    }
    std::ofstream out(filename);
    out << std::fixed << std::setprecision(15);
    out << coords.x << " " << coords.y << std::endl;
    out << maxp;
    out.close();
}

// Сохранение всей матрицы вероятностей
void ProbabilisticCalculations::SaveProbability(const std::string &filename)
{
    std::ofstream out(filename);
    out << std::fixed << std::setprecision(15);
    for (int j = 0; j < grid[0].size(); j++)
    {
        for (int i = 0; i < grid[0].size(); i++)
        {
            out << grid[i][j].prob << " ";
        }
        out << std::endl;
    }
    out.close();
}

// Тестовая функция
void ProbabilisticCalculations::Test(int i, int j)
{
    std::cout << grid[j][i].coords.x << " " << grid[j][i].coords.y << std::endl;
}