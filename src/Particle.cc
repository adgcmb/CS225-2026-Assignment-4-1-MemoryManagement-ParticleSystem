#include "Particle.hh"
#include <AEEngine.h>
#include <cstdlib>
#include <cmath>

static const int POOL_SIZE = 1000;
static const int CHUNK_SIZE = sizeof(Particle);

static char buffer[POOL_SIZE * CHUNK_SIZE];
static bool occupied[POOL_SIZE];

Particle::Particle(float xx, float yy, unsigned int c, float v, float life) : x(xx), y(yy), color(c), lifetime(life)
{
    float angle = (float)rand() / RAND_MAX * 6.28f;

    vx = cos(angle) * v;
    vy = sin(angle) * v;
}

void Particle::Update(float dt)
{
    x += vx * dt;
    y += vy * dt;

    lifetime -= dt;
}

void Particle::Draw()
{
    AEGfxCircle(x, y, lifetime * 5.0f, color, 20);
}

bool Particle::IsDead()
{
    return lifetime <= 0.0f;
}

void* Particle::operator new(std::size_t bytes)
{
    for (int i = 0; i < POOL_SIZE; ++i)
    {
        if (!occupied[i])
        {
            void* address = buffer + i * CHUNK_SIZE;

            occupied[i] = true;

            return address;
        }
    }

    std::abort();
}

void Particle::operator delete(void* ptr)
{
    char* address = static_cast<char*> (ptr);

    int index = (address - buffer) / CHUNK_SIZE;

    occupied[index] = false;
}