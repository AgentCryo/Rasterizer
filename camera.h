#ifndef RASTERIZER_CAMERA_H
#define RASTERIZER_CAMERA_H

#include <cmath>
#include <cstdint>
#include <iostream>

#include "helpers/data/matrix4x4.h"
#include "helpers/data/vec3.h"
#include "helpers/data/quaternion.h"

class camera {

public:
    void update() {
        viewMatrix = lookAtLH_Quat(position, rotation);
    }

    void setFovXInDegrees(const float fov) {
        fovXDeg = fov;
        projMatrix = perspectiveLH_FovX(fovXDeg, aspect, znear, zfar);
    }

    void setQuaternion(const quaternion q){
        rotation = q;
    }
    [[nodiscard]] quaternion getQuaternion() const {return rotation;}

    void setPosition(const vec3 pos){
        std::cout << "camera pos X: " << pos.x << std::endl;
        position = pos;
    }
    [[nodiscard]] vec3 getPosition() const {return position;}

    [[nodiscard]] matrix4x4 getProjectionMatrix() const {return projMatrix;}
    [[nodiscard]] matrix4x4 getViewMatrix() const {return viewMatrix;}
    [[nodiscard]] matrix4x4 getViewProjectionMatrix() const {return projMatrix * viewMatrix;}

private:
    vec3 position = {0,0,0};
    quaternion rotation = quaternion::identity();

    float fovXDeg = 90.0f;
    float aspect  = 1.0f;
    float znear   = 0.1f;
    float zfar    = 1000.0f;

    matrix4x4 viewMatrix;
    matrix4x4 projMatrix;

    static matrix4x4 perspectiveLH_FovX(float fovX, float aspect, float znear, float zfar)
    {
        float fovY = 2.0f * std::atan(std::tan(fovX * 0.5f) / aspect);
        float f = 1.0f / std::tan(fovY * 0.5f);

        return matrix4x4({
            f / aspect, 0, 0, 0,
            0, f, 0, 0,
            0, 0, zfar / (zfar - znear), 1,
            0, 0, (-znear * zfar) / (zfar - znear), 0
        });
    }

    static vec3 rotateVec(const quaternion& q, const vec3& v)
    {
        quaternion p(0, v.x, v.y, v.z);
        quaternion r = q * p * q.conjugate();
        return { r.x, r.y, r.z };
    }

    static matrix4x4 lookAtLH_Quat(const vec3& eye, const quaternion& rot)
    {
        vec3 forward = rotateVec(rot, vec3(0,0,1));
        vec3 right   = rotateVec(rot, vec3(1,0,0));
        vec3 up      = rotateVec(rot, vec3(0,1,0));

        return matrix4x4({
            right.x,   right.y,   right.z,   -vec3::dot(right, eye),
            up.x,      up.y,      up.z,      -vec3::dot(up, eye),
            forward.x, forward.y, forward.z, -vec3::dot(forward, eye),
            0,         0,         0,         1
        });
    }

};

#endif // RASTERIZER_CAMERA_H
