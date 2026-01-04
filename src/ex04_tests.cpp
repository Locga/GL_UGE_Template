#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/Program.hpp>
#include <glimac/FilePath.hpp>
#include <glimac/glm.hpp>
#include <cstddef>
#include <vector>
#include <glimac/Image.hpp>
#include <glimac/common.hpp>

int window_width  = 800;
int window_height = 800;

static void key_callback(GLFWwindow* window, int key, int /*scancode*/, int /*action*/, int /*mods*/)
{
    if(key = GLFW_KEY_Q){
        glfwSetWindowShouldClose(window, true);
    } 
}

static void mouse_button_callback(GLFWwindow* /*window*/, int /*button*/, int /*action*/, int /*mods*/)
{
}

static void scroll_callback(GLFWwindow* /*window*/, double /*xoffset*/, double /*yoffset*/)
{
}

static void cursor_position_callback(GLFWwindow* /*window*/, double /*xpos*/, double /*ypos*/)
{
}

static void size_callback(GLFWwindow* /*window*/, int width, int height)
{
    window_width  = width;
    window_height = height;
}

struct Vertex2DColor{
    Vertex2DColor(){};
    Vertex2DColor(glm::vec2 _position, glm::vec3 _color) :position(_position), color(_color){};
    glm::vec2 position;
    glm::vec3 color;
};

int main(int argc, char **argv)
{
    /* Initialize the library */
    if (!glfwInit()) {
        return -1;
    }

    /* Create a window and its OpenGL context */
// #ifdef __APPLE__
//     /* We need to explicitly ask for a 3.3 context on Mac */
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
// #endif
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, "TP1", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    /* Intialize glad (loads the OpenGL functions) */
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        return -1;
    }

    glimac::FilePath applicationPath(argv[0]);
    glimac::Program program = loadProgram(applicationPath.dirPath() + "src/shaders/triangle.vs.glsl",
                              applicationPath.dirPath() + "src/shaders/triangle.fs.glsl");
    program.use();
    //auto imageMur = loadImage(applicationPath.dirPath() + "src/textures/mur.jpeg");

    /*GLuint im;
    glGenTextures(1, &im);
    glBindTexture(GL_TEXTURE_2D, im);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(0, im);
    
    auto uTexture = glGetUniformLocation(program.getGLId(), "uTexture");
    glUniform1i(uTexture, 0);*/

    /* Hook input callbacks */
    glfwSetKeyCallback(window, &key_callback);
    glfwSetMouseButtonCallback(window, &mouse_button_callback);
    glfwSetScrollCallback(window, &scroll_callback);
    glfwSetCursorPosCallback(window, &cursor_position_callback);
    glfwSetWindowSizeCallback(window, &size_callback);

    /*********************************
     * HERE SHOULD COME THE INITIALIZATION CODE
     *********************************/

    glimac::ShapeVertex cubeVertices[] = {
        // ---- Face arrière (Z-) ----
        {{-0.5f,-0.5f,-0.5f}, { 0, 0,-1}, {0,0}},
        {{ 0.5f,-0.5f,-0.5f}, { 0, 0,-1}, {1,0}},
        {{ 0.5f, 0.5f,-0.5f}, { 0, 0,-1}, {1,1}},
        {{ 0.5f, 0.5f,-0.5f}, { 0, 0,-1}, {1,1}},
        {{-0.5f, 0.5f,-0.5f}, { 0, 0,-1}, {0,1}},
        {{-0.5f,-0.5f,-0.5f}, { 0, 0,-1}, {0,0}},

        // ---- Face avant (Z+) ----
        {{-0.5f,-0.5f, 0.5f}, { 0, 0, 1}, {0,0}},
        {{ 0.5f,-0.5f, 0.5f}, { 0, 0, 1}, {1,0}},
        {{ 0.5f, 0.5f, 0.5f}, { 0, 0, 1}, {1,1}},
        {{ 0.5f, 0.5f, 0.5f}, { 0, 0, 1}, {1,1}},
        {{-0.5f, 0.5f, 0.5f}, { 0, 0, 1}, {0,1}},
        {{-0.5f,-0.5f, 0.5f}, { 0, 0, 1}, {0,0}},

        // ---- Face gauche (X-) ----
        {{-0.5f, 0.5f, 0.5f}, {-1, 0, 0}, {1,1}},
        {{-0.5f, 0.5f,-0.5f}, {-1, 0, 0}, {0,1}},
        {{-0.5f,-0.5f,-0.5f}, {-1, 0, 0}, {0,0}},
        {{-0.5f,-0.5f,-0.5f}, {-1, 0, 0}, {0,0}},
        {{-0.5f,-0.5f, 0.5f}, {-1, 0, 0}, {1,0}},
        {{-0.5f, 0.5f, 0.5f}, {-1, 0, 0}, {1,1}},

        // ---- Face droite (X+) ----
        {{ 0.5f, 0.5f, 0.5f}, { 1, 0, 0}, {1,1}},
        {{ 0.5f, 0.5f,-0.5f}, { 1, 0, 0}, {0,1}},
        {{ 0.5f,-0.5f,-0.5f}, { 1, 0, 0}, {0,0}},
        {{ 0.5f,-0.5f,-0.5f}, { 1, 0, 0}, {0,0}},
        {{ 0.5f,-0.5f, 0.5f}, { 1, 0, 0}, {1,0}},
        {{ 0.5f, 0.5f, 0.5f}, { 1, 0, 0}, {1,1}},

        // ---- Face bas (Y-) ----
        {{-0.5f,-0.5f,-0.5f}, { 0,-1, 0}, {0,1}},
        {{ 0.5f,-0.5f,-0.5f}, { 0,-1, 0}, {1,1}},
        {{ 0.5f,-0.5f, 0.5f}, { 0,-1, 0}, {1,0}},
        {{ 0.5f,-0.5f, 0.5f}, { 0,-1, 0}, {1,0}},
        {{-0.5f,-0.5f, 0.5f}, { 0,-1, 0}, {0,0}},
        {{-0.5f,-0.5f,-0.5f}, { 0,-1, 0}, {0,1}},

        // ---- Face haut (Y+) ----
        {{-0.5f, 0.5f,-0.5f}, { 0, 1, 0}, {0,1}},
        {{ 0.5f, 0.5f,-0.5f}, { 0, 1, 0}, {1,1}},
        {{ 0.5f, 0.5f, 0.5f}, { 0, 1, 0}, {1,0}},
        {{ 0.5f, 0.5f, 0.5f}, { 0, 1, 0}, {1,0}},
        {{-0.5f, 0.5f, 0.5f}, { 0, 1, 0}, {0,0}},
        {{-0.5f, 0.5f,-0.5f}, { 0, 1, 0}, {0,1}},
    };

