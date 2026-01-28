#include <gtest/gtest.h>
#include "filter.h"
#include "filters/satellite_filter.h"
#include "filters/speed_filter.h"
#include "filters/jump_filter.h"
#include "filters/stop_filter.h"
#include "filters/smoothing_filter.h"

TEST(SatelliteFilterTest, BasicFunctionality) {
    SatelliteFilter filter(4);
    
    GpsPoint good_point(55.75, 37.62, 60.0, 45.0, 150.0, 5, 1.2, 1000);
    GpsPoint bad_point(55.75, 37.62, 60.0, 45.0, 150.0, 3, 1.2, 1000);
    
    std::vector<GpsPoint> history;
    
    EXPECT_EQ(filter.process(good_point, history), FilterResult::PASS);
    EXPECT_EQ(filter.process(bad_point, history), FilterResult::REJECT);
}

TEST(SatelliteFilterTest, DisabledFilter) {
    SatelliteFilter filter(4);
    filter.setEnabled(false);
    
    GpsPoint bad_point(55.75, 37.62, 60.0, 45.0, 150.0, 3, 1.2, 1000);
    std::vector<GpsPoint> history;
    
    EXPECT_EQ(filter.process(bad_point, history), FilterResult::PASS);
}

TEST(SpeedFilterTest, BasicFunctionality) {
    SpeedFilter filter(200.0);
    
    GpsPoint good_point(55.75, 37.62, 80.0, 45.0, 150.0, 5, 1.2, 1000);
    GpsPoint bad_point(55.75, 37.62, 250.0, 45.0, 150.0, 5, 1.2, 1000);
    GpsPoint negative_speed(55.75, 37.62, -10.0, 45.0, 150.0, 5, 1.2, 1000);
    
    std::vector<GpsPoint> history;
    
    EXPECT_EQ(filter.process(good_point, history), FilterResult::PASS);
    EXPECT_EQ(filter.process(bad_point, history), FilterResult::REJECT);
    EXPECT_EQ(filter.process(negative_speed, history), FilterResult::REJECT);
}

TEST(JumpFilterTest, NormalMovement) {
    JumpFilter filter(10.0);
    
    std::vector<GpsPoint> history;
    history.push_back(GpsPoint(55.7500, 37.6200, 60.0, 45.0, 150.0, 5, 1.2, 1000));
    
    GpsPoint current_point(55.7501, 37.6201, 65.0, 45.0, 150.0, 5, 1.2, 2000);
    
    EXPECT_EQ(filter.process(current_point, history), FilterResult::PASS);
}

TEST(JumpFilterTest, InvalidJump) {
    JumpFilter filter(10.0);
    
    std::vector<GpsPoint> history;
    history.push_back(GpsPoint(55.7500, 37.6200, 60.0, 45.0, 150.0, 5, 1.2, 1000));
    
    GpsPoint current_point(55.8000, 37.7000, 60.0, 45.0, 150.0, 5, 1.2, 2000);
    
    EXPECT_EQ(filter.process(current_point, history), FilterResult::REJECT);
}

TEST(StopFilterTest, VehicleStopped) {
    StopFilter filter(3.0);
    
    std::vector<GpsPoint> history;
    history.push_back(GpsPoint(55.7500, 37.6200, 10.0, 45.0, 150.0, 5, 1.2, 1000));
    
    GpsPoint current_point(55.7501, 37.6201, 2.0, 45.0, 150.0, 5, 1.2, 2000);
    
    EXPECT_EQ(filter.process(current_point, history), FilterResult::MODIFIED);
    EXPECT_DOUBLE_EQ(current_point.latitude, 55.7500);
    EXPECT_DOUBLE_EQ(current_point.longitude, 37.6200);
    EXPECT_DOUBLE_EQ(current_point.speed, 0.0);
}

TEST(StopFilterTest, VehicleMoving) {
    StopFilter filter(3.0);
    
    std::vector<GpsPoint> history;
    history.push_back(GpsPoint(55.7500, 37.6200, 10.0, 45.0, 150.0, 5, 1.2, 1000));
    
    GpsPoint current_point(55.7501, 37.6201, 5.0, 45.0, 150.0, 5, 1.2, 2000);
    
    EXPECT_EQ(filter.process(current_point, history), FilterResult::PASS);
    EXPECT_DOUBLE_EQ(current_point.latitude, 55.7501);
    EXPECT_DOUBLE_EQ(current_point.speed, 5.0);
}

TEST(SmoothingFilterTest, BasicSmoothing) {
    SmoothingFilter filter(0.3);
    
    std::vector<GpsPoint> history;
    history.push_back(GpsPoint(55.7500, 37.6200, 60.0, 45.0, 150.0, 5, 1.2, 1000));
    
    GpsPoint current_point(55.7510, 37.6220, 65.0, 45.0, 150.0, 5, 1.2, 2000);
    
    EXPECT_EQ(filter.process(current_point, history), FilterResult::MODIFIED);
    
    // Проверяем сглаженные значения
    double expected_lat = 55.7500 * 0.7 + 55.7510 * 0.3;
    double expected_lon = 37.6200 * 0.7 + 37.6220 * 0.3;
    
    EXPECT_NEAR(current_point.latitude, expected_lat, 1e-6);
    EXPECT_NEAR(current_point.longitude, expected_lon, 1e-6);
    EXPECT_NEAR(current_point.speed, 60.0 * 0.7 + 65.0 * 0.3, 1e-6);
}