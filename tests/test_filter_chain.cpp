#include <gtest/gtest.h>
#include "filter_chain.h"
#include "filters/satellite_filter.h"
#include "filters/speed_filter.h"
#include "filters/jump_filter.h"
#include "filters/stop_filter.h"
#include "filters/smoothing_filter.h"

TEST(FilterChainTest, BasicChain) {
    FilterChain chain;
    
    chain.addFilter(std::make_unique<SatelliteFilter>(4));
    chain.addFilter(std::make_unique<SpeedFilter>(200.0));
    chain.addFilter(std::make_unique<JumpFilter>(10.0));
    
    // Первая точка (без истории)
    GpsPoint point1(55.7500, 37.6200, 60.0, 45.0, 150.0, 5, 1.2, 1000);
    EXPECT_EQ(chain.process(point1), FilterResult::PASS);
    
    // Вторая точка (нормальное движение)
    GpsPoint point2(55.7501, 37.6201, 65.0, 45.0, 150.0, 5, 1.2, 2000);
    EXPECT_EQ(chain.process(point2), FilterResult::PASS);
    
    // Точка с недостаточным количеством спутников
    GpsPoint point3(55.7502, 37.6202, 70.0, 45.0, 150.0, 3, 1.2, 3000);
    EXPECT_EQ(chain.process(point3), FilterResult::REJECT);
}

TEST(FilterChainTest, StopFilterInChain) {
    FilterChain chain;
    
    chain.addFilter(std::make_unique<SatelliteFilter>(4));
    chain.addFilter(std::make_unique<StopFilter>(3.0));
    chain.addFilter(std::make_unique<SmoothingFilter>(0.3));
    
    // Первая точка
    GpsPoint point1(55.7500, 37.6200, 10.0, 45.0, 150.0, 5, 1.2, 1000);
    EXPECT_EQ(chain.process(point1), FilterResult::PASS);
    
    // Вторая точка - остановка
    GpsPoint point2(55.7501, 37.6201, 2.0, 45.0, 150.0, 5, 1.2, 2000);
    EXPECT_EQ(chain.process(point2), FilterResult::PASS); // Прошла через фильтр
    
    auto history = chain.getHistory();
    ASSERT_GE(history.size(), 2);
    
    // Проверяем, что координаты зафиксированы
    EXPECT_DOUBLE_EQ(history.back().latitude, 55.7500);
    EXPECT_DOUBLE_EQ(history.back().longitude, 37.6200);
    EXPECT_DOUBLE_EQ(history.back().speed, 0.0);
}

TEST(FilterChainTest, OrderMatters) {
    FilterChain chain;
    
    // Добавляем фильтры в определенном порядке
    chain.addFilter(std::make_unique<SatelliteFilter>(4));
    chain.addFilter(std::make_unique<SpeedFilter>(200.0));
    
    // Проверяем, что фильтр спутников работает первым
    GpsPoint point(55.7500, 37.6200, 250.0, 45.0, 150.0, 3, 1.2, 1000);
    
    // Точка должна быть отброшена фильтром спутников,
    // даже если она также не проходит фильтр скорости
    EXPECT_EQ(chain.process(point), FilterResult::REJECT);
}

TEST(FilterChainTest, HistoryManagement) {
    FilterChain chain(3); // История на 3 точки
    
    chain.addFilter(std::make_unique<SatelliteFilter>(4));
    
    // Добавляем 5 точек
    for (int i = 0; i < 5; i++) {
        GpsPoint point(55.7500 + i * 0.0001, 
                      37.6200 + i * 0.0001,
                      60.0, 45.0, 150.0, 5, 1.2, 1000 + i * 1000);
        chain.process(point);
    }
    
    auto history = chain.getHistory();
    // Должны сохраниться только последние 3 точки
    EXPECT_EQ(history.size(), 3);
}

TEST(FilterChainTest, DisabledFilters) {
    FilterChain chain;
    
    auto speed_filter = std::make_unique<SpeedFilter>(100.0);
    speed_filter->setEnabled(false); // Отключаем фильтр скорости
    
    chain.addFilter(std::make_unique<SatelliteFilter>(4));
    chain.addFilter(std::move(speed_filter));
    
    // Точка с превышением скорости, но фильтр скорости отключен
    GpsPoint point(55.7500, 37.6200, 150.0, 45.0, 150.0, 5, 1.2, 1000);
    
    EXPECT_EQ(chain.process(point), FilterResult::PASS);
}