#pragma once

#include "filter.h"
#include "history_buffer.h"
#include <vector>
#include <memory>

class FilterChain {
private:
    std::vector<FilterPtr> filters_;
    HistoryBuffer history_;
    size_t history_size_;
    
public:
    FilterChain(size_t history_size = 10);
    
    // Добавить фильтр в цепочку
    void addFilter(FilterPtr filter);
    
    // Обработать точку через цепочку фильтров
    FilterResult process(GpsPoint& point);
    
    // Получить историю валидных точек
    std::vector<GpsPoint> getHistory() const;
    
    // Очистить историю
    void clearHistory();
    
    // Установить размер истории
    void setHistorySize(size_t size);
};