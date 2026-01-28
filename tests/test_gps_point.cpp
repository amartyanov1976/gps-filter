#include <gtest/gtest.h>
#include "gps_point.h"

TEST(GpsPointTest, DefaultConstructor) {
    GpsPoint point;
    EXPECT_EQ(point.latitude, 0.0);
    EXPECT_EQ(point.longitude, 0.0);
    EXPECT_EQ(point.speed, 0.0);
    EXPECT_EQ(point.course, 0.0);
    EXPECT_EQ(point.altitude, 0.0);
    EXPECT_EQ(point.satellites, 0);
    EXPECT_EQ(point.hdop, 0.0);
    EXPECT_EQ(point.timestamp, 0);
}

TEST(GpsPointTest, ParameterizedConstructor) {
    GpsPoint point(55.75, 37.62, 60.0, 45.0, 150.0, 8, 1.2, 1000);
    
    EXPECT_DOUBLE_EQ(point.latitude, 55.75);
    EXPECT_DOUBLE_EQ(point.longitude, 37.62);
    EXPECT_DOUBLE_EQ(point.speed, 60.0);
    EXPECT_DOUBLE_EQ(point.course, 45.0);
    EXPECT_DOUBLE_EQ(point.altitude, 150.0);
    EXPECT_EQ(point.satellites, 8);
    EXPECT_DOUBLE_EQ(point.hdop, 1.2);
    EXPECT_EQ(point.timestamp, 1000);
}

TEST(GpsPointTest, DistanceCalculation) {
    GpsPoint point1(55.751244, 37.618423, 0, 0, 0, 0, 0, 0);
    GpsPoint point2(55.752244, 37.619423, 0, 0, 0, 0, 0, 0);
    
    double distance = point1.distanceTo(point2);
    EXPECT_GT(distance, 100.0);
    EXPECT_LT(distance, 200.0);
    
    // Расстояние до самой себя должно быть 0
    EXPECT_DOUBLE_EQ(point1.distanceTo(point1), 0.0);
}

TEST(GpsPointTest, ValidityCheck) {
    GpsPoint valid_point(55.75, 37.62, 60.0, 45.0, 150.0, 8, 1.2, 1000);
    EXPECT_TRUE(valid_point.isValid());
    
    GpsPoint invalid_lat(100.0, 37.62, 60.0, 45.0, 150.0, 8, 1.2, 1000);
    EXPECT_FALSE(invalid_lat.isValid());
    
    GpsPoint invalid_lon(55.75, 200.0, 60.0, 45.0, 150.0, 8, 1.2, 1000);
    EXPECT_FALSE(invalid_lon.isValid());
    
    GpsPoint zero_time(55.75, 37.62, 60.0, 45.0, 150.0, 8, 1.2, 0);
    EXPECT_FALSE(zero_time.isValid());
}