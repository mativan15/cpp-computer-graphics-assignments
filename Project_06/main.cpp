#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;
const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform vec2 offset;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x + offset.x, aPos.y + offset.y, aPos.z, 1.0);\n"
    "}\0";
const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 fragColor;"
    "void main()\n"
    "{\n"
    "   FragColor = fragColor;\n"
    //"   gl_PointCoord = vec2(0.5, 0.5);\n"
    "}\n\0";

float red = 1.0f;
float green = 0.5f;
float blue = 0.2f;
float alpha = 1.0f;

float offsetX = 0.0f;
float offsetY = 0.0f;

int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }


    // build and compile our shader program
    // ------------------------------------
    // vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    // fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    // check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    // link shaders
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // check for linking errors
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    float verticesCuad[] = {
        0.5f,  0.5f, 0.0f,  // top right
        0.5f, -0.4f, 0.0f,  // bottom right
       -0.5f, -0.4f, 0.0f,  // bottom left
       -0.5f,  0.5f, 0.0f,   // top left 
	   
	    0.7f,  0.5f, 0.0f,  //base der
        0.0f, 0.8f, 0.0f,  // punta
       -0.7f,  0.5f, 0.0f,   // base izq
	   
	   -0.40f,  0.20f, 0.0f,
	   -0.40f,  0.35f, 0.0f, // arriba izq
	   -0.15f,  0.35f, 0.0f, //
	   -0.15f,  0.20f, 0.0f,
	   
	   0.40f,  0.20f, 0.0f,
	   0.40f,  0.35f, 0.0f, // arriba der
	   0.15f,  0.35f, 0.0f, //
	   0.15f,  0.20f, 0.0f,
	   
	   -0.15f,  0.0f, 0.0f, // abajo izq
	   -0.15f,  -0.4f, 0.0f, //
	   0.15f,  -0.4f, 0.0f,
	   0.15f, 0.0f, 0.0f
	   

    };/*
	float verticesTrig[] = {
        -0.5f, -0.5f, 0.0f, // left  
         0.5f, -0.5f, 0.0f, // right 
         0.0f,  0.5f, 0.0f  // top   
    }; */
    unsigned int indices[] = {  // note that we start from 0!
    0, 1, 3,   // cuadrado casa
    1, 2, 3,    
    0,1,2,3, //lineas cuadrado

	4,5,6, //punta

    7,8,10, //ventana izq
    8,9,10,
    7,8,9,10, //lineas vent izq

    11,12,14, //ventana der
    12,13,14,
    11,12,13,14, //lineas vent der

    15,16,18, //puerta
    16,17,18,
    15,16,17,18 //lineas puerta
    };  

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCuad), verticesCuad, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0); 


    // uncomment this call to draw in wireframe polygons.
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glPointSize(5.0f);
    glLineWidth(2.0f);

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // draw our first triangle
        glUseProgram(shaderProgram);

        int offsetLocation = glGetUniformLocation(shaderProgram, "offset");
        glUniform2f(offsetLocation, offsetX, offsetY);

        int vertexColorLocation = glGetUniformLocation(shaderProgram, "fragColor");
		glUniform4f(vertexColorLocation, 1.0f, 0.0f, 0.0f, 1.0f);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

        //cuadrado casa 
        //relleno
        glUniform4f(vertexColorLocation, 0.0f, 1.0f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void *)(0 * sizeof(unsigned int)));
        //bordes
        glUniform4f(vertexColorLocation, 0.0f, 0.0f, 1.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, (void *)(6 * sizeof(unsigned int)));

        //techo casa 
        //relleno
        glUniform4f(vertexColorLocation, 0.0f, 1.0f, 1.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, (void *)(10 * sizeof(unsigned int)));
        //bordes
        glUniform4f(vertexColorLocation, 1.0f, 0.0f, 1.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_LINE_LOOP, 3, GL_UNSIGNED_INT, (void *)(10 * sizeof(unsigned int)));

        //ventana izq
        //relleno
        glUniform4f(vertexColorLocation, 0.0f, 0.0f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void *)(13 * sizeof(unsigned int)));
        //bordes
        glUniform4f(vertexColorLocation, 1.0f, 0.0f, 1.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, (void *)(19 * sizeof(unsigned int)));

        //ventana der
        //relleno
        glUniform4f(vertexColorLocation, 0.0f, 0.0f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void *)(23 * sizeof(unsigned int)));
        //bordes
        glUniform4f(vertexColorLocation, 1.0f, 0.0f, 1.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, (void *)(29 * sizeof(unsigned int)));

        //puerta
        //relleno
        glUniform4f(vertexColorLocation, 1.0f, 1.0f, 1.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void *)(33 * sizeof(unsigned int)));
        //bordes
        glUniform4f(vertexColorLocation, 0.0f, 0.0f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawElements(GL_LINE_LOOP, 4, GL_UNSIGNED_INT, (void *)(39 * sizeof(unsigned int)));

        //dibuja puntos
        glUniform4f(vertexColorLocation, 1.0f, 0.0f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawArrays(GL_POINTS, 0, 19); // 19 indices empieza en 0
        
		
		
        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window)
{
 float speed = 0.01f;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        offsetX -= speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        offsetX += speed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        offsetY += speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        offsetY -= speed;
  

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS){
        if (red == 1.0f)
            red = 0.0f;
        else
            red = 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS){
        if (green == 1.0f)
            green = 0.0f;
        else
            green = 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS){
        if (blue == 1.0f)
            blue = 0.0f;
        else
            blue = 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        if (alpha == 1.0f)
            alpha = 0.0f;
        else
            alpha = 1.0f;
    }

}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}