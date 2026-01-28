#include "history_buffer.h"

HistoryBuffer::HistoryBuffer(size_t max_size)
    : max_size_(max_size), current_index_(0), full_(false) {
    buffer_.reserve(max_size);
}

void HistoryBuffer::add(const GpsPoint& point) {
    if (max_size_ == 0) return;
    
    if (buffer_.size() < max_size_) {
        buffer_.push_back(point);
    } else {
        buffer_[current_index_] = point;
        current_index_ = (current_index_ + 1) % max_size_;
        if (!full_ && current_index_ == 0) {
            full_ = true;
        }
    }
}

std::vector<GpsPoint> HistoryBuffer::getHistory(size_t n) const {
    std::vector<GpsPoint> result;
    
    if (buffer_.empty()) return result;
    
    size_t count = std::min(n, buffer_.size());
    result.reserve(count);
    
    if (!full_) {
        // Буфер не заполнен полностью
        for (size_t i = buffer_.size(); i > 0 && result.size() < count; --i) {
            result.push_back(buffer_[i - 1]);
        }
    } else {
        // Буфер заполнен, используем кольцевую структуру
        size_t start = (current_index_ == 0) ? max_size_ - 1 : current_index_ - 1;
        
        for (size_t i = 0; i < count; ++i) {
            size_t index = (start - i + max_size_) % max_size_;
            result.push_back(buffer_[index]);
        }
    }
    
    return result;
}

std::vector<GpsPoint> HistoryBuffer::getAll() const {
    return getHistory(buffer_.size());
}

GpsPoint HistoryBuffer::getLast() const {
    if (buffer_.empty()) {
        return GpsPoint();
    }
    
    if (!full_) {
        return buffer_.back();
    } else {
        size_t index = (current_index_ == 0) ? max_size_ - 1 : current_index_ - 1;
        return buffer_[index];
    }
}

void HistoryBuffer::clear() {
    buffer_.clear();
    current_index_ = 0;
    full_ = false;
}

size_t HistoryBuffer::size() const {
    return buffer_.size();
}

size_t HistoryBuffer::capacity() const {
    return max_size_;
}