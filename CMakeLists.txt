cmake_minimum_required(VERSION 4.0)
project(Rasterizer)

set(CMAKE_CXX_STANDARD 20)

add_executable(Rasterizer main.cpp
        app.cpp
        app.h
        config.h
        helpers/data/matrix4x4.cpp
        helpers/data/matrix4x4.h
        camera.cpp
        camera.h
        helpers/data/vec3.h
        helpers/data/quaternion.h
        cameraController.h
)
