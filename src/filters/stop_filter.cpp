#include "filters/stop_filter.h"

StopFilter::StopFilter(double stop_threshold_kmh, bool enabled)
    : stop_threshold_kmh_(stop_threshold_kmh), enabled_(enabled) {}

FilterResult StopFilter::process(GpsPoint& point, 
                                const std::vector<GpsPoint>& history) {
    if (!enabled_ || history.empty()) {
        return FilterResult::PASS;
    }
    
    const GpsPoint& last_point = history.back();
    
    if (point.speed < stop_threshold_kmh_) {
        // Фиксируем координаты последней валидной точки
        point.latitude = last_point.latitude;
        point.longitude = last_point.longitude;
        point.speed = 0.0; // Устанавливаем скорость 0
        return FilterResult::MODIFIED;
    }
    
    return FilterResult::PASS;
}