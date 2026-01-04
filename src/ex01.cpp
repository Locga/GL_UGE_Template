#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glimac/Program.hpp>
#include <glimac/FilePath.hpp>
#include <glimac/glm.hpp>
#include <glimac/common.hpp>
#include <cstddef>
#include <vector>
#include <glimac/Image.hpp>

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

struct Vertex3DColor{
    Vertex3DColor(){};
    Vertex3DColor(glm::vec3 _position, glm::vec3 _color) :position(_position), color(_color){};
    glm::vec3 position;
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

    glimac::FilePath applicationPath("../bin");
    glimac::Program program = loadProgram(applicationPath.dirPath() + "src/shaders/triangle.vs.glsl",
                              applicationPath.dirPath() + "src/shaders/triangle.fs.glsl");
    program.use();
    
    auto imageMur = loadImage(applicationPath.dirPath() + "src/textures/mur.jpeg");

    GLuint im;
    glGenTextures(1, &im);
    glBindTexture(GL_TEXTURE_2D, im);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(0, im);
    
    auto uTexture = glGetUniformLocation(program.getGLId(), "uTexture");
    glUniform1i(uTexture, 0);

    /* Hook input callbacks */
    glfwSetKeyCallback(window, &key_callback);
    glfwSetMouseButtonCallback(window, &mouse_button_callback);
    glfwSetScrollCallback(window, &scroll_callback);
    glfwSetCursorPosCallback(window, &cursor_position_callback);
    glfwSetWindowSizeCallback(window, &size_callback);

    /*********************************
     * HERE SHOULD COME THE INITIALIZATION CODE
     *********************************/
    
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    /*Vertex2DColor vertices[] = { 
        Vertex2DColor(glm::vec2(-0.5, -0.5), glm::vec3(1, 0, 0)),
        Vertex2DColor(glm::vec2(0.5, -0.5), glm::vec3(0.5, 0, 0)),
        Vertex2DColor(glm::vec2(0.5, 0.5), glm::vec3(0, 0, 0)),
        Vertex2DColor(glm::vec2(-0.5, -0.5), glm::vec3(0, 0, 0)),
        Vertex2DColor(glm::vec2(-0.5, 0.5), glm::vec3(0.5, 0, 0)),
        Vertex2DColor(glm::vec2(0.5, 0.5), glm::vec3(1, 0, 0))
    };*/
    Vertex3DColor vertices[] = { 
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
    };
    glBufferData(GL_ARRAY_BUFFER, 36 * sizeof(Vertex3DColor), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    
    const GLuint VERTEX_POSITION = 3;
    const GLuint VERTEX_COLOR = 8;
    glEnableVertexAttribArray(VERTEX_POSITION);
    glEnableVertexAttribArray(VERTEX_COLOR);

    //glEnable(GL_DEPTH_TEST);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3DColor), (const GLvoid*) offsetof(Vertex3DColor, position));
    glVertexAttribPointer(8, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3DColor), (const GLvoid*) offsetof(Vertex3DColor, color));
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
    glm::mat4 model = glm::mat4(1.0f);
model = glm::rotate(model,
    (float)(glfwGetTime() * 10),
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


    /*Vertex3DColor vertices[] = { 
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,-0.5f,-0.5f), glm::vec3(1, 0, 0)),

        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,0.5f), glm::vec3(1, 0, 0)),
        Vertex3DColor(glm::vec3(-0.5f,0.5f,-0.5f), glm::vec3(1, 0, 0)),
    };

    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(glimac::ShapeVertex), data.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    
    const GLuint VERTEX_ATTR_POSITION = 0;
    const GLuint VERTEX_ATTR_NORMALE = 1;
    const GLuint VERTEX_ATTR_TEX_CORDS = 2;
    glEnableVertexAttribArray(VERTEX_ATTR_POSITION);
    glEnableVertexAttribArray(VERTEX_ATTR_NORMALE);
    glEnableVertexAttribArray(VERTEX_ATTR_TEX_CORDS);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexAttribPointer(VERTEX_ATTR_POSITION, 3, GL_FLOAT, GL_FALSE, sizeof(glimac::ShapeVertex), 0);
    glVertexAttribPointer(VERTEX_ATTR_NORMALE, 3, GL_FLOAT, GL_FALSE, sizeof(glimac::ShapeVertex), 0);
    glVertexAttribPointer(VERTEX_ATTR_TEX_CORDS, 2, GL_FLOAT, GL_FALSE, sizeof(glimac::ShapeVertex), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    auto uMVPMatrix = glGetUniformLocation(program.getGLId(), "uMVPMatrix");
    auto uMVMatrix = glGetUniformLocation(program.getGLId(), "uMVMatrix");
    auto uNormalMatrix = glGetUniformLocation(program.getGLId(), "uNormalMatrix");
    glEnable(GL_DEPTH_TEST);
    glm::mat4 ProjMatrix = glm::perspective(glm::radians(70.f), (window_width/window_height) * 1.f, 0.1f, 100.f);
    glm::mat4 MVMatrix = glm::translate(glm::mat4(1), glm::vec3(0,0,-5));
    glm::mat4 NormalMatrix = glm::transpose(glm::inverse(MVMatrix));*/
    
    
    /*auto uMVPMatrix = glGetUniformLocation(program.getGLId(), "uMVPMatrix");
    auto uMVMatrix = glGetUniformLocation(program.getGLId(), "uMVMatrix");
    auto uNormalMatrix = glGetUniformLocation(program.getGLId(), "uNormalMatrix");
    glEnable(GL_DEPTH_TEST);
    glm::mat4 ProjMatrix = glm::perspective(glm::radians(70.f), (window_width/window_height) * 1.f, 0.1f, 100.f);
    glm::mat4 MVMatrix = glm::translate(glm::mat4(1), glm::vec3(0,0,-5));
    glm::mat4 NormalMatrix = glm::transpose(glm::inverse(MVMatrix));*/
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)) {
        //glClearColor(1.f, 0.5f, 0.5f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);
        /*********************************
        * HERE SHOULD COME THE RENDERING CODE
        *********************************/
        
        /*glm::mat4 MVMatrix = glm::translate(glm::mat4(1), glm::vec3(0,0,-5));
        glUniformMatrix4fv(uMVPMatrix, 1, GL_FALSE, glm::value_ptr(ProjMatrix * MVMatrix));
        glUniformMatrix4fv(uMVMatrix, 1, GL_FALSE, glm::value_ptr(MVMatrix));
        glUniformMatrix4fv(uNormalMatrix, 1, GL_FALSE, glm::value_ptr(NormalMatrix));
        glBindVertexArray(vao);
        glBindTexture(GL_TEXTURE_2D, im);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imageMur.get()->getWidth(), imageMur.get()->getHeight(), 0, GL_RGBA, GL_FLOAT, imageMur.get()->getPixels());
        glDrawArrays(GL_TRIANGLE_FAN, 0, 36);    glBindTexture(GL_TEXTURE_2D, im);
        glBindTexture(0, im);
        glBindVertexArray(0);*/

        glBindVertexArray(vao);
        glBindTexture(GL_TEXTURE_2D, im);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imageMur.get()->getWidth(), imageMur.get()->getHeight(), 0, GL_RGBA, GL_FLOAT, imageMur.get()->getPixels());
        glDrawArrays(GL_TRIANGLE_FAN, 0, 36);
        glBindTexture(0, im);
        glBindVertexArray(0);
        /* Swap front and back buffers */
        glfwSwapBuffers(window);
        /* Poll for and process events */
        glfwPollEvents();
    }

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwTerminate();
    return 0;
}