#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

glm::mat4 Camera::view() const {
    glm::vec3 front;
    front.x = cos(glm::radians(yaw))*cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw))*cos(glm::radians(pitch));

    return glm::lookAt(pos, pos + glm::normalize(front), glm::vec3(0,1,0));
}

glm::mat4 Camera::proj(float aspect) const {
    return glm::perspective(glm::radians(60.0f), aspect, 0.1f, 1000.0f);
}

void Camera::moveForward(float dt) {
    glm::vec3 f = glm::normalize(glm::vec3(
        cos(glm::radians(yaw))*cos(glm::radians(pitch)),
        sin(glm::radians(pitch)),
        sin(glm::radians(yaw))*cos(glm::radians(pitch))
    ));
    pos += f * speed * dt;
}

void Camera::moveBackward(float dt) { moveForward(-dt); }
void Camera::moveLeft(float dt) {
    glm::vec3 right = glm::normalize(glm::cross(
        glm::normalize(glm::vec3(
            cos(glm::radians(yaw))*cos(glm::radians(pitch)),
            sin(glm::radians(pitch)),
            sin(glm::radians(yaw))*cos(glm::radians(pitch))
        )),
        glm::vec3(0,1,0)
    ));
    pos -= right * speed * dt;
}
void Camera::moveRight(float dt) { moveLeft(-dt); }
void Camera::moveUp(float dt) { pos.y += speed * dt; }
void Camera::moveDown(float dt) { pos.y -= speed * dt; }

void Camera::mouseLook(float dx, float dy) {
    yaw += dx * sens;
    pitch += dy * sens;
    pitch = std::clamp(pitch, -89.0f, 89.0f);
}