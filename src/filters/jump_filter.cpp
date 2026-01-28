#include "filters/jump_filter.h"
#include <cmath>

JumpFilter::JumpFilter(double max_acceleration_ms2, bool enabled)
    : max_acceleration_ms2_(max_acceleration_ms2), enabled_(enabled) {}

FilterResult JumpFilter::process(GpsPoint& point, 
                                const std::vector<GpsPoint>& history) {
    if (!enabled_ || history.empty()) {
        return FilterResult::PASS;
    }
    
    const GpsPoint& last_point = history.back();
    
    // Вычисляем время между точками в секундах
    double dt_seconds = (point.timestamp - last_point.timestamp) / 1000.0;
    if (dt_seconds <= 0) {
        return FilterResult::REJECT; // некорректное время
    }
    
    // Вычисляем расстояние между точками
    double distance_m = last_point.distanceTo(point);
    
    // Вычисляем среднюю скорость (м/с)
    double avg_speed_ms = distance_m / dt_seconds;
    
    // Конвертируем скорость из км/ч в м/с
    double last_speed_ms = last_point.speed * 1000.0 / 3600.0;
    double current_speed_ms = point.speed * 1000.0 / 3600.0;
    
    // Вычисляем ускорение
    double acceleration = std::abs(current_speed_ms - last_speed_ms) / dt_seconds;
    
    // Проверяем физическую возможность
    if (acceleration > max_acceleration_ms2_) {
        return FilterResult::REJECT;
    }
    
    // Дополнительная проверка: если скорость маленькая, а расстояние большое
    const double avg_speed_kmh = avg_speed_ms * 3.6;
    if (avg_speed_kmh > point.speed * 2.0 && avg_speed_kmh > 10.0) {
        return FilterResult::REJECT;
    }
    
    return FilterResult::PASS;
}