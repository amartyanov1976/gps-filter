#pragma once

#include <cstdint>
#include <cmath>

struct GpsPoint {
    double latitude;       // градусы
    double longitude;      // градусы
    double speed;          // км/ч
    double course;         // градусы, 0-360
    double altitude;       // метры
    uint8_t satellites;    // количество спутников
    double hdop;           // Horizontal Dilution of Precision
    uint64_t timestamp;    // миллисекунды

    // Конструктор по умолчанию
    GpsPoint() : latitude(0.0), longitude(0.0), speed(0.0), course(0.0),
                altitude(0.0), satellites(0), hdop(0.0), timestamp(0) {}
    
    // Конструктор с параметрами
    GpsPoint(double lat, double lon, double spd, double crs,
             double alt, uint8_t sat, double hd, uint64_t ts)
        : latitude(lat), longitude(lon), speed(spd), course(crs),
          altitude(alt), satellites(sat), hdop(hd), timestamp(ts) {}

    // Вычисление расстояния между точками (метод Хаверсина)
    double distanceTo(const GpsPoint& other) const {
        constexpr double R = 6371000.0; // радиус Земли в метрах
        
        double lat1 = latitude * M_PI / 180.0;
        double lon1 = longitude * M_PI / 180.0;
        double lat2 = other.latitude * M_PI / 180.0;
        double lon2 = other.longitude * M_PI / 180.0;
        
        double dlat = lat2 - lat1;
        double dlon = lon2 - lon1;
        
        double a = sin(dlat/2) * sin(dlat/2) +
                  cos(lat1) * cos(lat2) *
                  sin(dlon/2) * sin(dlon/2);
        
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        return R * c;
    }

    // Проверка валидности базовых значений
    bool isValid() const {
        return !std::isnan(latitude) && !std::isnan(longitude) &&
               latitude >= -90.0 && latitude <= 90.0 &&
               longitude >= -180.0 && longitude <= 180.0 &&
               timestamp > 0;
    }
};