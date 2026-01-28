#pragma once

#include "../filter.h"
#include <string>

class SatelliteFilter : public Filter {
private:
    uint8_t min_satellites_;
    bool enabled_;
    
public:
    explicit SatelliteFilter(uint8_t min_satellites = 4, bool enabled = true);
    
    FilterResult process(GpsPoint& point, 
                         const std::vector<GpsPoint>& history) override;
    
    bool isEnabled() const override { return enabled_; }
    void setEnabled(bool enabled) override { enabled_ = enabled; }
    std::string getName() const override { return "SatelliteFilter"; }
    
    void setMinSatellites(uint8_t min) { min_satellites_ = min; }
    uint8_t getMinSatellites() const { return min_satellites_; }
};