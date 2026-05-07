#ifndef RASTERIZER_VEC3_H
#define RASTERIZER_VEC3_H
#include <cmath>

class vec3 {
public:
    float x, y, z;

    vec3() : x(0), y(0), z(0) {}
    vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    static vec3 identity() { return {0,0,0}; }

    vec3 operator+(const vec3& v) const { return {x + v.x, y + v.y, z + v.z}; }
    vec3 operator-(const vec3& v) const { return {x - v.x, y - v.y, z - v.z}; }

    vec3 operator*(const vec3& v) const { return {x * v.x, y * v.y, z * v.z}; }
    vec3 operator/(const vec3& v) const { return {x / v.x, y / v.y, z / v.z}; }

    vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    vec3 operator/(float s) const { return {x / s, y / s, z / s}; }

    vec3& operator+=(const vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    vec3& operator-=(const vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    vec3& operator/=(float s) { x /= s; y /= s; z /= s; return *this; }

    static float dot(const vec3& a, const vec3& b) {return a.x*b.x + a.y*b.y + a.z*b.z;}
    static vec3 cross(const vec3& a, const vec3& b) {return {a.y*b.z - a.z*b.y,a.z*b.x - a.x*b.z,a.x*b.y - a.y*b.x};}
    static float dist(const vec3& a, const vec3& b) {return std::sqrt((a.x - b.x)*(a.x - b.x) +(a.y - b.y)*(a.y - b.y) +(a.z - b.z)*(a.z - b.z));}
    static vec3 normalize(const vec3& v) {
        float len = std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
        if (len == 0) return {0,0,0};
        return {v.x/len, v.y/len, v.z/len};
    }
};

#endif // RASTERIZER_VEC3_H
