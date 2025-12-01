// HECHO POR IVAN SARDON MEDINA
// GLAD must be included (via gl2d.h) after GLAD_GL_IMPLEMENTATION, before GLFW.
#define GLAD_GL_IMPLEMENTATION
#include "transformations.h"
#include "draw2D.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cmath>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void animacionPizza(float& acum);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);


vector<float> angX;
vector<float> angY;

int PIZZA_NUM_SECTORES = 8;  // pordefecto
const float PIZZA_R_CORTEZA = 0.7f;
const float PIZZA_R_QUESO = 0.65f;

static int g_selectedSlice = -1;
static vector<float> g_sliceDx;
static vector<float> g_sliceDy;

float offsetX = 0.0f;
float offsetY = 0.0f;

// Automatic “explode / contract” animation: scalar distance along each slice’s outward
// radial (angX, angY).  Separated from g_sliceDx/y so keyboard moves stay independent.
static float g_animRadialDist = 0.0f;
static bool  g_animExpanding  = true;

static constexpr float kAnimStep      = 0.0001f;  // NDC units per frame (same order as before)
static constexpr float kAnimMaxRadial = 0.12f;    // outward extent before reversing back to 0

namespace {

class SliceOutline : public Shape {
public:
    SliceOutline(float radius, float ang0, float ang1, int arcSeg) {
        if (arcSeg < 2) arcSeg = 2;
        vector<float> verts;
        verts.reserve((arcSeg + 1) * 3);
        for (int k = 0; k <= arcSeg; ++k) {
            float t = float(k) / float(arcSeg);
            float a = ang0 + t * (ang1 - ang0);
            verts.push_back(radius * cosf(a));
            verts.push_back(radius * sinf(a));
            verts.push_back(0.0f);
        }
        primitive = GL_LINE_LOOP;
        lineWidth = 2.0f;
        upload(verts);
    }
};

void buildOreganoWedgePairs(float maxR, float ang0, float ang1, int count, vector<pair<float, float>>& out) {
    static mt19937 rng(random_device{}());
    uniform_real_distribution<float> u(0.0f, 1.0f);
    out.clear();
    out.reserve(static_cast<size_t>(count));
    int placed = 0;
    int guard = 0;
    while (placed < count && guard < count * 50) {
        ++guard;
        float th = ang0 + u(rng) * (ang1 - ang0);
        float rad = maxR * sqrtf(u(rng));
        out.emplace_back(rad * cosf(th), rad * sinf(th));
        ++placed;
    }
}

}  // namespace

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    (void)mods;
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;

    double xd, yd;
    glfwGetCursorPos(window, &xd, &yd);

    int fbw, fbh;
    glfwGetFramebufferSize(window, &fbw, &fbh);
    if (fbw <= 0 || fbh <= 0) return;

    float xndc = float(2.0 * xd / double(fbw) - 1.0);
    float yndc = float(1.0 - 2.0 * yd / double(fbh));

    float px = xndc - offsetX;
    float py = yndc - offsetY;
    float rr = sqrtf(px * px + py * py);
    if (rr > PIZZA_R_CORTEZA) {
        g_selectedSlice = -1;
        return;
    }

    float ang = atan2f(py, px);
    if (ang < 0.0f) ang += 2.0f * PI;

    int sec = int(ang / (2.0f * PI / float(PIZZA_NUM_SECTORES)));
    if (sec >= PIZZA_NUM_SECTORES) sec = PIZZA_NUM_SECTORES - 1;
    if (sec < 0) sec = 0;
    g_selectedSlice = sec;
}

