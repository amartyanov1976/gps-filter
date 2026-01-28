#include <iostream>
#include <memory>
#include "filter_chain.h"
#include "filters/satellite_filter.h"
#include "filters/speed_filter.h"
#include "filters/jump_filter.h"
#include "filters/stop_filter.h"
#include "filters/smoothing_filter.h"

int main() {
    // Создаем цепочку фильтров
    FilterChain chain(10);
    
    // Добавляем фильтры в порядке приоритета
    chain.addFilter(std::make_unique<SatelliteFilter>(4));      // минимум 4 спутника
    chain.addFilter(std::make_unique<SpeedFilter>(200.0));      // максимум 200 км/ч
    chain.addFilter(std::make_unique<JumpFilter>(10.0));        // ускорение до 10 м/с²
    chain.addFilter(std::make_unique<StopFilter>(3.0));         // порог остановки 3 км/ч
    chain.addFilter(std::make_unique<SmoothingFilter>(0.3));    // коэффициент сглаживания 0.3
    
    std::cout << "GPS Filter System Demo\n";
    std::cout << "=====================\n\n";
    
    // Пример 1: Нормальная точка
    {
        GpsPoint point(55.751244, 37.618423, 60.0, 45.0, 150.0, 8, 1.2, 1000);
        auto result = chain.process(point);
        
        std::cout << "Example 1 - Normal point:\n";
        std::cout << "  Result: " << (result == FilterResult::PASS ? "PASS" : "REJECT") << "\n";
        std::cout << "  Coordinates: " << point.latitude << ", " << point.longitude << "\n\n";
    }
    
    // Пример 2: Точка с недостаточным количеством спутников
    {
        GpsPoint point(55.751244, 37.618423, 60.0, 45.0, 150.0, 3, 1.2, 2000);
        auto result = chain.process(point);
        
        std::cout << "Example 2 - Insufficient satellites:\n";
        std::cout << "  Result: " << (result == FilterResult::PASS ? "PASS" : "REJECT") << "\n\n";
    }
    
    // Пример 3: Точка с превышением скорости
    {
        GpsPoint point(55.751244, 37.618423, 250.0, 45.0, 150.0, 8, 1.2, 3000);
        auto result = chain.process(point);
        
        std::cout << "Example 3 - Speed exceed:\n";
        std::cout << "  Result: " << (result == FilterResult::PASS ? "PASS" : "REJECT") << "\n\n";
    }
    
    // Пример 4: Остановка транспортного средства
    {
        GpsPoint point1(55.7500, 37.6200, 10.0, 45.0, 150.0, 8, 1.2, 4000);
        chain.process(point1);
        
        GpsPoint point2(55.7501, 37.6201, 2.0, 45.0, 150.0, 8, 1.2, 5000);
        auto result = chain.process(point2);
        
        std::cout << "Example 4 - Vehicle stop:\n";
        std::cout << "  Result: " << (result == FilterResult::PASS ? "PASS" : "REJECT") << "\n";
        std::cout << "  Fixed coordinates: " << point2.latitude << ", " << point2.longitude << "\n";
        std::cout << "  Speed: " << point2.speed << " km/h\n\n";
    }
    
    // Пример 5: Сглаживание траектории
    {
        GpsPoint point1(55.7500, 37.6200, 60.0, 45.0, 150.0, 8, 1.2, 6000);
        chain.process(point1);
        
        GpsPoint point2(55.7510, 37.6220, 65.0, 45.0, 150.0, 8, 1.2, 7000);
        auto result = chain.process(point2);
        
        std::cout << "Example 5 - Trajectory smoothing:\n";
        std::cout << "  Result: " << (result == FilterResult::PASS ? "PASS" : "REJECT") << "\n";
        std::cout << "  Smoothed coordinates: " << point2.latitude << ", " << point2.longitude << "\n";
        std::cout << "  Smoothed speed: " << point2.speed << " km/h\n";
    }
    
    return 0;
}