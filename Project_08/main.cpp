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

float saltoY(float X) {
    return X*X;
}

bool pausar = false;

int main() {
    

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
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "dibujo 3D", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    //glfwSetMouseButtonCallback(window, mouse_button_callback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        glfwTerminate();
        return -1;
    }
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    
	Cube* cubo1 = new Cube(0.4f, vector<Color>{
	    colors::Red, colors::Green, colors::Blue,
	    colors::Yellow, colors::Magenta, colors::Cyan},DrawPrim::Filled);
	Cube* cubo2 = new Cube(0.4,DrawPrim::Lines);
	cubo2->color = {0.5f, 0.5f, 1.0f, 1.0f};
    Cube* cubo3 = new Cube(0.4,DrawPrim::Vertices);
    cubo3->color = {1.0f, 1.0f, 1.0f, 1.0f};
	
	Pyramid* pira1 = new Pyramid(0.4, 0.4, DrawPrim::Filled);
	pira1->color = {1.0f, 0.0f, 0.0f, 1.0f};
	Pyramid* pira2 = new Pyramid(0.4, 0.4, DrawPrim::Lines);
	pira2->color = {0.0f, 0.0f, 0.0f, 1.0f};
    Pyramid* pira3 = new Pyramid(0.4, 0.4, DrawPrim::Vertices);
    pira3->color = {1.0f, 1.0f, 1.0f, 1.0f};
	
    Sphere* esf1 = new Sphere(0.2, 16,15,DrawPrim::Filled);
	esf1->color = {0.0f, 0.0f, 1.0f, 1.0f};
	Sphere* esf2 = new Sphere(0.2, 16,15,DrawPrim::Lines);
	esf2->color = {1.0f, 0.0f, 1.0f, 1.0f};
    Sphere* esf3 = new Sphere(0.2, 16,15,DrawPrim::Vertices);
    esf3->color = {1.0f, 1.0f, 1.0f, 1.0f};

    // GenShape example 1: 2D triangle (no indices).
    GenShape* gen2D = new GenShape(
        vector<float>{
            -0.12f, -0.10f,
             0.12f, -0.10f,
             0.00f,  0.12f
        },
        2,
        {},
        GL_TRIANGLES
    );
    gen2D->color = {1.0f, 0.85f, 0.2f, 1.0f};

    // GenShape example 2: indexed 3D tetrahedron.
    GenShape* gen3D = new GenShape(
        vector<float>{
             0.00f,  0.18f,  0.00f,  // apex
            -0.16f, -0.12f, -0.12f,  // base 1
             0.16f, -0.12f, -0.12f,  // base 2
             0.00f, -0.12f,  0.18f   // base 3
        },
        3,
        vector<unsigned int>{
            0, 1, 2,
            0, 2, 3,
            0, 3, 1,
            1, 3, 2
        },
        GL_TRIANGLES
    );
    gen3D->color = {0.35f, 1.0f, 0.65f, 1.0f};
	
	float angulo = 0.f;
	float tiempo1 = 0.f;
	float salto = 0.f;
    float colorTime = 0.f;
	

    while (!glfwWindowShouldClose(window)) {
        angulo += 0.01f;
		if(angulo > 2*PI) angulo = 0.f;

        tiempo1 += 0.007f;
        if(tiempo1 > 1) tiempo1 = 0.f;
        salto = saltoY(tiempo1);
        colorTime += 0.02f;
        //if()
        processInput(window);

        glClearColor(0.1f, 0.2f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		
		Mat4 rotX = Mat4::rotateX(-0.5);
		Mat4 rotY = Mat4::rotateY(angulo);

        Mat4 tra1 = Mat4::translate2D(0.6, salto-0.3);
        Mat4 tra2 = Mat4::translate2D(-0.6, salto-0.3);
        Mat4 tra3 = Mat4::translate2D(0.f, salto-0.3);
        if(pausar) {
            tra1 = Mat4::translate2D(0.6, 0-0.3);
            tra2 = Mat4::translate2D(-0.6, 0-0.3);
            tra3 = Mat4::translate2D(0.f, 0-0.3);
            angulo = 0.f;
            tiempo1 = 0.f;
            colorTime = 0.f;
        }

        // Demo: runtime face-color updates on filled shapes.
        vector<Color> cubePalette = {
            {0.5f + 0.5f * sin(colorTime + 0.0f), 0.2f, 0.9f, 1.0f},
            {0.2f, 0.5f + 0.5f * sin(colorTime + 1.0f), 0.9f, 1.0f},
            {0.2f, 0.9f, 0.5f + 0.5f * sin(colorTime + 2.0f), 1.0f},
            {0.5f + 0.5f * sin(colorTime + 3.0f), 0.7f, 0.2f, 1.0f},
            {0.8f, 0.5f + 0.5f * sin(colorTime + 4.0f), 0.2f, 1.0f},
            {0.8f, 0.2f, 0.5f + 0.5f * sin(colorTime + 5.0f), 1.0f}
        };
        cubo1->setFaceColors(cubePalette);

        vector<Color> pyramidPalette = {
            {0.3f, 0.3f, 0.3f, 1.0f},  // base
            {0.5f + 0.5f * sin(colorTime + 0.0f), 0.1f, 0.1f, 1.0f},
            {0.1f, 0.5f + 0.5f * sin(colorTime + 1.6f), 0.1f, 1.0f},
            {0.1f, 0.1f, 0.5f + 0.5f * sin(colorTime + 3.2f), 1.0f},
            {0.5f + 0.5f * sin(colorTime + 4.8f), 0.5f + 0.5f * sin(colorTime), 0.1f, 1.0f}
        };
        pira1->setFaceColors(pyramidPalette);
            
		
		 
		cubo1->transform.matrix = tra1* rotX * rotY ;
		cubo2->transform.matrix = tra1* rotX * rotY ;
		cubo3->transform.matrix = tra1* rotX * rotY ;
		pira1->transform.matrix = tra3 * rotX * rotY;
		pira2->transform.matrix = tra3 * rotX * rotY;
        pira3->transform.matrix = tra3 * rotX * rotY;
		esf1->transform.matrix = tra2 * rotX * rotY;
		esf2->transform.matrix = tra2 * rotX * rotY;
        esf3->transform.matrix = tra2 * rotX * rotY;
        gen2D->transform.matrix = Mat4::translate2D(0.0f, 0.62f) * Mat4::rotateZ(-angulo * 1.5f);
        gen3D->transform.matrix = Mat4::translate3D(0.0f, -0.72f, 0.0f) * Mat4::rotateY(angulo) * Mat4::rotateX(0.5f);
		
		cubo1->draw();
		cubo2->draw();
        cubo3->draw();
		pira1->draw();
		pira2->draw();
        pira3->draw();
		esf1->draw();
		esf2->draw();
        esf3->draw();
        gen2D->draw();
        gen3D->draw();


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}


void processInput(GLFWwindow* window) {
    const float speed = 0.01f;  // velocidad movimiento

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) pausar = !pausar;

}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    (void)window;
    glViewport(0, 0, width, height);
}
