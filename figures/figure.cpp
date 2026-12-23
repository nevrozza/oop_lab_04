#include "figure.h"

#include <cmath>
#include <istream>
#include <ostream>

Figure::operator double() const {
    return metric();
}

bool Figure::operator==(const Figure &other) const {
    return std::abs(metric() - other.metric()) < 1e-6;
}

std::ostream &operator<<(std::ostream &out, const Figure &figure) {
    figure.print(out);
    return out;
}

std::istream &operator>>(std::istream &in, Figure &figure) {
    figure.read(in);
    return in;
}
