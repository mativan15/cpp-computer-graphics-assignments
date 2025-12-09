# Draw2D/Draw3D Library Guide

Complete usage guide for:

- `transformations.h`
- `draw2D.h`
- `draw3D.h`

This library is a lightweight OpenGL 3.3+ drawing toolkit with:

- Matrix/transform helpers (`Mat4`, `Transform`)
- Reusable shape base class (`Shape`)
- Built-in 2D primitives
- 3D primitives and generic mesh support

---

## 1) Requirements and Setup

### Dependencies

- OpenGL 3.3+
- GLAD (`<glad/gl.h>`)
- GLFW (for window/context, in your app)
- C++ standard library

### Include order in app

Typical use:

```cpp
#define GLAD_GL_IMPLEMENTATION
#include "transformations.h"
#include "draw2D.h"
#include "draw3D.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
```

Create shapes **after** a valid OpenGL context is created and GLAD is loaded.

### Recommended render state for 3D

```cpp
glEnable(GL_DEPTH_TEST);
glDepthFunc(GL_LESS);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
```

---

## 2) Math and Transforms (`transformations.h`)

### Constants

- `PI`

### `Mat4` (column-major, OpenGL-friendly)

Factory methods:

- `Mat4::identity()`
- `Mat4::translate2D(tx, ty)`
- `Mat4::rotateZ(rad)`
- `Mat4::scale2D(sx, sy)`
- `Mat4::scaleUniform(s)`
- `Mat4::translate3D(tx, ty, tz)`
- `Mat4::rotateX(rad)`
- `Mat4::rotateY(rad)`
- `Mat4::scale3D(sx, sy, sz)`

Operations:

- `Mat4 operator*(const Mat4&) const`
- `const float* data() const`

Helpers:

- `trs2D(tx, ty, rotationZRad, uniformScale)`  
  Composition: `T * R * S`
- `trs3D(tx, ty, tz, rotXRad, rotYRad, rotZRad, sx, sy, sz)`  
  Composition: `T * Rz * Ry * Rx * S`

### `Transform`

- `Transform::matrix` (defaults to identity)

Each `Shape` owns one `Transform`.

---

## 3) Core API (`draw2D.h`)

## 3.1 Color and Draw Modes

### `Color`

RGBA float struct:

```cpp
Color c{1, 0, 0, 1};
```

### `colors` namespace

Predefined constants: `White`, `Black`, `Red`, `Green`, `Blue`, `Yellow`, `Magenta`, `Cyan`, `Orange`, `Gray`.

### `DrawPrim`

- `Filled`
- `Lines`
- `Vertices`

Constructors for most primitives accept this to control raster style.

---

## 3.2 Shader Wrapper

### `UniformNames`

- `model` (default `"uModel"`)
- `color` (default `"uColor"`)

### `Shader`

Construct/create:

- `Shader()`
- `Shader(const char* vertSrc, const char* fragSrc, UniformNames names = {})`
- `static Shader adopt(GLuint program, UniformNames names = {})`

Use/rebuild:

- `use()`
- `buildFromSource(...)`

Notes:

- Move-enabled, copy-disabled
- Can own or adopt a GL program

Built-in defaults used automatically by shapes:

- `defaultShader()` for position-only geometry
- `defaultShaderVertexColor()` for geometry uploaded with per-vertex colors

---

## 3.3 Base Class: `Shape`

Public fields:

- `Color color`
- `Transform transform`
- `Shader* shader` (`nullptr` -> built-in default)
- `GLenum primitive`
- `float lineWidth`
- `float pointSize`

Public draw:

- `draw()`
- `draw(const Color& c, const Mat4& model)`

Protected upload helpers (for derived classes):

- `upload(const vector<float>& verts, const vector<unsigned int>& indices = {})`  
  (`verts` format: xyz xyz xyz...)
- `uploadWithColor(const vector<float>& interleavedPosColor, const vector<unsigned int>& indices = {})`  
  (`xyzrgba xyzrgba ...`)

---

## 4) 2D Primitives (`draw2D.h`)

All are centered at origin unless stated otherwise; position them with `transform.matrix`.

### `Circle`

```cpp
Circle(float radius, int segments = 64, DrawPrim prim = DrawPrim::Filled)
```

- Filled: triangle fan disc
- Lines: outline loop
- Vertices: perimeter points

### `Rectangle`

```cpp
Rectangle(float width, float height, DrawPrim prim = DrawPrim::Filled)
```

Axis-aligned, centered.

### `Triangle`

```cpp
Triangle(float x0, float y0, float x1, float y1, float x2, float y2,
         DrawPrim prim = DrawPrim::Filled)
```

### `RegularPolygon`

```cpp
RegularPolygon(float radius, int sides, DrawPrim prim = DrawPrim::Filled)
```

### `Wedge` (sector/pie slice)

```cpp
Wedge(float radius, float angle0, float angle1, int arcSegments = 32,
      DrawPrim prim = DrawPrim::Filled)
```

### `RingStrip`

```cpp
RingStrip(float rInner, float rOuter, float width, float angleRad,
          DrawPrim prim = DrawPrim::Filled)
```

Useful for radial strips.

### `Points`

```cpp
Points(const vector<pair<float,float>>& pts, float pointSz = 2.0f)
```

Static generators:

- `Points::randomInDisc(radius, count, pointSz = 2.0f, seed = 0)`
- `Points::randomInWedge(radius, angle0, angle1, count, pointSz = 2.0f, seed = 0)`

### `Line`

```cpp
Line(float x0, float y0, float x1, float y1, float width = 1.0f,
     DrawPrim prim = DrawPrim::Lines)
```

