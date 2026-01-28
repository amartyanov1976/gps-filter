#pragma once

#include "gps_point.h"
#include <memory>
#include <vector>

enum class FilterResult {
    REJECT,     // Точка отбрасывается
    PASS,       // Точка пропускается без изменений
    MODIFIED    // Точка модифицирована
};

class Filter {
public:
    virtual ~Filter() = default;
    
    // Основной метод обработки точки
    virtual FilterResult process(GpsPoint& point, 
                                 const std::vector<GpsPoint>& history) = 0;
    
    // Проверка включен ли фильтр
    virtual bool isEnabled() const = 0;
    
    // Настройка параметров
    virtual void setEnabled(bool enabled) = 0;
    
    // Получение имени фильтра
    virtual std::string getName() const = 0;
};

using FilterPtr = std::unique_ptr<Filter>;