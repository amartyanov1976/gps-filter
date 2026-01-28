#pragma once

#include "../filter.h"
#include <string>

class JumpFilter : public Filter {
private:
    double max_acceleration_ms2_; // максимальное ускорение (м/с²)
    bool enabled_;
    
public:
    explicit JumpFilter(double max_acceleration_ms2 = 10.0, bool enabled = true);
    
    FilterResult process(GpsPoint& point, 
                         const std::vector<GpsPoint>& history) override;
    
    bool isEnabled() const override { return enabled_; }
    void setEnabled(bool enabled) override { enabled_ = enabled; }
    std::string getName() const override { return "JumpFilter"; }
    
    void setMaxAcceleration(double acc) { max_acceleration_ms2_ = acc; }
    double getMaxAcceleration() const { return max_acceleration_ms2_; }
};