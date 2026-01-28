#include "filters/satellite_filter.h"

SatelliteFilter::SatelliteFilter(uint8_t min_satellites, bool enabled)
    : min_satellites_(min_satellites), enabled_(enabled) {}

FilterResult SatelliteFilter::process(GpsPoint& point, 
                                     const std::vector<GpsPoint>& history) {
    if (!enabled_) return FilterResult::PASS;
    
    if (point.satellites < min_satellites_) {
        return FilterResult::REJECT;
    }
    
    return FilterResult::PASS;
}