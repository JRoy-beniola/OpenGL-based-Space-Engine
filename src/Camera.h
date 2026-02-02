#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 pos = {0,3,10};
    float yaw = -90.0f;
    float pitch = 0.0f;
    float speed = 5.0f;
    float sens = 0.1f;

    glm::mat4 view() const;
    glm::mat4 proj(float aspect) const;

    void moveForward(float dt);
    void moveBackward(float dt);
    void moveLeft(float dt);
    void moveRight(float dt);
    void moveUp(float dt);
    void moveDown(float dt);
    void mouseLook(float dx, float dy);
};