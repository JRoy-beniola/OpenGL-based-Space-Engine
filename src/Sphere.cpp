#define _USE_MATH_DEFINES  // NOLINT(*-reserved-identifier)
#include "Sphere.h"
#include <cmath>


void SphereGen::uvSphere(int stacks, int slices, float radius,
                         std::vector<Vertex>& outVerts,
                         std::vector<unsigned int>& outIdx)
{
    outVerts.clear();
    outIdx.clear();

    for (int i = 0; i <= stacks; i++) {
        float v = float(i) / stacks;
        float phi = v * M_PI;

        for (int j = 0; j <= slices; j++) {
            float u = float(j) / slices;
            float theta = u * 2.0f * M_PI;

            float x = std::sin(phi) * std::cos(theta);
            float y = std::cos(phi);
            float z = std::sin(phi) * std::sin(theta);

            Vertex vert;
            vert.pos = glm::vec3(x, y, z) * radius;
            vert.normal = glm::normalize(glm::vec3(x, y, z));
            vert.uv = glm::vec2(u, v);
            outVerts.push_back(vert);
        }
    }

    for (int i = 0; i < stacks; i++) {
        for (int j = 0; j < slices; j++) {
            int a = i * (slices+1) + j;
            int b = a + 1;
            int c = a + (slices+1);
            int d = c + 1;

            outIdx.push_back(a);
            outIdx.push_back(c);
            outIdx.push_back(b);

            outIdx.push_back(b);
            outIdx.push_back(c);
            outIdx.push_back(d);
        }
    }
}