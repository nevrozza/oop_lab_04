#include "figure_array.h"

#include <stdexcept>
#include <utility>

FigureArray::FigureArray(const FigureArray &other) : capacity_(other.capacity_) {
    if (capacity_ == 0) {
        return;
    }
    data_ = new Figure *[capacity_];
    try {
        while (size_ < other.size_) {
            data_[size_] = other.data_[size_]->clone();
            ++size_;
        }
    } catch (...) {
        clear();
        throw;
    }
}

FigureArray::FigureArray(FigureArray &&other) noexcept {
    swap(other);
}

FigureArray &FigureArray::operator=(const FigureArray &other) {
    if (this != &other) {
        FigureArray copy(other);
        swap(copy);
    }
    return *this;
}

FigureArray &FigureArray::operator=(FigureArray &&other) noexcept {
    if (this != &other) {
        FigureArray moved(std::move(other));
        swap(moved);
    }
    return *this;
}

FigureArray::~FigureArray() {
    clear();
}

void FigureArray::clear() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

void FigureArray::swap(FigureArray &other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void FigureArray::grow() {
    std::size_t new_capacity = capacity_ ? capacity_ * 2 : 1;
    Figure **bigger = new Figure *[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        bigger[i] = data_[i];
    }
    delete[] data_;
    data_ = bigger;
    capacity_ = new_capacity;
}

void FigureArray::add(const Figure &figure) {
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = figure.clone();
    ++size_;
}

bool FigureArray::remove(std::size_t index) {
    if (index >= size_) {
        return false;
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
    data_[size_] = nullptr;
    return true;
}

std::size_t FigureArray::size() const {
    return size_;
}

const Figure &FigureArray::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Figure index");
    }
    return *data_[index];
}

double FigureArray::totalMetric() const {
    double total = 0;
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}
