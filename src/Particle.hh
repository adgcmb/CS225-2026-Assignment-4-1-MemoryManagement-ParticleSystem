#pragma once
#include <cstddef>

class Particle
{
    float x, y;
    float vx, vy;
    unsigned int color;
    float lifetime;

public:

    Particle(float xx, float yy, unsigned int c, float v, float life);

    void Update(float dt);
    void Draw();
    bool IsDead();

    static void* operator new(std::size_t bytes);
    static void operator delete(void* ptr);
};