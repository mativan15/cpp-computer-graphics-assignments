// =============================================================================
//  draw3D.h - Simple 3D primitives built on top of draw2D.h
//
//  Reuses existing core infrastructure from draw2D.h:
//    - Shape (VAO/VBO/EBO upload and draw)
//    - Shader / defaultShader
//    - Color / Transform / Mat4
//
//  This header only adds geometry generators for 3D primitives:
//    - Cube
//    - Pyramid
//    - Sphere
//
//  Notes:
//  - The default shader from draw2D.h uses uModel only (no view/projection).
//    So 3D vertices still need to end up in clip-space [-1,1] unless you use a
//    custom shader with camera/projection matrices.
// =============================================================================

#ifndef DRAW3D_H_INCLUDED
#define DRAW3D_H_INCLUDED

#include "draw2D.h"

// -----------------------------------------------------------------------------
//  Cube centered at origin.
//  size = full edge length.
// -----------------------------------------------------------------------------
class Cube : public Shape {
public:
    Cube(float size = 1.0f, bool filled = true) {
        const float h = size * 0.5f;

        // 8 cube corners
        vector<float> verts = {
            -h, -h, -h,  // 0
             h, -h, -h,  // 1
             h,  h, -h,  // 2
            -h,  h, -h,  // 3
            -h, -h,  h,  // 4
             h, -h,  h,  // 5
             h,  h,  h,  // 6
            -h,  h,  h   // 7
        };

        vector<unsigned int> idx;
        if (filled) {
            // 12 triangles (2 per face)
            idx = {
                0, 1, 2,  0, 2, 3,  // back
                4, 6, 5,  4, 7, 6,  // front
                0, 4, 5,  0, 5, 1,  // bottom
                3, 2, 6,  3, 6, 7,  // top
                0, 3, 7,  0, 7, 4,  // left
                1, 5, 6,  1, 6, 2   // right
            };
            primitive = GL_TRIANGLES;
        } else {
            // 12 edges
            idx = {
                0, 1, 1, 2, 2, 3, 3, 0,  // back loop
                4, 5, 5, 6, 6, 7, 7, 4,  // front loop
                0, 4, 1, 5, 2, 6, 3, 7   // connectors
            };
            primitive = GL_LINES;
        }
        upload(verts, idx);
    }
};

// -----------------------------------------------------------------------------
//  Square-base pyramid centered around origin in XZ, with apex at +Y.
// -----------------------------------------------------------------------------
class Pyramid : public Shape {
public:
    Pyramid(float baseSize = 1.0f, float height = 1.0f, bool filled = true) {
        const float h = baseSize * 0.5f;
        const float yBase = -height * 0.5f;
        const float yApex =  height * 0.5f;

        // Base corners + apex
        vector<float> verts = {
            -h, yBase, -h,  // 0
             h, yBase, -h,  // 1
             h, yBase,  h,  // 2
            -h, yBase,  h,  // 3
             0, yApex,  0   // 4 apex
        };

        vector<unsigned int> idx;
        if (filled) {
            idx = {
                0, 1, 2,  0, 2, 3,  // base
                0, 1, 4,            // sides
                1, 2, 4,
                2, 3, 4,
                3, 0, 4
            };
            primitive = GL_TRIANGLES;
        } else {
            idx = {
                0, 1, 1, 2, 2, 3, 3, 0,  // base edges
                0, 4, 1, 4, 2, 4, 3, 4   // side edges
            };
            primitive = GL_LINES;
        }
        upload(verts, idx);
    }
};

// -----------------------------------------------------------------------------
//  UV sphere centered at origin.
//  stacks: latitude bands, slices: longitude bands.
// -----------------------------------------------------------------------------
class Sphere : public Shape {
public:
    Sphere(float radius = 0.5f, int stacks = 16, int slices = 24, bool filled = true) {
        if (stacks < 2) stacks = 2;
        if (slices < 3) slices = 3;

        vector<float> verts;
        verts.reserve(static_cast<size_t>((stacks + 1) * (slices + 1) * 3));

        for (int i = 0; i <= stacks; ++i) {
            const float v = float(i) / float(stacks);
            const float phi = PI * v;  // 0..PI
            const float y = radius * cos(phi);
            const float r = radius * sin(phi);

            for (int j = 0; j <= slices; ++j) {
                const float u = float(j) / float(slices);
                const float theta = 2.0f * PI * u;  // 0..2PI
                const float x = r * cos(theta);
                const float z = r * sin(theta);
                verts.push_back(x);
                verts.push_back(y);
                verts.push_back(z);
            }
        }

        const int row = slices + 1;
        vector<unsigned int> idx;

        if (filled) {
            idx.reserve(static_cast<size_t>(stacks * slices * 6));
            for (int i = 0; i < stacks; ++i) {
                for (int j = 0; j < slices; ++j) {
                    const unsigned int a = static_cast<unsigned int>(i * row + j);
                    const unsigned int b = static_cast<unsigned int>((i + 1) * row + j);
                    const unsigned int c = static_cast<unsigned int>((i + 1) * row + (j + 1));
                    const unsigned int d = static_cast<unsigned int>(i * row + (j + 1));
                    idx.push_back(a); idx.push_back(b); idx.push_back(c);
                    idx.push_back(a); idx.push_back(c); idx.push_back(d);
                }
            }
            primitive = GL_TRIANGLES;
        } else {
            // Latitude lines
            idx.reserve(static_cast<size_t>(stacks * slices * 4));
            for (int i = 0; i <= stacks; ++i) {
                for (int j = 0; j < slices; ++j) {
                    const unsigned int a = static_cast<unsigned int>(i * row + j);
                    const unsigned int b = static_cast<unsigned int>(i * row + (j + 1));
                    idx.push_back(a); idx.push_back(b);
                }
            }
            // Longitude lines
            for (int j = 0; j <= slices; ++j) {
                for (int i = 0; i < stacks; ++i) {
                    const unsigned int a = static_cast<unsigned int>(i * row + j);
                    const unsigned int b = static_cast<unsigned int>((i + 1) * row + j);
                    idx.push_back(a); idx.push_back(b);
                }
            }
            primitive = GL_LINES;
        }

        upload(verts, idx);
    }
};

#endif // DRAW3D_H_INCLUDED
