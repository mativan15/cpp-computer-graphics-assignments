// HECHO POR IVAN SARDON MEDINA
// GLAD must be included (via gl2d.h) after GLAD_GL_IMPLEMENTATION, before GLFW.
#define GLAD_GL_IMPLEMENTATION
#include "transformations.h"
#include "draw2D.h"
#include "draw3D.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <iostream>

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

bool paused = false;
bool prevSpacePressed = false;

int main() {
    // Window + OpenGL context setup.
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    const unsigned int SCR_WIDTH = 900;
    const unsigned int SCR_HEIGHT = 900;
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "library full demo", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        glfwTerminate();
        return -1;
    }
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // ---------------------------- 2D primitives demo ----------------------------
    Circle circle(0.10f, 64, DrawPrim::Filled);
    circle.color = colors::Orange;
    Rectangle rect(0.24f, 0.14f, DrawPrim::Lines);
    rect.color = colors::Cyan;
    rect.lineWidth = 2.0f;
    Triangle tri(-0.10f, -0.08f, 0.10f, -0.08f, 0.0f, 0.12f, DrawPrim::Filled);
    tri.color = colors::Yellow;
    RegularPolygon hex(0.11f, 6, DrawPrim::Lines);
    hex.color = colors::Magenta;
    hex.lineWidth = 2.0f;
    Wedge wedge(0.13f, -0.9f, 0.9f, 32, DrawPrim::Filled);
    wedge.color = colors::Green;
    RingStrip strip(0.05f, 0.14f, 0.08f, 0.7f, DrawPrim::Filled);
    strip.color = colors::Red;
    Points scatter = Points::randomInDisc(0.11f, 80, 3.0f, 12345);
    scatter.color = colors::White;
    Line segment(-0.12f, -0.10f, 0.12f, 0.10f, 3.0f, DrawPrim::Lines);
    segment.color = colors::Blue;
    Points scatterWedge = Points::randomInWedge(0.10f, -0.6f, 0.6f, 50, 3.0f, 777);
    scatterWedge.color = colors::Yellow;

    ShapeGroup group;
    group.add(&circle);
    group.add(&rect);
    group.add(&tri);
    group.add(&hex);
    group.add(&wedge);
    group.add(&strip);
    group.add(&scatter);
    group.add(&segment);
    group.add(&scatterWedge);
    group.addOwned(make_unique<Circle>(0.03f, 20, DrawPrim::Filled));
    group[9]->color = colors::White;

    // ---------------------------- 3D primitives demo ----------------------------
    Cube cubeFilled(0.30f, 0.22f, 0.18f, vector<Color>{
        colors::Red, colors::Green, colors::Blue,
        colors::Yellow, colors::Magenta, colors::Cyan
    });
    Cube cubeLines(0.30f, 0.22f, 0.18f, DrawPrim::Lines);
    cubeLines.color = {0.9f, 0.9f, 1.0f, 1.0f};
    cubeLines.lineWidth = 2.0f;
    Cube cubeVerts(0.30f, 0.22f, 0.18f, DrawPrim::Vertices);
    cubeVerts.color = colors::White;
    cubeVerts.pointSize = 5.0f;

    Pyramid pyramidFilled(0.30f, 0.18f, 0.30f, vector<Color>{
        colors::Gray, colors::Red, colors::Green, colors::Blue, colors::Yellow
    });
    Pyramid pyramidLines(0.30f, 0.18f, 0.30f, DrawPrim::Lines);
    pyramidLines.color = colors::Black;
    pyramidLines.lineWidth = 2.0f;
    Pyramid pyramidVerts(0.30f, 0.18f, 0.30f, DrawPrim::Vertices);
    pyramidVerts.color = colors::White;
    pyramidVerts.pointSize = 5.0f;

    Sphere sphereFilled(0.12f, 0.18f, 0.10f, 16, 24, DrawPrim::Filled);
    sphereFilled.color = {0.2f, 0.6f, 1.0f, 1.0f};
    Sphere sphereLines(0.12f, 0.18f, 0.10f, 16, 24, DrawPrim::Lines);
    sphereLines.color = colors::Magenta;
    sphereLines.lineWidth = 1.5f;
    Sphere sphereVerts(0.12f, 0.18f, 0.10f, 12, 18, DrawPrim::Vertices);
    sphereVerts.color = colors::White;
    sphereVerts.pointSize = 3.0f;

    // ---------------------------- Generic mesh demo ----------------------------
    GenShape gen2D(
        vector<float>{-0.10f, -0.08f, 0.10f, -0.08f, 0.0f, 0.11f},
        2, {}, GL_TRIANGLES
    );
    gen2D.color = {1.0f, 0.9f, 0.2f, 1.0f};

    GenShape gen3D(
        vector<float>{
             0.00f,  0.14f,  0.00f,
            -0.12f, -0.10f, -0.08f,
             0.12f, -0.10f, -0.08f,
             0.00f, -0.10f,  0.13f
        },
        3,
        vector<unsigned int>{0,1,2, 0,2,3, 0,3,1, 1,3,2},
        GL_TRIANGLES
    );
    gen3D.color = {0.3f, 1.0f, 0.6f, 1.0f};

    float angle = 0.0f;
    float t = 0.0f;
    bool faceColorsActive = true;

    while (!glfwWindowShouldClose(window)) {
        // Global animation time (paused with SPACE).
        if (!paused) {
            angle += 0.01f;
            t += 0.02f;
        }

        processInput(window);
        glClearColor(0.1f, 0.2f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Cycle all ShapeGroup layout helpers over time.
        const float phase = fmod(t, 6.0f);
        if (phase < 2.0f) {
            group.arrangeCircular(0.18f, angle, true);
            group.transform.matrix = Mat4::translate2D(-0.68f, 0.62f);
        } else if (phase < 4.0f) {
            group.arrangeLinear(0.08f, 0.3f + 0.5f * sin(t * 0.7f));
            group.transform.matrix = Mat4::translate2D(-0.68f, 0.62f);
        } else {
            group.arrangeGrid(4, 0.12f, 0.12f);
            group.transform.matrix = Mat4::translate2D(-0.68f, 0.62f);
        }

        // Runtime per-face color animation for Cube/Pyramid.
        if (faceColorsActive) {
            cubeFilled.setFaceColors({
                {0.5f + 0.5f * sin(t + 0.0f), 0.2f, 0.8f, 1.0f},
                {0.2f, 0.5f + 0.5f * sin(t + 1.0f), 0.8f, 1.0f},
                {0.2f, 0.8f, 0.5f + 0.5f * sin(t + 2.0f), 1.0f},
                {0.5f + 0.5f * sin(t + 3.0f), 0.7f, 0.2f, 1.0f},
                {0.8f, 0.5f + 0.5f * sin(t + 4.0f), 0.2f, 1.0f},
                {0.8f, 0.2f, 0.5f + 0.5f * sin(t + 5.0f), 1.0f}
            });
            pyramidFilled.setFaceColors({
                {0.3f, 0.3f, 0.3f, 1.0f},
                {0.5f + 0.5f * sin(t + 0.0f), 0.1f, 0.1f, 1.0f},
                {0.1f, 0.5f + 0.5f * sin(t + 1.7f), 0.1f, 1.0f},
                {0.1f, 0.1f, 0.5f + 0.5f * sin(t + 3.4f), 1.0f},
                {0.5f + 0.5f * sin(t + 5.1f), 0.5f, 0.1f, 1.0f}
            });
            if (cubeFilled.faceColors.size() == 6) {
                cubeFilled.faceColors[0].a = 1.0f;
                cubeFilled.applyFaceColors();
            }
        } else {
            cubeFilled.clearFaceColors();
            pyramidFilled.clearFaceColors();
            faceColorsActive = true;
        }

        Mat4 rotX = Mat4::rotateX(-0.6f);
        Mat4 rotY = Mat4::rotateY(angle);

        Mat4 txCube   = Mat4::translate3D(0.62f,  0.35f, 0.0f);
        Mat4 txPyr    = Mat4::translate3D(0.62f,  0.00f, 0.0f);
        Mat4 txSphere = Mat4::translate3D(0.62f, -0.35f, 0.0f);

        // Shared rotation over each 3D family (filled/lines/vertices).
        cubeFilled.transform.matrix = txCube * rotX * rotY;
        cubeLines.transform.matrix = txCube * rotX * rotY;
        cubeVerts.transform.matrix = txCube * rotX * rotY;

        pyramidFilled.transform.matrix = txPyr * rotX * rotY;
        pyramidLines.transform.matrix = txPyr * rotX * rotY;
        pyramidVerts.transform.matrix = txPyr * rotX * rotY;

        sphereFilled.transform.matrix = txSphere * rotX * rotY;
        sphereLines.transform.matrix = txSphere * rotX * rotY;
        sphereVerts.transform.matrix = txSphere * rotX * rotY;

        vector<float> tri2D = {
            -0.10f, -0.08f,
             0.10f, -0.08f,
             0.00f,  0.10f + 0.03f * sin(t * 2.0f)
        };
        // GenShape supports runtime geometry replacement.
        gen2D.setGeometry(tri2D, 2, {}, GL_TRIANGLES);
        gen2D.transform.matrix = Mat4::translate2D(0.0f, 0.72f) * Mat4::rotateZ(-1.2f * angle);
        gen3D.transform.matrix = Mat4::translate3D(0.0f, -0.72f, 0.0f) * Mat4::rotateY(angle) * Mat4::rotateX(0.5f);

        group.draw();
        cubeFilled.draw();
        cubeLines.draw();
        cubeVerts.draw();
        pyramidFilled.draw();
        pyramidLines.draw();
        pyramidVerts.draw();
        sphereFilled.draw();
        sphereLines.draw();
        sphereVerts.draw();
        gen2D.draw();
        gen3D.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window) {
    // ESC closes. SPACE toggles pause (edge-triggered).
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    bool spacePressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
    if (spacePressed && !prevSpacePressed) {
        paused = !paused;
    }
    prevSpacePressed = spacePressed;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    (void)window;
    glViewport(0, 0, width, height);
}
