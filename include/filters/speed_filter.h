#pragma once

#include "../filter.h"
#include <string>

class SpeedFilter : public Filter {
private:
    double max_speed_kmh_; // максимальная допустимая скорость (км/ч)
    bool enabled_;
    
public:
    explicit SpeedFilter(double max_speed_kmh = 200.0, bool enabled = true);
    
    FilterResult process(GpsPoint& point, 
                         const std::vector<GpsPoint>& history) override;
    
    bool isEnabled() const override { return enabled_; }
    void setEnabled(bool enabled) override { enabled_ = enabled; }
    std::string getName() const override { return "SpeedFilter"; }
    
    void setMaxSpeed(double max_speed_kmh) { max_speed_kmh_ = max_speed_kmh; }
    double getMaxSpeed() const { return max_speed_kmh_; }
};