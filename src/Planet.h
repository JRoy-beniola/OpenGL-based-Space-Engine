#pragma once
#include <glm/glm.hpp>

struct Planet {
    float radius;
    glm::vec3 pos;
    glm::vec3 vel;
    unsigned int tex;
};