---

## 5) Grouping (`ShapeGroup`)

Container to transform/layout multiple shapes together.

Public API:

- `add(Shape* s)` non-owning
- `addOwned(unique_ptr<Shape> s)` owning
- `clear()`
- `size()`, `empty()`, `operator[](i)`
- `draw()`
- `setColor(Color)`

Layout helpers:

- `arrangeCircular(radius, startAngle = 0, faceOutward = false)`
- `arrangeLinear(spacing, angleRad = 0)`
- `arrangeGrid(cols, dx, dy)`

Group draw composition:

- `world = group.transform.matrix * child.transform.matrix`

---

## 6) 3D API (`draw3D.h`)

`draw3D.h` builds on `Shape` and `Mat4`.

Important note: built-in shader uses only `uModel` (no camera/projection).  
You can still draw 3D if vertices stay in clip space, or assign your own shader via `shape.shader`.

## 6.1 `GenShape` (generic 2D/3D geometry)

Constructors:

```cpp
GenShape(const vector<float>& vertices, int dims = 3,
         const vector<unsigned int>& indices = {},
         GLenum primitiveMode = GL_TRIANGLES)

GenShape(const vector<pair<float,float>>& points2D,
         const vector<unsigned int>& indices = {},
         GLenum primitiveMode = GL_TRIANGLES)
```

Runtime update:

```cpp
bool setGeometry(const vector<float>& vertices, int dims = 3,
                 const vector<unsigned int>& indices = {},
                 GLenum primitiveMode = GL_TRIANGLES)
```

- `dims = 2`: expects `[x,y,...]` and auto-expands to z=0
- `dims = 3`: expects `[x,y,z,...]`

## 6.2 `Cube`

Supports box dimensions and optional per-face colors.

Constructors:

```cpp
Cube(float width, float height, float depth, DrawPrim prim = DrawPrim::Filled)
Cube(float size = 1.0f, DrawPrim prim = DrawPrim::Filled)

Cube(float width, float height, float depth,
     const vector<Color>& faceColors, DrawPrim prim = DrawPrim::Filled)
Cube(float size, const vector<Color>& faceColors, DrawPrim prim = DrawPrim::Filled)
```

Face-color API:

- public member `vector<Color> faceColors`
- `bool setFaceColors(const vector<Color>& newFaceColors)` (size must be 6)
- `bool applyFaceColors()` (after direct edits)
- `void clearFaceColors()`

Face order:

1. back
2. front
3. bottom
4. top
5. left
6. right

## 6.3 `Pyramid`

Rectangular/square base with apex at +Y.

Constructors:

```cpp
Pyramid(float baseWidth, float baseDepth, float height,
        DrawPrim prim = DrawPrim::Filled)
Pyramid(float baseSize = 1.0f, float height = 1.0f,
        DrawPrim prim = DrawPrim::Filled)

Pyramid(float baseWidth, float baseDepth, float height,
        const vector<Color>& faceColors, DrawPrim prim = DrawPrim::Filled)
Pyramid(float baseSize, float height,
        const vector<Color>& faceColors, DrawPrim prim = DrawPrim::Filled)
```

Face-color API:

- public member `vector<Color> faceColors`
- `bool setFaceColors(const vector<Color>& newFaceColors)` (size must be 5)
- `bool applyFaceColors()`
- `void clearFaceColors()`

Face order:

1. base
2. side (0-1-apex)
3. side (1-2-apex)
4. side (2-3-apex)
5. side (3-0-apex)

## 6.4 `Sphere` / Ellipsoid

Constructors:

```cpp
Sphere(float radiusX, float radiusY, float radiusZ,
       int stacks = 16, int slices = 24, DrawPrim prim = DrawPrim::Filled)
Sphere(float radius = 0.5f,
       int stacks = 16, int slices = 24, DrawPrim prim = DrawPrim::Filled)
```

- Equal radii -> sphere
- Different radii -> ellipsoid

---

## 7) Common Usage Patterns

## 7.1 Basic shape setup

```cpp
Rectangle r(0.5f, 0.2f, DrawPrim::Filled);
r.color = colors::Cyan;
r.transform.matrix = Mat4::translate2D(0.2f, -0.1f) * Mat4::rotateZ(0.3f);
r.draw();
```

## 7.2 Per-face colored cube

```cpp
Cube c(0.5f, vector<Color>{
    colors::Red, colors::Green, colors::Blue,
    colors::Yellow, colors::Magenta, colors::Cyan
});
c.draw();
```

Update at runtime:

```cpp
c.faceColors[0] = colors::White;
c.applyFaceColors();
```

## 7.3 Generic indexed mesh

```cpp
GenShape mesh(
    vector<float>{
         0, 0.2f, 0,   -0.2f,-0.2f,0,   0.2f,-0.2f,0
    },
    3,
    vector<unsigned int>{0,1,2},
    GL_TRIANGLES
);
mesh.color = colors::Orange;
mesh.draw();
```

---

## 8) Best Practices and Notes

- Create/destroy shapes only while OpenGL context is valid.
- For 3D visualization, enable and clear depth buffer each frame.
- Keep transforms in this order for predictable behavior: `T * R * S`.
- Use custom shaders (`shape.shader = &myShader`) when you need camera/projection or lighting.
- `Shape` is move-only (copy disabled), so prefer pointers, `unique_ptr`, or move semantics.

---

## 9) Limitations (Current Design)

- Built-in shader has no view/projection uniforms.
- No normals/UV pipeline yet (only position and optional vertex color path).
- `GenShape` currently uploads position-only geometry (no per-vertex color overload).

These are good extension points for a future v2.

