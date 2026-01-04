#version 330 core

// Attributs de sommet
layout(location = 0) in vec3 aVertexPosition; // Position du sommet
layout(location = 1) in vec3 aVertexNormal; // Normale du sommet
layout(location = 2) in vec2 aVertexTexCoords; // Coordonnées de texture du sommet

// Matrices de transformations reçues en uniform
uniform mat4 uMVPMatrix;
uniform mat4 uMVMatrix;
uniform mat4 uNormalMatrix;

// Sorties du shader
out vec3 vPosition_vs; // Position du sommet transformé dans l'espace View
out vec3 vNormal_vs; // Normale du sommet transformé dans l'espace View
out vec2 vTexCoords; // Coordonnées de texture du sommet

mat4 rotateX(float a){
  return mat4(vec4(1, 0, 0, 0), vec4(0, cos(a), sin(a),  0), vec4(0, -sin(a), cos(a), 0), vec4(0, 0, 0, 1));
}

mat4 rotateY(float a){
  return mat4(vec4(cos(a), 0, -sin(a),  0), vec4(0, 1, 0, 0), vec4(sin(a), 0, cos(a), 0), vec4(0, 0, 0, 1));
}

mat4 rotateZ(float a){
  return mat4(vec4(cos(a), sin(a), 0, 0), vec4(-sin(a), cos(a), 0, 0), vec4(0, 0, 1, 0), vec4(0, 0, 0, 1));
}

void main() {
    // Passage en coordonnées homogènes
    vec4 vertexPosition = vec4(aVertexPosition, 1);
    vec4 vertexNormal = vec4(aVertexNormal, 0);

    // Calcul des valeurs de sortie
    vPosition_vs = vec3(rotateX(45.f) * rotateY(45.f) * uMVMatrix * vertexPosition);
    vNormal_vs = vec3(rotateX(45.f) * rotateY(45.f) * uNormalMatrix * vertexNormal);
    vTexCoords = aVertexTexCoords;

    // Calcul de la position projetée
    gl_Position = uMVPMatrix * vertexPosition;
}