GLuint VAO, VBO;
glGenVertexArrays(1, &VAO);
glGenBuffers(1, &VBO);

glBindVertexArray(VAO);
glBindBuffer(GL_ARRAY_BUFFER, VBO);
glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(glimac::ShapeVertex), (void*)offsetof(glimac::ShapeVertex, position));
glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(glimac::ShapeVertex), (void*)offsetof(glimac::ShapeVertex, normal));
glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(glimac::ShapeVertex), (void*)offsetof(glimac::ShapeVertex, texCoords));
glEnableVertexAttribArray(0);

glm::mat4 model = glm::mat4(1.0f);
model = glm::rotate(model,
    (float)glfwGetTime(),
    glm::vec3(0.5f, 1.0f, 0.0f));

glm::mat4 view = glm::translate(
    glm::mat4(1.0f),
    glm::vec3(0.0f, 0.0f, -3.0f));

glm::mat4 projection = glm::perspective(
    glm::radians(45.0f),
    800.0f / 600.0f,
    0.1f,
    100.0f);

    glUniformMatrix4fv(glGetUniformLocation(program.getGLId(), "model"), 1, GL_FALSE, glm::value_ptr(model));
glUniformMatrix4fv(glGetUniformLocation(program.getGLId(), "view"), 1, GL_FALSE, glm::value_ptr(view));
glUniformMatrix4fv(glGetUniformLocation(program.getGLId(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)) {
        //glClearColor(1.f, 0.5f, 0.5f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);
        /*********************************
        * HERE SHOULD COME THE RENDERING CODE
        *********************************/
        
        /* Swap front and back buffers */
glEnable(GL_DEPTH_TEST);

glBindVertexArray(VAO);
glDrawArrays(GL_TRIANGLES, 0, 36);
        glfwSwapBuffers(window);
        /* Poll for and process events */
        glfwPollEvents();
    }

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glfwTerminate();
    return 0;
}