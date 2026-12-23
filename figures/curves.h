#pragma once

#include "figure.h"
#include <numbers>

class Circle : public Figure {
public:
    Circle() = default;
    explicit Circle(double radius);

    double metric() const override;
    bool containsPoint(Point p) const override;
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;
    Figure *clone() const override;

    double radius() const;

private:
    double radius_ = 1;
};

class Ellipse : public Figure {
public:
    Ellipse() = default;
    Ellipse(double a, double b);

    double metric() const override;
    bool containsPoint(Point p) const override;
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;
    Figure *clone() const override;

    bool isCircle() const;

private:
    double a_ = 1;
    double b_ = 1;
};

class Sector : public Figure {
public:
    Sector() = default;
    Sector(double radius, double angle);

    double metric() const override;
    bool containsPoint(Point p) const override;
    void print(std::ostream &out) const override;
    void read(std::istream &in) override;
    Figure *clone() const override;

    bool isSemicircle() const;

private:
    double radius_ = 1;
    double angle_ = std::numbers::pi / 2;
};
