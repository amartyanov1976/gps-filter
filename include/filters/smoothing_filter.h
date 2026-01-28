#pragma once

#include "../filter.h"
#include <string>

class SmoothingFilter : public Filter {
private:
    double alpha_; // коэффициент сглаживания (0-1)
    bool enabled_;
    
public:
    explicit SmoothingFilter(double alpha = 0.3, bool enabled = true);
    
    FilterResult process(GpsPoint& point, 
                         const std::vector<GpsPoint>& history) override;
    
    bool isEnabled() const override { return enabled_; }
    void setEnabled(bool enabled) override { enabled_ = enabled; }
    std::string getName() const override { return "SmoothingFilter"; }
    
    void setAlpha(double alpha) { alpha_ = std::max(0.0, std::min(1.0, alpha)); }
    double getAlpha() const { return alpha_; }
};