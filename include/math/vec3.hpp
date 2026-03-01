#ifndef VEC3_HPP
#define VEC3_HPP

#include <iostream>
#include <cmath>
#include <stdexcept>

#include "utility.hpp"

class Vector3 {
    double x_ {}, y_ {}, z_ {};

public:
    Vector3() = default;

    explicit Vector3(double scalar);
    Vector3(double x, double y, double z);

    double& x();
    [[nodiscard]] const double& x() const;

    double& y();
    [[nodiscard]] const double& y() const;

    double& z();
    [[nodiscard]] const double& z() const;

    double& operator[](int index);
    double operator[](int index) const;

    Vector3 operator-() const;
    Vector3& operator+=(const Vector3& other);
    Vector3& operator*=(double t);
    Vector3& operator/=(double t);

    [[nodiscard]] double lengthSquared() const;
    [[nodiscard]] double length() const;

    static Vector3 random();
    static Vector3 random(double min, double max);

    bool nearZero();
};

using Point3 = Vector3;

std::ostream& operator<<(std::ostream& os, const Vector3& v);
Vector3 operator+(const Vector3& a, const Vector3& b);
Vector3 operator-(const Vector3& a, const Vector3& b);
Vector3 operator*(const Vector3& a, const Vector3& b);
Vector3 operator*(double t, const Vector3& v);
Vector3 operator*(const Vector3& v, double t);
Vector3 operator/(const Vector3& v, double t);

double dot(const Vector3& a, const Vector3& b);
Vector3 cross(const Vector3& a, const Vector3& b);
Vector3 unit(const Vector3& v);

Vector3 randomInUnitDisk();
Vector3 randomUnitVector();
Vector3 randomOnHemisphere(const Vector3& normal);

Vector3 reflect(const Vector3& in_direction, const Vector3& normalized_surface_normal);
Vector3 refract(const Vector3& normalized_in_direction, const Vector3& normalized_surface_normal, double eta_in_out_ratio);

#endif
