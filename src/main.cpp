#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "SimTime.h"
#include "Shader.h"
#include "Mesh.h"
#include "Sphere.h"
#include "Camera.h"
#include "SolarSystem.h"

#include <iostream>

Camera cam;

double lastX = 0, lastY = 0;
bool firstMouse = true;

void mouseCallback(GLFWwindow* w, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    double dx = xpos - lastX;
    double dy = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    cam.mouseLook((float)dx, (float)dy);
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(1280,720,"Solar System", nullptr, nullptr);
    glfwMakeContextCurrent(win);

    gladLoadGL(glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);

    glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(win, mouseCallback);

    Shader shader("shaders/phong.vert", "shaders/phong.frag");

    std::vector<Vertex> verts;
    std::vector<unsigned int> idx;
    SphereGen::uvSphere(32,32,1.0f, verts, idx);
    Mesh sphere(verts, idx);

    unsigned int texSun   = Mesh::loadTexture2D("assets/textures/sun.jpg");
    unsigned int texEarth = Mesh::loadTexture2D("assets/textures/earth.jpg");

    SolarSystem sim;
    Planet sun; sun.radius=2.0f; sun.pos={0,0,0}; sun.vel={0,0,0}; sun.tex=texSun;
    Planet earth; earth.radius=1.0f; earth.pos={6,0,0}; earth.vel={0,0.8f,0}; earth.tex=texEarth;

    sim.bodies.push_back(sun);
    sim.bodies.push_back(earth);

    while (!glfwWindowShouldClose(win)) {
        float dt = Time::dt();

        if (glfwGetKey(win, GLFW_KEY_W)==GLFW_PRESS) cam.moveForward(dt);
        if (glfwGetKey(win, GLFW_KEY_S)==GLFW_PRESS) cam.moveBackward(dt);
        if (glfwGetKey(win, GLFW_KEY_A)==GLFW_PRESS) cam.moveLeft(dt);
        if (glfwGetKey(win, GLFW_KEY_D)==GLFW_PRESS) cam.moveRight(dt);
        if (glfwGetKey(win, GLFW_KEY_E)==GLFW_PRESS) cam.moveUp(dt);
        if (glfwGetKey(win, GLFW_KEY_Q)==GLFW_PRESS) cam.moveDown(dt);

        sim.stepRK4(dt*0.2f);

        int w,h; glfwGetFramebufferSize(win,&w,&h);
        float aspect = float(w)/h;

        glViewport(0,0,w,h);
        glClearColor(0.02f,0.02f,0.05f,1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.setMat4("uView", cam.view());
        shader.setMat4("uProj", cam.proj(aspect));
        shader.setVec3("uViewPos", cam.pos);

        glm::vec3 lightPos = sim.bodies[0].pos;
        shader.setVec3("uLightPos", lightPos);

        for (auto& b : sim.bodies) {
            glm::mat4 M = glm::translate(glm::mat4(1), b.pos);
            M = glm::scale(M, glm::vec3(b.radius));
            shader.setMat4("uModel", M);

            glBindTexture(GL_TEXTURE_2D, b.tex);
            sphere.draw();
        }

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}