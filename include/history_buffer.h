#pragma once

#include "gps_point.h"
#include <vector>
#include <cstddef>

class HistoryBuffer {
private:
    std::vector<GpsPoint> buffer_;
    size_t max_size_;
    size_t current_index_;
    bool full_;
    
public:
    explicit HistoryBuffer(size_t max_size = 10);
    
    // Добавить точку в историю
    void add(const GpsPoint& point);
    
    // Получить историю (последние N точек)
    std::vector<GpsPoint> getHistory(size_t n) const;
    
    // Получить все точки
    std::vector<GpsPoint> getAll() const;
    
    // Получить последнюю валидную точку
    GpsPoint getLast() const;
    
    // Очистить историю
    void clear();
    
    // Количество сохраненных точек
    size_t size() const;
    
    // Максимальный размер
    size_t capacity() const;
};