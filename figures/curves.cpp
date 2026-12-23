#include "curves.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace {

constexpr double eps = 1e-6;
constexpr double pi = std::numbers::pi;

bool positive(double value) {
    return std::isfinite(value) && value > 0;
}

void read_label(std::istream &in, const char *label) {
    in >> std::ws;
    while (*label != '\0') {
        if (in.get() != *label++) {
            in.setstate(std::ios::failbit);
            return;
        }
    }
}

}

Circle::Circle(double radius) : radius_(radius) {
    if (!positive(radius)) {
        throw std::invalid_argument("Radius must be positive");
    }
}

double Circle::metric() const {
    return pi * radius_ * radius_;
}

bool Circle::containsPoint(Point p) const {
    return std::hypot(p.x, p.y) <= radius_ + eps;
}

void Circle::print(std::ostream &out) const {
    auto flags = out.flags();
    auto precision = out.precision(std::numeric_limits<double>::max_digits10);
    out << std::defaultfloat << "Circle: r=" << radius_;
    out.flags(flags);
    out.precision(precision);
    out << " area=" << metric();
}

void Circle::read(std::istream &in) {
    double radius;
    in >> std::ws;
    if (in.peek() == 'C') {
        double area;
        read_label(in, "Circle:");
        read_label(in, "r=");
        in >> radius;
        read_label(in, "area=");
        in >> area;
    } else {
        in >> radius;
    }

    if (in && positive(radius)) {
        radius_ = radius;
    } else {
        in.setstate(std::ios::failbit);
    }
}

Figure *Circle::clone() const {
    return new Circle(*this);
}

double Circle::radius() const {
    return radius_;
}

Ellipse::Ellipse(double a, double b) : a_(a), b_(b) {
    if (!positive(a) || !positive(b)) {
        throw std::invalid_argument("Semiaxes must be positive");
    }
}

double Ellipse::metric() const {
    return pi * a_ * b_;
}

bool Ellipse::containsPoint(Point p) const {
    double x = p.x / a_;
    double y = p.y / b_;
    return x * x + y * y <= 1 + eps;
}

void Ellipse::print(std::ostream &out) const {
    auto flags = out.flags();
    auto precision = out.precision(std::numeric_limits<double>::max_digits10);
    out << std::defaultfloat << "Ellipse: a=" << a_ << " b=" << b_;
    out.flags(flags);
    out.precision(precision);
    out << " area=" << metric();
}

void Ellipse::read(std::istream &in) {
    double a, b;
    in >> std::ws;
    if (in.peek() == 'E') {
        double area;
        read_label(in, "Ellipse:");
        read_label(in, "a=");
        in >> a;
        read_label(in, "b=");
        in >> b;
        read_label(in, "area=");
        in >> area;
    } else {
        in >> a >> b;
    }

    if (in && positive(a) && positive(b)) {
        a_ = a;
        b_ = b;
    } else {
        in.setstate(std::ios::failbit);
    }
}

Figure *Ellipse::clone() const {
    return new Ellipse(*this);
}

bool Ellipse::isCircle() const {
    return std::abs(a_ - b_) < eps;
}

Sector::Sector(double radius, double angle) : radius_(radius), angle_(angle) {
    if (!positive(radius) || !positive(angle) || angle > 2 * pi) {
        throw std::invalid_argument("Invalid radius or angle");
    }
}

double Sector::metric() const {
    return angle_ * radius_ * radius_ / 2;
}

bool Sector::containsPoint(Point p) const {
    if (!(std::hypot(p.x, p.y) <= radius_ + eps)) {
        return false;
    }
    if (p.x == 0 && p.y == 0) {
        return true;
    }

    double angle = std::atan2(p.y, p.x);
    if (angle < 0) {
        angle += 2 * pi;
    }
    return angle <= angle_ + eps || angle >= 2 * pi - eps;
}

void Sector::print(std::ostream &out) const {
    auto flags = out.flags();
    auto precision = out.precision(std::numeric_limits<double>::max_digits10);
    out << std::defaultfloat << "Sector: r=" << radius_ << " angle=" << angle_;
    out.flags(flags);
    out.precision(precision);
    out << " area=" << metric();
}

void Sector::read(std::istream &in) {
    double radius, angle;
    in >> std::ws;
    if (in.peek() == 'S') {
        double area;
        read_label(in, "Sector:");
        read_label(in, "r=");
        in >> radius;
        read_label(in, "angle=");
        in >> angle;
        read_label(in, "area=");
        in >> area;
    } else {
        in >> radius >> angle;
    }

    if (in && positive(radius) && positive(angle) && angle <= 2 * pi) {
        radius_ = radius;
        angle_ = angle;
    } else {
        in.setstate(std::ios::failbit);
    }
}

Figure *Sector::clone() const {
    return new Sector(*this);
}

bool Sector::isSemicircle() const {
    return std::abs(angle_ - pi) < eps;
}
