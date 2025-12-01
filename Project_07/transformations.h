// =============================================================================
//  transform_math.h — 2D transform math for OpenGL-style column-major matrices
//
//  No OpenGL headers: safe to include anywhere you need Mat4 / TRS only.
//  Convention matches glUniformMatrix4fv(..., GL_FALSE, ptr).
// =============================================================================

#ifndef TRANSFORM_MATH_H_INCLUDED
#define TRANSFORM_MATH_H_INCLUDED

#include <cmath>

constexpr float PI = 3.14159265358979323846f;

// -----------------------------------------------------------------------------
//  Mat4 — column-major 4x4
//
//  Indexing: columns are contiguous — m[0..3] = column 0, m[4..7] = column 1, ...
//  For a column vector p, transformed position is: p' = M * p (standard GL).
//
//  2D helpers use the XY plane (Z rotation).  Compose as: T * R * S so that scale
//  applies in local space, then rotation, then translation in world space:
//      p_world = T * R * S * p_local
//
//  3D helpers follow the same convention (column vectors, right-hand rule):
//      p_world = T * Rz * Ry * Rx * S * p_local  (one common order)
struct Mat4 {
    float m[16]{};

    static Mat4 identity() {
        Mat4 r{};
        r.m[0]  = 1.0f;
        r.m[5]  = 1.0f;
        r.m[10] = 1.0f;
        r.m[15] = 1.0f;
        return r;
    }

    // Translation in the XY plane (Z unchanged).
    static Mat4 translate2D(float tx, float ty) {
        Mat4 r = identity();
        r.m[12] = tx;
        r.m[13] = ty;
        return r;
    }

    // Counter-clockwise rotation around +Z (right-hand rule), radians.
    static Mat4 rotateZ(float rad) {
        const float c = std::cos(rad);
        const float s = std::sin(rad);
        Mat4 r       = identity();
        r.m[0] = c;
        r.m[1] = s;
        r.m[4] = -s;
        r.m[5] = c;
        return r;
    }

    // Non-uniform scale in X and Y (Z = 1).
    static Mat4 scale2D(float sx, float sy) {
        Mat4 r   = identity();
        r.m[0]  = sx;
        r.m[5]  = sy;
        return r;
    }

    static Mat4 scaleUniform(float s) { return scale2D(s, s); }

    // Translation in XYZ.
    static Mat4 translate3D(float tx, float ty, float tz) {
        Mat4 r = identity();
        r.m[12] = tx;
        r.m[13] = ty;
        r.m[14] = tz;
        return r;
    }

    // Rotation around +X, radians (right-hand rule).
    static Mat4 rotateX(float rad) {
        const float c = std::cos(rad);
        const float s = std::sin(rad);
        Mat4 r = identity();
        r.m[5]  = c;
        r.m[6]  = s;
        r.m[9]  = -s;
        r.m[10] = c;
        return r;
    }

    // Rotation around +Y, radians (right-hand rule).
    static Mat4 rotateY(float rad) {
        const float c = std::cos(rad);
        const float s = std::sin(rad);
        Mat4 r = identity();
        r.m[0]  = c;
        r.m[2]  = -s;
        r.m[8]  = s;
        r.m[10] = c;
        return r;
    }

    // Non-uniform scale in XYZ.
    static Mat4 scale3D(float sx, float sy, float sz) {
        Mat4 r = identity();
        r.m[0]  = sx;
        r.m[5]  = sy;
        r.m[10] = sz;
        return r;
    }

    Mat4 operator*(const Mat4& b) const {
        Mat4 c{};
        for (int j = 0; j < 4; ++j) {
            for (int i = 0; i < 4; ++i) {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k)
                    sum += m[k * 4 + i] * b.m[j * 4 + k];
                c.m[j * 4 + i] = sum;
            }
        }
        return c;
    }

    const float* data() const { return m; }
};

//2D TRS order T * R * S
inline Mat4 trs2D(float tx, float ty, float rotationZRad, float uniformScale) {
    return Mat4::translate2D(tx, ty) * Mat4::rotateZ(rotationZRad) * Mat4::scaleUniform(uniformScale);
}

//3D TRS order T * Rz * Ry * Rx * S.
inline Mat4 trs3D(float tx, float ty, float tz,
                  float rotXRad, float rotYRad, float rotZRad,
                  float sx, float sy, float sz) {
    return Mat4::translate3D(tx, ty, tz) *
           Mat4::rotateZ(rotZRad) *
           Mat4::rotateY(rotYRad) *
           Mat4::rotateX(rotXRad) *
           Mat4::scale3D(sx, sy, sz);
}


struct Transform {
    Mat4 matrix = Mat4::identity();
};

#endif
