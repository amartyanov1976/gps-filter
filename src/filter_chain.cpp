#include "filter_chain.h"

FilterChain::FilterChain(size_t history_size)
    : history_(history_size), history_size_(history_size) {}

void FilterChain::addFilter(FilterPtr filter) {
    filters_.push_back(std::move(filter));
}

FilterResult FilterChain::process(GpsPoint& point) {
    if (!point.isValid()) {
        return FilterResult::REJECT;
    }
    
    // Получаем историю валидных точек
    auto history = history_.getAll();
    
    for (auto& filter : filters_) {
        if (!filter->isEnabled()) {
            continue;
        }
        
        FilterResult result = filter->process(point, history);
        
        switch (result) {
            case FilterResult::REJECT:
                return FilterResult::REJECT;
                
            case FilterResult::MODIFIED:
                // Точка была модифицирована, продолжаем обработку
                break;
                
            case FilterResult::PASS:
                // Точка прошла фильтр, продолжаем
                break;
        }
    }
    
    // Если точка прошла все фильтры, добавляем ее в историю
    history_.add(point);
    return FilterResult::PASS;
}

std::vector<GpsPoint> FilterChain::getHistory() const {
    return history_.getAll();
}

void FilterChain::clearHistory() {
    history_.clear();
}

void FilterChain::setHistorySize(size_t size) {
    history_size_ = size;
    // Пересоздаем буфер с новым размером
    history_ = HistoryBuffer(size);
}