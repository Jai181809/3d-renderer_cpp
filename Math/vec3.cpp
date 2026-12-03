#include "vec3.hpp"
#include <cmath>
using namespace std;

// Constructors
vec3::vec3() : e{0, 0, 0} {}   // initializing default constructor
vec3::vec3(double x, double y, double z) : e{x, y, z} {}   // initializing constructor

// Getters
double vec3::x() const { return e[0]; }   // functions to call elements of vectors (not changeable)
double vec3::y() const { return e[1]; }
double vec3::z() const { return e[2]; }

// Member functions
double vec3::mod() const {
    return sqrt(mod_squared());
}

double vec3::mod_squared() const {
    return x() * x() + y() * y() + z() * z();
}

vec3 vec3::operator-() const {
    return vec3(-x(), -y(), -z());
}

vec3 vec3::random(){
    return vec3(random_double(),random_double(),random_double());;

}
vec3 vec3::random(double min, double max){
    return vec3(random_double(min,max), random_double(min,max), random_double(min,max));
}


// Non-member operators
vec3 operator+(const vec3& u, const vec3& v) {   // here we called const as well as passsed vec3 by reference "&", which says that it wont copy(thus saving us space as we wont be making two another vectors "here u and v" as well time "copying takes time")
    return vec3(u.x() + v.x(), u.y() + v.y(), u.z() + v.z());  //and const helps us says that we wont mutate the orignal vector
}

vec3 unit(const vec3 &v){
    return v/v.mod() ;
}

vec3 operator-(const vec3& u, const vec3& v) {
    return vec3(u.x() - v.x(), u.y() - v.y(), u.z() - v.z());
}

vec3 operator*(double t, const vec3& u) {
    return vec3(u.x() * t, u.y() * t, u.z() * t);
}

vec3 operator/(const vec3& u, double t) {
    return vec3(u.x() / t, u.y() / t, u.z() / t);
}

double dot(const vec3& v, const vec3& u) {
    return (v.x() * u.x()) + (v.y() * u.y()) + (v.z() * u.z());
}

vec3 cross(const vec3& v, const vec3& u) {
    return vec3(
        (v.y() * u.z()) - (v.z() * u.y()),
        (v.z() * u.x()) - (v.x() * u.z()),
        (v.x() * u.y()) - (v.y() * u.x())
    );
}

vec3& operator+=(vec3& v, const vec3& u) {
    v = v + u;
    return v;
}

vec3 random_unitvector(){
    while (true){
        auto p = vec3::random(-1,1);
        auto lent = p.mod_squared();
        if(lent <= 1 && lent > 1e-160){
            return p/p.mod();
        }
    }
}

vec3 random_on_hemisphere(const vec3& normal) {  //gives a random 
    vec3 on_unit_sphere = random_unitvector();
    if (dot(on_unit_sphere, normal) >= 0.0) // In the same hemisphere as the normal
        return on_unit_sphere;
    else
        return -on_unit_sphere;
}