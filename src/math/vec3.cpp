#include "vec3.hpp"

Vector3::Vector3(const double scalar)
    : x_(scalar), y_(scalar), z_(scalar) {}

Vector3::Vector3(const double x, const double y, const double z)
    : x_(x), y_(y), z_(z) {}

double& Vector3::x() { return x_; };
const double& Vector3::x() const { return x_; }

double& Vector3::y() { return y_; };
const double& Vector3::y() const { return y_; }

double& Vector3::z() { return z_; };
const double& Vector3::z() const { return z_; }

double &Vector3::operator[](const int index) {
    switch (index) {
        case 0: return x_;
        case 1: return y_;
        case 2: return z_;
        default:
            throw std::out_of_range("index out of range");
    }
}

double Vector3::operator[](const int index) const {
    switch (index) {
        case 0: return x_;
        case 1: return y_;
        case 2: return z_;
        default:
            throw std::out_of_range("index out of range");
    }
}

Vector3 Vector3::operator-() const {
    return { -x(), -y(), -z() };
}

Vector3 &Vector3::operator+=(const Vector3 &other) {
    x() += other.x();
    y() += other.y();
    z() += other.z();
    return *this;
}

Vector3 &Vector3::operator*=(const double t) {
    x() *= t;
    y() *= t;
    z() *= t;
    return *this;
}

Vector3& Vector3::operator/=(const double t) {
    return *this *= 1 / t;
}

double Vector3::lengthSquared() const {
    return x() * x() + y() * y() + z() * z();
}

double Vector3::length() const {
    return std::sqrt(lengthSquared());
}

Vector3 Vector3::random() {
    return { randomDouble(), randomDouble(), randomDouble() };
}

Vector3 Vector3::random(const double min, const double max) {
    return { randomDouble(min, max), randomDouble(min, max), randomDouble(min, max) };
}

bool Vector3::nearZero() {
    constexpr auto epsilon = 1e-8;
    return (std::fabs(x()) < epsilon) && (std::fabs(y()) < epsilon) && (std::fabs(z()) < epsilon);
}

std::ostream& operator<<(std::ostream& os, const Vector3& v) {
    return os << v.x() << ' ' << v.y() << ' ' << v.z();
}

Vector3 operator+(const Vector3& a, const Vector3& b) {
    return {
        a.x() + b.x(),
        a.y() + b.y(),
        a.z() + b.z()
    };
}

Vector3 operator-(const Vector3& a, const Vector3& b) {
    return a + (-b);
}

Vector3 operator*(const Vector3& a, const Vector3& b) {
    return {
        a.x() * b.x(),
        a.y() * b.y(),
        a.z() * b.z() };
}

Vector3 operator*(const double t, const Vector3& v) {
    return {
        v.x() * t,
        v.y() * t,
        v.z() * t };
}

Vector3 operator*(const Vector3& v, const double t) {
    return {
        v.x() * t,
        v.y() * t,
        v.z() * t };
}

Vector3 operator/(const Vector3& v, const double t) {
    return (1/t) * v;
}

double dot(const Vector3& a, const Vector3& b) {
    return a.x() * b.x() + a.y() * b.y() + a.z() * b.z();
}

Vector3 cross(const Vector3& a, const Vector3& b) {
    return {
        a.y() * b.z() - a.z() * b.y(),
        a.z() * b.x() - a.x() * b.z(),
        a.x() * b.y() - a.y() * b.x()
    };
}

Vector3 unit(const Vector3& v) {
    return v / v.length();
}

Vector3 randomInUnitDisk() {
    while (true) {
        Vector3 p { randomDouble(-1, 1), randomDouble(-1, 1), 0 };
        if (p.lengthSquared() < 1.0) return p;
    }
}

Vector3 randomUnitVector() {
    while (true) {
        auto p = Vector3::random(-1, 1);
        auto p_length_squared = p.lengthSquared();
        if (1e-160 < p_length_squared && p_length_squared <= 1.0) {
            return p / p_length_squared;
        }
    }
}

Vector3 randomOnHemisphere(const Vector3& normal) {
    const auto v = randomUnitVector();
    if (dot(v, normal) > 0.0) {
        return v;
    }

    return -v;
}

Vector3 reflect(const Vector3& in_direction, const Vector3& normalized_surface_normal) {
    return in_direction - 2 * dot(in_direction, normalized_surface_normal) * normalized_surface_normal;
}

Vector3 refract(const Vector3& normalized_in_direction, const Vector3& normalized_surface_normal, const double eta_in_out_ratio) {
    const double COS_THETA = std::fmin(dot(normalized_surface_normal, -normalized_in_direction), 1.0);
    return eta_in_out_ratio * normalized_in_direction + (eta_in_out_ratio * COS_THETA - std::sqrt(1 - eta_in_out_ratio * eta_in_out_ratio * (1 - COS_THETA * COS_THETA))) * normalized_surface_normal;
}