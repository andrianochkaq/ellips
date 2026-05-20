#include "Ellipse.h"
#include <cmath>

Ellipse::Ellipse() : center(0, 0), a(1), b(1) {}

Ellipse::Ellipse(Point c, double a, double b)
    : center(c), a(a), b(b) {}

Ellipse::Ellipse(const Ellipse& other)
    : center(other.center), a(other.a), b(other.b) {
    // COPY ctor
}

Ellipse::Ellipse(Ellipse&& other) noexcept
    : center(other.center), a(other.a), b(other.b) {
    other.a = other.b = 0;
}

Ellipse& Ellipse::operator=(const Ellipse& other) {
    if (this != &other) {
        center = other.center;
        a = other.a;
        b = other.b;
    }
    return *this;
}

Ellipse& Ellipse::operator=(Ellipse&& other) noexcept {
    if (this != &other) {
        center = other.center;
        a = other.a;
        b = other.b;
        other.a = other.b = 0;
    }
    return *this;
}

double Ellipse::area() const {
    return 3.1415926535 * a * b;
}

double Ellipse::eccentricity() const {
    double c =   sqrt(a * a - b * b);
    return c / a;
}

bool Ellipse::isValid() const {
    return a > 0 && b > 0 && a >= b;
}

  ostream& operator<<(  ostream& os, const Ellipse& e) {
    os << "Center(" << e.center.getX() << "," << e.center.getY()
        << ") a=" << e.a << " b=" << e.b;
    return os;
}
