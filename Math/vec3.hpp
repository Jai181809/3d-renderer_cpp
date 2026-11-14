#pragma once

#include <iostream>
#include <random>


inline double random_double() {
    // Returns a random real in [0,1).
    return rand() / (RAND_MAX + 1.0);
}

inline double random_double(double min, double max) {
    // Returns a random real in [min,max).
    return min + (max-min)*random_double();
}

class vec3 {
public:
    double e[3];

    vec3();
    vec3(double x, double y, double z);

    double x() const;
    double y() const;
    double z() const;

    double mod() const;
    double mod_squared() const;

    vec3 operator-() const;
    static vec3 random();
    static vec3 random(double min, double max);
};

// Non-member operator declarations
vec3 operator+(const vec3& u, const vec3& v);
vec3 operator-(const vec3& u, const vec3& v);
vec3 operator*(double t, const vec3& u);
vec3 operator/(const vec3& u, double t);
vec3 unit(const vec3 &v) ;
vec3 random_unitvector();
vec3 random_on_hemisphere(const vec3& normal);

double dot(const vec3& v, const vec3& u);
vec3 cross(const vec3& v, const vec3& u);

vec3& operator+=(vec3& v, const vec3& u);