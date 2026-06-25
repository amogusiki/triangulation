#include <gtest/gtest.h>
#include <fstream>
#include <cmath>
#include "sensors.hpp"
#include "directcalc.hpp"
#include "prob.hpp"

// Константы для сравнения с плавающей точкой
const double EPSILON = 1e-9;

class TriangulationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Создаем тестовые файлы с входными данными
        std::ofstream sensors("sensors.txt");
        sensors << "1280\n720\n3\n\nS1\n400 300\n0\n0.06\n\nS2\n400 200\n0.463647609000806\n0.06\n\nS3\n610 200\n1.570796326794896\n0.05\n";
        sensors.close();
    }

    void TearDown() override {
        // Очистка тестовых файлов
        std::remove("sensors.txt");
        std::remove("lines.txt");
        std::remove("points.txt");
        std::remove("dcoords.txt");
        std::remove("pcoords.txt");
        std::remove("prob.txt");
    }
};

// Тест 1: Загрузка сенсоров
TEST_F(TriangulationTest, LoadSensors) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    std::vector<Sensor> sensors = S.getSensors();
    
    // Проверка количества сенсоров
    ASSERT_EQ(sensors.size(), 3);
    
    // Проверка первого сенсора (S1)
    EXPECT_EQ(sensors[0].name, "S1");
    EXPECT_NEAR(sensors[0].coords.x, 400.0, EPSILON);
    EXPECT_NEAR(sensors[0].coords.y, 300.0, EPSILON);
    EXPECT_NEAR(sensors[0].a, 0.0, EPSILON);
    EXPECT_NEAR(sensors[0].d, 0.06, EPSILON);
    
    // Проверка второго сенсора (S2)
    EXPECT_EQ(sensors[1].name, "S2");
    EXPECT_NEAR(sensors[1].coords.x, 400.0, EPSILON);
    EXPECT_NEAR(sensors[1].coords.y, 200.0, EPSILON);
    EXPECT_NEAR(sensors[1].a, 0.463647609000806, EPSILON);
    EXPECT_NEAR(sensors[1].d, 0.06, EPSILON);
    
    // Проверка третьего сенсора (S3)
    EXPECT_EQ(sensors[2].name, "S3");
    EXPECT_NEAR(sensors[2].coords.x, 610.0, EPSILON);
    EXPECT_NEAR(sensors[2].coords.y, 200.0, EPSILON);
    EXPECT_NEAR(sensors[2].a, 1.570796326794896, EPSILON);
    EXPECT_NEAR(sensors[2].d, 0.05, EPSILON);
}

// Тест 2: Прямая триангуляция - расчет линий
TEST_F(TriangulationTest, DirectTriangulationLines) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    
    // Проверка что линии сохранены
    DC.SaveLines("lines.txt");
    
    std::ifstream lines("lines.txt");
    ASSERT_TRUE(lines.is_open());
    
    double A, B, C;
    int lineCount = 0;
    while (lines >> A >> B >> C) {
        lineCount++;
    }
    lines.close();
    
    EXPECT_EQ(lineCount, 3);
}

// Тест 3: Прямая триангуляция - точки пересечения
TEST_F(TriangulationTest, DirectTriangulationPoints) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    DC.CalculatePoints();
    DC.SavePoints("points.txt");
    
    // Чтение сохраненных точек
    std::ifstream points("points.txt");
    ASSERT_TRUE(points.is_open());
    
    std::vector<Point> pointData;
    double x, y;
    while (points >> x >> y) {
        pointData.push_back({x, y});
    }
    points.close();
    
    // Проверка количества точек (3 пары сенсоров = 3 точки)
    EXPECT_EQ(pointData.size(), 3);
    
    // Проверка первой точки (пересечение S1 и S2)
    EXPECT_NEAR(pointData[0].x, 600.0, EPSILON);
    EXPECT_NEAR(pointData[0].y, 300.0, EPSILON);
    
    // Проверка второй точки (пересечение S1 и S3)
    EXPECT_NEAR(pointData[1].x, 610.0, EPSILON);
    EXPECT_NEAR(pointData[1].y, 300.0, EPSILON);
    
    // Проверка третьей точки (пересечение S2 и S3)
    EXPECT_NEAR(pointData[2].x, 610.0, EPSILON);
    EXPECT_NEAR(pointData[2].y, 305.0, EPSILON);
}

