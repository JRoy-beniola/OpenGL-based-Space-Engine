#pragma once
#include <vector>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

class Mesh {
public:
    unsigned int vao, vbo, ebo;
    int indexCount;

    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void draw() const;

    static unsigned int loadTexture2D(const char* path);
};
