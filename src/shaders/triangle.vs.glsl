#version 330

layout(location = 3) in vec3 aVertexPosition;
layout(location = 8) in vec3 aVertexColor;

// Matrices de transformations reçues en uniform
/*uniform mat4 uMVPMatrix;
uniform mat4 uMVMatrix;
uniform mat4 uNormalMatrix;*/
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 vColor;

void main() {
    vColor = aVertexColor;
    gl_Position = /*uMVPMatrix * uMVMatrix * uNormalMatrix **/ vec4(aVertexPosition, 1.0);
    gl_Position = projection * view * model * vec4(aVertexPosition, 1.0);
}