// Тест 4: Прямая триангуляция - итоговые координаты
TEST_F(TriangulationTest, DirectTriangulationCoords) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    DC.CalculatePoints();
    DC.CalculateCoords(S.getSensors());
    DC.SaveCoords("dcoords.txt");
    
    // Чтение сохраненных координат
    std::ifstream coords("dcoords.txt");
    ASSERT_TRUE(coords.is_open());
    
    double x, y;
    coords >> x >> y;
    coords.close();
    
    // Ожидаемый результат из dcoords.txt
    EXPECT_NEAR(x, 606.666666666666856, EPSILON);
    EXPECT_NEAR(y, 301.666666666666686, EPSILON);
}

// Тест 5: Вероятностный метод - создание сетки
TEST_F(TriangulationTest, ProbabilisticGrid) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    DC.CalculatePoints();
    DC.SavePoints("points.txt");
    
    ProbabilisticCalculations PC;
    PC.MakeGrid("points.txt", 1000);
    
    // Проверяем что сетка создана (хотя бы один элемент)
    PC.Test(0, 0);
    // Проверка через сохранение вероятности
    PC.SaveProbability("prob.txt");
    
    std::ifstream prob("prob.txt");
    ASSERT_TRUE(prob.is_open());
    
    std::string line;
    int linesCount = 0;
    while (std::getline(prob, line)) {
        linesCount++;
    }
    prob.close();
    
    // Должно быть 1000 строк (N = 1000)
    EXPECT_EQ(linesCount, 1000);
}

// Тест 6: Вероятностный метод - максимум вероятности
TEST_F(TriangulationTest, ProbabilisticMax) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    DC.CalculatePoints();
    DC.SavePoints("points.txt");
    
    ProbabilisticCalculations PC;
    PC.MakeGrid("points.txt", 1000);
    PC.CalculateProbability(S.getSensors());
    PC.SaveMaxProbability("pcoords.txt");
    
    // Чтение сохраненных координат максимума
    std::ifstream pcoords("pcoords.txt");
    ASSERT_TRUE(pcoords.is_open());
    
    double x, y, prob;
    pcoords >> x >> y;
    pcoords >> prob;
    pcoords.close();
    
    // Проверка координат максимума из pcoords.txt
    EXPECT_NEAR(x, 609.850000444799775, EPSILON);
    EXPECT_NEAR(y, 301.950000178068876, EPSILON);
    EXPECT_NEAR(prob, 0.969967403839273, EPSILON);
}

// Тест 7: Вероятностная функция
TEST_F(TriangulationTest, ProbabilityFunction) {
    ProbabilisticCalculations PC;
    
    // Тест: разница углов = 0, вероятность должна быть 1
    double prob1 = PC.ProbabilityFunction(0.0, 0.06);
    EXPECT_NEAR(prob1, 1.0, EPSILON);
    
    // Тест: разница углов = СКО, вероятность должна быть exp(-1/2)
    double prob2 = PC.ProbabilityFunction(0.06, 0.06);
    EXPECT_NEAR(prob2, exp(-0.5), EPSILON);
    
    // Тест: большая разница, вероятность должна быть близка к 0
    double prob3 = PC.ProbabilityFunction(1.0, 0.06);
    EXPECT_LT(prob3, 0.01);
}

// Тест 8: Проверка размера области
TEST_F(TriangulationTest, AreaSize) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    Point size;
    S.getSize(size);
    
    EXPECT_NEAR(size.x, 1280.0, EPSILON);
    EXPECT_NEAR(size.y, 720.0, EPSILON);
}

// Тест 9: Проверка количества сенсоров
TEST_F(TriangulationTest, SensorsCount) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    EXPECT_EQ(S.getAmount(), 3);
}

// Тест 10: Сравнение прямой триангуляции и вероятностного метода
TEST_F(TriangulationTest, CompareMethods) {
    Sensors S;
    S.LoadSensors("sensors.txt");
    
    // Прямая триангуляция
    DirectCalculations DC;
    Point size;
    S.getSize(size);
    DC.CalculateLines(S.getSensors(), size);
    DC.CalculatePoints();
    DC.CalculateCoords(S.getSensors());
    DC.SaveCoords("dcoords.txt");
    
    // Вероятностный метод
    ProbabilisticCalculations PC;
    PC.MakeGrid("points.txt", 1000);
    PC.CalculateProbability(S.getSensors());
    PC.SaveMaxProbability("pcoords.txt");
    
    // Чтение результатов
    std::ifstream dcoords("dcoords.txt");
    std::ifstream pcoords("pcoords.txt");
    
    double dx, dy, px, py;
    dcoords >> dx >> dy;
    pcoords >> px >> py;
    
    dcoords.close();
    pcoords.close();
    
    // Проверяем, что методы дают близкие результаты (в пределах разумного)
    double distance = sqrt(pow(dx - px, 2) + pow(dy - py, 2));
    EXPECT_LT(distance, 10.0); // Должны быть в пределах 10 единиц
}

// Главная функция для запуска тестов
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}