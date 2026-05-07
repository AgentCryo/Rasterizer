#ifndef RASTERIZER_QUATERNION_H
#define RASTERIZER_QUATERNION_H

#include <cmath>
#include "vec3.h"
#include "matrix4x4.h"

class quaternion {
public:
    float w, x, y, z;

    quaternion() : w(1), x(0), y(0), z(0) {}
    quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

    static quaternion identity() { return {1,0,0,0}; }

    [[nodiscard]] quaternion conjugate() const {
        return {w, -x, -y, -z};
    }
    
    [[nodiscard]] quaternion normalized() const {
        float len = std::sqrt(w*w + x*x + y*y + z*z);
        return {w/len, x/len, y/len, z/len};
    }
    
    quaternion operator*(const quaternion& q) const {
        return {
            w*q.w - x*q.x - y*q.y - z*q.z,
            w*q.x + x*q.w + y*q.z - z*q.y,
            w*q.y - x*q.z + y*q.w + z*q.x,
            w*q.z + x*q.y - y*q.x + z*q.w
        };
    }
    
    vec3 operator*(const vec3& v) const {
        quaternion p(0, v.x, v.y, v.z);
        quaternion r = (*this) * p * this->conjugate();
        return { r.x, r.y, r.z };
    }

    static quaternion fromAxisAngle(const vec3& axis, float angleRad) {
        float s = std::sin(angleRad * 0.5f);
        return {
            std::cos(angleRad * 0.5f),
            axis.x * s,
            axis.y * s,
            axis.z * s
        };
    }

    [[nodiscard]] matrix4x4 toMatrix() const {
        float xx = x*x, yy = y*y, zz = z*z;
        float xy = x*y, xz = x*z, yz = y*z;
        float wx = w*x, wy = w*y, wz = w*z;

        return matrix4x4({
            1 - 2*(yy + zz), 2*(xy + wz),     2*(xz - wy),     0,
            2*(xy - wz),     1 - 2*(xx + zz), 2*(yz + wx),     0,
            2*(xz + wy),     2*(yz - wx),     1 - 2*(xx + yy), 0,
            0,               0,               0,               1
        });
    }
};

#endif // RASTERIZER_QUATERNION_H
