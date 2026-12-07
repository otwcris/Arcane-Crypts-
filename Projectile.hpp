#pragma once

#include "Vec2.hpp"
#include <string>

struct Projectile {
    Vec2 pos;
    Vec2 vel;
    int damage = 10;
    bool fromPlayer = true;
    bool frost = false;
    float life = 2.0f;
    std::string glyph = "*";
    std::string rgb = "120;210;255";
};

struct Particle {
    Vec2 pos;
    Vec2 vel;
    float life = 0.4f;
    float maxLife = 0.4f;
    std::string glyph = ".";
    std::string rgb = "190;130;255";
};
