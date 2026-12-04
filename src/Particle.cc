#include "Particle.hh"
#include <AEEngine.h>
#include <cstdlib>
#include <cmath>

// Maximum number of particles in the memory pool.
static const int POOL_SIZE = 1000;
// Number of bytes needed to store one particle.
static const int CHUNK_SIZE = sizeof(Particle);

// Reserve memory for all particles in advance.
static char buffer[POOL_SIZE * CHUNK_SIZE];
// Track which memory slots are in use (initially all false).
static bool occupied[POOL_SIZE];

// Initialize the particle position, color and lifetime.
Particle::Particle(float xx, float yy, unsigned int c, float v, float life) : x(xx), y(yy), color(c), lifetime(life)
{
    // Generate a random direction in radians.
    float angle = (float)rand() / RAND_MAX * 6.28f;

    // Calculate horizontal and vertical velocity using the given speed.
    vx = cos(angle) * v;
    vy = sin(angle) * v;
}

// Update the particle every frame.
void Particle::Update(float dt)
{
    // Move the particle according to its velocity and delta time.
    x += vx * dt;
    y += vy * dt;

    // Reduce the remaining lifetime.
    lifetime -= dt;
}

// Draw a circle that shrinks as the particle loses lifetime.
void Particle::Draw()
{
    AEGfxCircle(x, y, lifetime * 5.0f, color, 20);
}

// Check whether the particle has expired.
bool Particle::IsDead()
{
    return lifetime <= 0.0f;
}

// Allocate a particle from the memory pool instead of the heap.
void* Particle::operator new(std::size_t bytes)
{
    // Search for an available memory slot.
    for (int i = 0; i < POOL_SIZE; ++i)
    {
        if (!occupied[i])
        {
            // Calculate the address of the free slot.
            void* address = buffer + i * CHUNK_SIZE;

            // Mark the slot as occupied.
            occupied[i] = true;

            // Return the memory address for the new particle.
            return address;
        }
    }

    // Stop the program if the memory pool is full.
    std::abort();
}

// Return a particle memory slot to the pool.
void Particle::operator delete(void* ptr)
{
    // Convert the pointer to a byte pointer.
    char* address = static_cast<char*> (ptr);

    // Calculate the slot index from its distance to the start of the buffer.
    int index = (address - buffer) / CHUNK_SIZE;

    // Mark the slot as free so it can be reused.
    occupied[index] = false;
}