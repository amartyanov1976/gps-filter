#include "filters/smoothing_filter.h"

SmoothingFilter::SmoothingFilter(double alpha, bool enabled)
    : alpha_(alpha), enabled_(enabled) {}

FilterResult SmoothingFilter::process(GpsPoint& point, 
                                     const std::vector<GpsPoint>& history) {
    if (!enabled_ || history.empty()) {
        return FilterResult::PASS;
    }
    
    const GpsPoint& last_point = history.back();
    
    // Сглаживание координат
    point.latitude = last_point.latitude * (1.0 - alpha_) + point.latitude * alpha_;
    point.longitude = last_point.longitude * (1.0 - alpha_) + point.longitude * alpha_;
    
    // Сглаживание скорости (опционально)
    point.speed = last_point.speed * (1.0 - alpha_) + point.speed * alpha_;
    
    return FilterResult::MODIFIED;
}