int main() {
    cout << "Ingrese numero de tajadas: ";
    cin >> PIZZA_NUM_SECTORES;
    bool inputReady = true;

    g_sliceDx.assign(PIZZA_NUM_SECTORES, 0.0f);
    g_sliceDy.assign(PIZZA_NUM_SECTORES, 0.0f);

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    const unsigned int SCR_WIDTH = 800;
    const unsigned int SCR_HEIGHT = 800;
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Pizza sectores", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        glfwTerminate();
        return -1;
    }

    const int Num = 100;
    int arcSeg = Num / PIZZA_NUM_SECTORES;
    if (arcSeg < 8) arcSeg = 8;

    const float wedge0 = 0.0f;
    const float wedge1 = 2.0f * PI / float(PIZZA_NUM_SECTORES);
    const float midAng = 0.5f * wedge1;
    const float halfSector = PI / float(PIZZA_NUM_SECTORES);

    const float baconAng = midAng - PI / 2.0f + 0.12f;
    const float rInt = 0.2f;
    const float rExt = 0.58f;
    float maxAncho = 2.0f * rInt * sinf(halfSector * 0.8f);
    float anchoR = 0.10f;
    float anchoW = 0.03f;
    if (anchoR > maxAncho) anchoR = maxAncho;
    if (anchoW > maxAncho) anchoW = maxAncho;

    const float pepRingR = 0.5f;
    const float pepR = 0.1f;
    const float pepLocalX = pepRingR * cosf(midAng - 0.25f);
    const float pepLocalY = pepRingR * sinf(midAng);

    vector<ShapeGroup> sliceGroups(PIZZA_NUM_SECTORES);
    vector<unique_ptr<SliceOutline>> sliceOutlines(PIZZA_NUM_SECTORES);

    cout << "angulos \n";
    angX.resize(PIZZA_NUM_SECTORES);
    angY.resize(PIZZA_NUM_SECTORES);

    for (int i = 0; i < PIZZA_NUM_SECTORES; ++i) {
        float a = 2.0f * PI * float(i) / float(PIZZA_NUM_SECTORES);
        float c = cosf(a);
        float s = sinf(a);
        cout << i << " cos: " << c << "   sin: " << s << endl;
        angX[i] = c;
        angY[i] = s;

        Wedge* crust = new Wedge(PIZZA_R_CORTEZA, wedge0, wedge1, arcSeg);
        crust->color = {0.72608f, 0.58123f, 0.38137f, 1.0f};
        sliceGroups[i].addOwned(unique_ptr<Shape>(crust));

        Wedge* cheese = new Wedge(PIZZA_R_QUESO, wedge0, wedge1, arcSeg);
        cheese->color = {0.84585f, 0.78521f, 0.57288f, 1.0f};
        sliceGroups[i].addOwned(unique_ptr<Shape>(cheese));

        RingStrip* baconR = new RingStrip(rInt, rExt, anchoR, baconAng);
        baconR->color = {0.81445f, 0.30884f, 0.3894f, 1.0f};
        sliceGroups[i].addOwned(unique_ptr<Shape>(baconR));

        RingStrip* baconW = new RingStrip(rInt, rExt, anchoW, baconAng + 0.025f);
        baconW->color = {0.9873f, 0.92773f, 0.87012f, 1.0f};
        sliceGroups[i].addOwned(unique_ptr<Shape>(baconW));

        Circle* pepperoni = new Circle(pepR, 24, true);
        pepperoni->transform.matrix = Mat4::translate2D(pepLocalX, pepLocalY);
        pepperoni->color = {0.74484f, 0.12769f, 0.020932f, 1.0f};
        sliceGroups[i].addOwned(unique_ptr<Shape>(pepperoni));

        vector<pair<float, float>> oreganoPts;
        buildOreganoWedgePairs(PIZZA_R_QUESO - 0.01f, wedge0, wedge1, 120, oreganoPts);
        Points* oregano = new Points(oreganoPts, 2.0f);
        oregano->color = {0.031058f, 0.20285f, 0.060777f, 1.0f};
        sliceGroups[i].addOwned(unique_ptr<Shape>(oregano));

        SliceOutline* outline = new SliceOutline(PIZZA_R_CORTEZA, wedge0, wedge1, arcSeg);
        outline->color = {1.0f, 1.0f, 0.2f, 1.0f};
        sliceOutlines[i] = unique_ptr<SliceOutline>(outline);
    }

    float acum = 0.f;  // updated each frame to current g_animRadialDist (for debugging / future use)
    while (!glfwWindowShouldClose(window) && inputReady) {
        processInput(window);
        animacionPizza(acum);

        glClearColor(0.1f, 0.2f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        for (int i = 0; i < PIZZA_NUM_SECTORES; ++i) {
            const float sliceAng = 2.0f * PI * float(i) / float(PIZZA_NUM_SECTORES);
            // Model = T_pan * T_userDrag * T_radialAnim * R_slice
            // (same net translation as before: pan + per-slice drag + outward along (angX,angY)*d).
            const float ax = angX[i] * g_animRadialDist;
            const float ay = angY[i] * g_animRadialDist;
            const Mat4 T_pan   = Mat4::translate2D(offsetX, offsetY);
            const Mat4 T_drag  = Mat4::translate2D(g_sliceDx[i], g_sliceDy[i]);
            const Mat4 T_rad   = Mat4::translate2D(ax, ay);
            const Mat4 R_slice = Mat4::rotateZ(sliceAng);
            sliceGroups[i].transform.matrix = T_pan * T_drag * T_rad * R_slice;

            sliceGroups[i].draw();

            if (g_selectedSlice == i) {
                sliceOutlines[i]->draw(sliceOutlines[i]->color, sliceGroups[i].transform.matrix);
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void animacionPizza(float& acum) {
    // Move all slices outward along their radial direction until kAnimMaxRadial, then
    // move back along the inverse direction to 0 and repeat.  g_animRadialDist is the
    // signed magnitude (0 .. kAnimMaxRadial) applied in the render loop as
    // Mat4::translate2D(angX[i]*d, angY[i]*d).
    if (g_animExpanding) {
        g_animRadialDist += kAnimStep;
        if (g_animRadialDist >= kAnimMaxRadial) {
            g_animRadialDist = kAnimMaxRadial;
            g_animExpanding  = false;
        }
    } else {
        g_animRadialDist -= kAnimStep;
        if (g_animRadialDist <= 0.0f) {
            g_animRadialDist = 0.0f;
            g_animExpanding  = true;
        }
    }
    acum = g_animRadialDist;
}

void processInput(GLFWwindow* window) {
    const float speed = 0.01f;  // velocidad movimiento

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

    if (g_selectedSlice >= 0 && g_selectedSlice < PIZZA_NUM_SECTORES) {
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) g_sliceDx[g_selectedSlice] -= speed;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) g_sliceDx[g_selectedSlice] += speed;
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) g_sliceDy[g_selectedSlice] += speed;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) g_sliceDy[g_selectedSlice] -= speed;
    } else {
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) offsetX -= speed;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) offsetX += speed;
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) offsetY += speed;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) offsetY -= speed;
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    (void)window;
    glViewport(0, 0, width, height);
}
