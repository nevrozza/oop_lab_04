#pragma once

#include <iosfwd>

struct Point {
    double x;
    double y;
};

class Figure {
public:
    virtual ~Figure() = default;

    virtual double metric() const = 0;
    virtual bool containsPoint(Point p) const = 0;
    virtual void print(std::ostream &out) const = 0;
    virtual void read(std::istream &in) = 0;
    virtual Figure *clone() const = 0;

    explicit operator double() const;
    bool operator==(const Figure &other) const;
};

std::ostream &operator<<(std::ostream &out, const Figure &figure);
std::istream &operator>>(std::istream &in, Figure &figure);
