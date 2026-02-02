#pragma once
#include "Mesh.h"

namespace SphereGen {
    void uvSphere(int stacks, int slices, float radius,
                  std::vector<Vertex>& outVerts,
                  std::vector<unsigned int>& outIdx);
}
