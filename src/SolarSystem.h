#pragma once
#include <vector>
#include "Planet.h"

class SolarSystem {
public:
    std::vector<Planet> bodies;

    void stepRK4(float dt);
};