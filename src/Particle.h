/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <vector>

extern sf::Color lightGray;
extern sf::Color gray;
extern sf::Color darkGray;
extern sf::Color black;
extern sf::Color white;
extern sf::Color blue;
extern sf::Color red;
extern sf::Color green;
extern sf::Color brown;
extern sf::Color yellow;
extern sf::Color azure;
extern sf::Color beigue;

extern sf::Color fluidColor;
extern sf::Color boundaryColor;
extern sf::Color focusedParticleColor;
extern sf::Color focusedNeighboursColor;

// An enumerator of particle types.
enum ParticleType
{
    Fluid = 0,
    Boundary
};

// Struct to represent a particle and its properties.
struct Particle
{
    float mass;
    float density;
    float spacing;
    float radius;

    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Vector2f accelerationPressure;
    sf::Vector2f accelerationViscosity;
    sf::Vector2f accelerationExternal;
    sf::Vector2f accelerationTotal;
    sf::Vector2f force;
    float pressure;  // Pressure is a scalar quantity

    std::vector<int> neighbours;
    std::pair<int, int> cellIndices;

    sf::Color color;
    ParticleType type;

    Particle(float mass, float density, float spacing, ParticleType type)
        : position(0.f, 0.f),
          velocity(0.f, 0.f),
          accelerationPressure(0.f, 0.f),
          accelerationViscosity(0.f, 0.f),
          accelerationExternal(0.f, 0.f),
          accelerationTotal(0.f, 0.f),
          force(0.f, 0.f),
          mass(mass),
          density(density),
          spacing(spacing),
          pressure(0.f),
          cellIndices(0, 0),
          type(type)
    {
        radius = spacing / 2.f;
        if (type == ParticleType::Fluid)
        {
            color = fluidColor;
        }
        else if (type == ParticleType::Boundary)
        {
            color = boundaryColor;
        }
    }
};

// Define a type alias for a vector of Particles.
using VectorParticles = std::vector<Particle>;

// ************************************************************************************************************************************
// Notice the all functions below are declared globally and not as methods of the Particle struct.
// The sole reasong is to have a unifo- rmed coding style where all functions operate on Particle
// instances passed as parameters.
// ************************************************************************************************************************************

/// @brief Update the radius and the spacing properties for a given particles vector.
/// @param vectorParticles
/// @param spacing
void UpdateRadiusSpacing(VectorParticles &vectorParticles, float spacing);

/// @brief Translate a single particle by the given values.
/// @param particle
/// @param dx
/// @param dy
void TranslateParticle(Particle &particle, float dx, float dy);

/// @brief Rotate a single particle by the given angle in degrees.
/// @param particle
/// @param angleDegrees
void RotateParticle(Particle &particle, float angleDegrees);

/// @brief Update particle's color.
/// @param particle
/// @param color
void UpdateColorParticle(Particle &particle, sf::Color color);

/// @brief Update the neighbours' color.
/// @param particle
/// @param color
void UpdateColorNeighbours(Particle &particle, VectorParticles &vectorParticles, sf::Color color);

/// @brief Update particle and neighbours' color.
/// @param particle
/// @param colorParticle
/// @param colorNeighbours
void UpdateColorParticleNeighbours(Particle &particle, VectorParticles &vectorParticles,
                                   sf::Color colorParticle, sf::Color colorNeighbours);

/// @brief Focus on a particle and its neighbours.
/// @param vectorParticles
/// @param particle
void FocusOnParticle(VectorParticles &vectorParticles, Particle &particle);

/// @brief Compute the velocity magnitude of a particle.
/// @param particle
float ComputeVelocityMagnitude(Particle &particle);
