#include "filters/speed_filter.h"

SpeedFilter::SpeedFilter(double max_speed_kmh, bool enabled)
    : max_speed_kmh_(max_speed_kmh), enabled_(enabled) {}

FilterResult SpeedFilter::process(GpsPoint& point, 
                                 const std::vector<GpsPoint>& history) {
    if (!enabled_) return FilterResult::PASS;
    
    if (point.speed > max_speed_kmh_) {
        return FilterResult::REJECT;
    }
    
    // Также проверяем отрицательную скорость
    if (point.speed < 0) {
        return FilterResult::REJECT;
    }
    
    return FilterResult::PASS;
}