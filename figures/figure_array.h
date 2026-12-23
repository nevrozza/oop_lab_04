#pragma once

#include "figure.h"
#include <cstddef>

class FigureArray {
public:
    FigureArray() = default;
    FigureArray(const FigureArray &other);
    FigureArray(FigureArray &&other) noexcept;
    FigureArray &operator=(const FigureArray &other);
    FigureArray &operator=(FigureArray &&other) noexcept;
    ~FigureArray();

    void add(const Figure &figure);
    bool remove(std::size_t index);
    std::size_t size() const;
    const Figure &operator[](std::size_t index) const;
    double totalMetric() const;

private:
    Figure **data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void clear();
    void swap(FigureArray &other) noexcept;
    void grow();
};
