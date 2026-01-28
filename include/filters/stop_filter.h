#pragma once

#include "../filter.h"
#include <string>

class StopFilter : public Filter {
private:
    double stop_threshold_kmh_; // порог скорости для остановки (км/ч)
    bool enabled_;
    
public:
    explicit StopFilter(double stop_threshold_kmh = 3.0, bool enabled = true);
    
    FilterResult process(GpsPoint& point, 
                         const std::vector<GpsPoint>& history) override;
    
    bool isEnabled() const override { return enabled_; }
    void setEnabled(bool enabled) override { enabled_ = enabled; }
    std::string getName() const override { return "StopFilter"; }
    
    void setStopThreshold(double threshold) { stop_threshold_kmh_ = threshold; }
    double getStopThreshold() const { return stop_threshold_kmh_; }
};