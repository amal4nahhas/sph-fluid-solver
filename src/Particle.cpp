/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "Particle.h"

// Color definitions
sf::Color lightGray(211, 211, 211);
sf::Color gray(128, 128, 128);
sf::Color darkGray(64, 64, 64);
sf::Color black(0, 0, 0);
sf::Color white(255, 255, 255);
sf::Color blue(0, 145, 250);
sf::Color red(255, 0, 0);
sf::Color green(0, 135, 0);
sf::Color brown(150, 75, 0);
sf::Color yellow(210, 190, 0);
sf::Color azure(0, 170, 170);
sf::Color beigue(245, 245, 220);

sf::Color fluidColor = blue;
sf::Color boundaryColor = white;
sf::Color focusedParticleColor = yellow;
sf::Color focusedNeighboursColor = green;

// ____________________________________________________________________________________________________________________________________
void UpdateRadiusSpacing(VectorParticles &vectorParticles, float spacing)
{
    // The diameter of the particle needs to be as great as the the spacing,
    // therefore radius = spacing / 2.
    float radius = spacing / 2.f;
    for (Particle &particle : vectorParticles)
    {
        particle.spacing = spacing;  // Set spacing
        particle.radius = radius;    // Set radius
    }
    printf("√ Set spacing to %.10f and radius to %.10f for each particle.\n", spacing, radius);
}

// __________________________________________________________________________________________________________________________________
void TranslateParticle(Particle &particle, float dx, float dy)
{
    particle.position.x += dx;
    particle.position.y += dy;
}

// ____________________________________________________________________________________________________________________________________
void RotateParticle(Particle &particle, float angleDegrees)
{
    float angleRadians = angleDegrees * 3.14159265f / 180.f;
    float cosAngle = cos(angleRadians);
    float sinAngle = sin(angleRadians);
    float xNew = particle.position.x * cosAngle - particle.position.y * sinAngle;
    float yNew = particle.position.x * sinAngle + particle.position.y * cosAngle;
    particle.position.x = xNew;
    particle.position.y = yNew;
}

// ____________________________________________________________________________________________________________________________________
void UpdateColorParticle(Particle &particle, sf::Color color) { particle.color = color; }

// ____________________________________________________________________________________________________________________________________
void UpdateColorNeighbours(Particle &particle, VectorParticles &vectorParticles, sf::Color color)
{
    for (int neighbour : particle.neighbours)
    {
        UpdateColorParticle(vectorParticles[neighbour], color);
    }
}

// ____________________________________________________________________________________________________________________________________
void UpdateColorParticleNeighbours(Particle &particle, VectorParticles &vectorParticles,
                                   sf::Color colorParticle, sf::Color colorNeighbours)
{
    UpdateColorNeighbours(particle, vectorParticles, colorNeighbours);
    UpdateColorParticle(particle, colorParticle);
}

// ____________________________________________________________________________________________________________________________________
void FocusOnParticle(VectorParticles &vectorParticles, Particle &particle)
{
    // Reset the colors.
    for (auto &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid) UpdateColorParticle(particle, fluidColor);
        if (particle.type == ParticleType::Boundary) UpdateColorParticle(particle, boundaryColor);
    }
    UpdateColorNeighbours(particle, vectorParticles, focusedNeighboursColor);
    UpdateColorParticle(particle, focusedParticleColor);
}

// ____________________________________________________________________________________________________________________________________
float ComputeVelocityMagnitude(Particle &particle)
{
    float velocityMagnitude = std::hypot(particle.velocity.x, particle.velocity.y);
    return velocityMagnitude;
}