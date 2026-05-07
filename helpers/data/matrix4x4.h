#ifndef RASTERIZER_MATRIX_H
#define RASTERIZER_MATRIX_H

#include <cmath>
#include <initializer_list>

class matrix4x4
{
public:
    float m[4][4]{};
    
    matrix4x4();

    matrix4x4(std::initializer_list<float> list);

    float* operator[](int row);
    const float* operator[](int row) const;

    matrix4x4 operator*(const matrix4x4& other) const;

    [[nodiscard]] matrix4x4 transpose() const;

    static matrix4x4 identity();
};

#endif
