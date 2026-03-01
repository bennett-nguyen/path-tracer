#ifndef COLOR_HPP
#define COLOR_HPP

#include <fstream>
#include <cmath>

#include "vec3.hpp"
#include "interval.hpp"

using Color3 = Vector3;

double linearToGamma(double linear_component);
void printColor(std::ofstream& out_file, const Color3& c);

#endif