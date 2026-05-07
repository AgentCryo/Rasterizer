#ifndef RASTERIZER_CAMERACONTROLLER_H
#define RASTERIZER_CAMERACONTROLLER_H

#pragma once
#include "camera.h"
#include "helpers/data/vec3.h"
#include "helpers/data/quaternion.h"

class cameraController
{
public:
    void initialize(camera* cam) {
        camPtr = cam;
    }

    void updateInput(float deltaTime,
                     bool keyW, bool keyS,
                     bool keyA, bool keyD,
                     bool keySpace, bool keyCtrl,
                     bool keyShift,
                     float mouseDeltaX, float mouseDeltaY,
                     bool mouseGrabbed)
    {
        if (mouseGrabbed) {
            yaw   -= mouseDeltaX * sensitivity;
            pitch -= mouseDeltaY * sensitivity;

            if (pitch >  89.0f) pitch =  89.0f;
            if (pitch < -89.0f) pitch = -89.0f;
        }

        quaternion yawQ   = quaternion::fromAxisAngle({0,1,0}, yaw   * DEG2RAD);
        quaternion pitchQ = quaternion::fromAxisAngle({1,0,0}, pitch * DEG2RAD);

        orientation = yawQ * pitchQ;

        vec3 front = vec3::normalize(orientation * vec3(0,0,1));
        vec3 right = vec3::normalize(orientation * vec3(1,0,0));
        vec3 up    = vec3::normalize(orientation * vec3(0,1,0));

        float speed = keyShift ? sprintSpeed : baseSpeed;
        vec3 move = {0,0,0};

        if (keyW) move += front;
        if (keyS) move -= front;
        if (keyA) move += right;
        if (keyD) move -= right;
        if (keySpace) move -= up;
        if (keyCtrl)  move += up;

        if (vec3::dot(move, move) > 0.0f)
            move = vec3::normalize(move);

        position += move * speed * deltaTime;

        camPtr->setPosition(position);
        camPtr->setQuaternion(orientation);
        camPtr->update();
    }

    vec3 getPosition() const { return position; }
    quaternion getOrientation() const { return orientation; }

private:
    camera* camPtr = nullptr;

    vec3 position = {0,0,0};
    quaternion orientation = quaternion::identity();

    float pitch = 0.0f;
    float yaw   = 0.0f;

    const float baseSpeed   = 7.0f;
    const float sprintSpeed = 21.0f;
    const float sensitivity = 0.2f;

    static constexpr float DEG2RAD = 3.1415926535f / 180.0f;
};

#endif //RASTERIZER_CAMERACONTROLLER_H