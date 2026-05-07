#include "matrix4x4.h"

matrix4x4::matrix4x4(){
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            m[r][c] = (r == c ? 1.0f : 0.0f);
}

matrix4x4::matrix4x4(std::initializer_list<float> list){
    int i = 0;
    for (float v : list){
        m[i / 4][i % 4] = v;
        i++;
    }
}

float* matrix4x4::operator[](const int row) {return m[row];}

const float* matrix4x4::operator[](const int row) const{return m[row];}

matrix4x4 matrix4x4::operator*(const matrix4x4& other) const{
    matrix4x4 result;
    for (int r = 0; r < 4; r++){
        for (int c = 0; c < 4; c++){
            result.m[r][c] = 0.0f;
            for (int k = 0; k < 4; k++) result.m[r][c] += m[r][k] * other.m[k][c];
        }
    }
    return result;
}

matrix4x4 matrix4x4::transpose() const{
    matrix4x4 t;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            t.m[r][c] = m[c][r];
    return t;
}

matrix4x4 matrix4x4::identity() {return {};}
