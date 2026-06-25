#include "sensors.hpp"
#include "directcalc.hpp"
#include "prob.hpp"
#include <string.h>

// Прямая триангуляция
void DirectTriangulation(Sensors &S)
{
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    DC.SaveLines("lines.txt");

    DC.CalculatePoints();
    DC.SavePoints("points.txt");

    DC.CalculateCoords(S.getSensors());
    DC.SaveCoords("dcoords.txt");

    std::cout << "Done with direct triangulation" << std::endl;
}

// Вероятностный метод
void ProbabilisticMethod(Sensors &S)
{
    ProbabilisticCalculations PC;
    Point size;
    S.getSize(size);

    PC.MakeGrid("points.txt", 1000);
    PC.CalculateProbability(S.getSensors());

    PC.SaveMaxProbability("pcoords.txt");
    PC.SaveProbability("prob.txt");

    std::cout << "Done with probabilistic calculations" << std::endl;
}

int main()
{
    Sensors S;
    S.LoadSensors("sensors.txt");
    DirectTriangulation(S);
    ProbabilisticMethod(S);
    return 0;
}