#include "SolarSystem.h"
#include <cmath>

static const float G = 1.0f;

static glm::vec3 accel(const std::vector<Planet>& b, int i) {
    glm::vec3 a(0);
    glm::vec3 pi = b[i].pos;
    float mi = pow(b[i].radius,3);

    for (int j = 0; j < b.size(); j++) {
        if (i == j) continue;
        glm::vec3 r = b[j].pos - pi;
        float d2 = glm::dot(r, r) + 1e-6f;
        float mj = pow(b[j].radius,3);
        a += (G * mj / (d2*sqrt(d2))) * r;
    }
    return a;
}

void SolarSystem::stepRK4(float dt) {
    auto origPos = bodies;
    auto origVel = bodies;

    for (int i = 0; i < bodies.size(); i++) {
        glm::vec3 k1v = accel(bodies, i);
        glm::vec3 k1x = bodies[i].vel;

        glm::vec3 k2v = accel(origPos, i);
        glm::vec3 k2x = origVel[i].vel + 0.5f*dt*k1v;

        glm::vec3 k3v = accel(origPos, i);
        glm::vec3 k3x = origVel[i].vel + 0.5f*dt*k2v;

        glm::vec3 k4v = accel(origPos, i);
        glm::vec3 k4x = origVel[i].vel + dt*k3v;

        bodies[i].vel += dt * (k1v + 2.0f*k2v + 2.0f*k3v + k4v)/6.0f;
        bodies[i].pos += dt * (k1x + 2.0f*k2x + 2.0f*k3x + k4x)/6.0f;
    }
}