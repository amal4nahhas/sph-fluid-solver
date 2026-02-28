/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "ParticleSimulation.h"

#include "HelperFunctions.h"
#include "KernelFunction.h"
#include "NeighbourSearch.h"
#include "ParticleSettings.h"

const float DENSITY_BOUNDARY_FACTOR = 0.8999f;
const float PRESSURE_BOUNDARY_FACTOR = 1.211f;

// ____________________________________________________________________________________________________________________________________
void ResetForces(Particle &particle) { particle.force = sf::Vector2f(0.0f, 0.0f); }

// ____________________________________________________________________________________________________________________________________
void ResetAccelerations(Particle &particle)
{
    particle.accelerationExternal = sf::Vector2f(0.0f, 0.0f);
    particle.accelerationPressure = sf::Vector2f(0.0f, 0.0f);
    particle.accelerationViscosity = sf::Vector2f(0.0f, 0.0f);
}

// ____________________________________________________________________________________________________________________________________
void ApplyExternalForces(Particle &particle)
{
    // F_g = m * g;
    sf::Vector2f gravity = sf::Vector2f(0.f, 9.81f);  // Gravity force vector pointing downwards.
    sf::Vector2f externalForce = gravity * particle.mass;
    // externalForce -= particle.velocity * 2.f;
    particle.force += externalForce;
}

// ____________________________________________________________________________________________________________________________________
void ComputeExternalAcceleration(Particle &particle)
{
    particle.accelerationExternal += particle.force / particle.mass;  // a = F / m.
}

// ____________________________________________________________________________________________________________________________________
void ComputeDensity(Particle &particle, int numLayers)
{
    float densityAcc = 0.f;
    float boundaryFactor;
    boundaryFactor = numLayers == 1 ? DENSITY_BOUNDARY_FACTOR : 1.f;
    for (int neighbourIndex : particle.neighbours)
    {
        Particle &neighbour = vectorParticles[neighbourIndex];
        if (neighbour.type == ParticleType::Fluid)
            densityAcc += KernelFunction(particle, neighbour, particle.spacing) * neighbour.mass;
        else if (neighbour.type == ParticleType::Boundary)
            densityAcc += KernelFunction(particle, neighbour, particle.spacing) * neighbour.mass *
                          boundaryFactor;
    }
    particle.density = densityAcc;
}

// ____________________________________________________________________________________________________________________________________
void ComputePressure(Particle &particle)
{
    // If the density deviation is negative, don't generate pressure.
    float densityDev = particle.density - REST_DENSITY;
    particle.pressure = densityDev < 0 ? 0 : GAS_STIFFNESS * densityDev;
}

// ____________________________________________________________________________________________________________________________________
void ComputePressureAcceleration(Particle &particle, int numLayers)
{
    sf::Vector2f accelerationAcc = sf::Vector2f(0, 0);
    sf::Vector2f kernelGradient;
    for (int neighbourIndex : particle.neighbours)
    {
        Particle &neighbour = vectorParticles[neighbourIndex];
        kernelGradient = KernelGradient(particle, neighbour, particle.spacing);
        float pressureTermParticle =  // p_i / rho_i^2
            (particle.pressure / (particle.density * particle.density));
        float pressureTermNeighbour =
            (neighbour.pressure / (neighbour.density * neighbour.density));  // p_j / rho_j^2
        float pressureTermNeighbourMirrored =
            (particle.pressure / (neighbour.density * neighbour.density));  // p_i / rho_j^2.
        if (neighbour.type == ParticleType::Fluid)
        {
            // Addition to not let them go through the boundary particles.
            accelerationAcc -=
                kernelGradient * (neighbour.mass * (pressureTermParticle + pressureTermNeighbour));
        }
        else if (neighbour.type == ParticleType::Boundary)
        {
            float boundaryFactor = numLayers == 1 ? PRESSURE_BOUNDARY_FACTOR : 1.f;
            // Single boundary layer (no scaling for now)
            accelerationAcc -=
                kernelGradient *
                (neighbour.mass * (pressureTermParticle + pressureTermNeighbourMirrored)) *
                boundaryFactor;
        }
    }
    particle.accelerationPressure = accelerationAcc;
}

// ____________________________________________________________________________________________________________________________________
void ComputeViscosityAcceleration(Particle &particle)
{
    sf::Vector2f accelerationAcc = sf::Vector2f(0, 0);
    sf::Vector2f kernelGradient;
    for (int neighbourIndex : particle.neighbours)
    {
        Particle &neighbour = vectorParticles[neighbourIndex];
        kernelGradient = KernelGradient(particle, neighbour, particle.spacing);
        float sphFactor = neighbour.mass / neighbour.density;                    // m / rho
        sf::Vector2f velocityRelative = particle.velocity - neighbour.velocity;  // v_ij
        sf::Vector2f displacement = particle.position - neighbour.position;      // x_ij
        float num = displacement.x * velocityRelative.x +
                    displacement.y * velocityRelative.y;  // x_ij . v_ij
        float denom = displacement.x * displacement.x + displacement.y * displacement.y +
                      (0.01 * TIMESTEP * TIMESTEP);  // |x_ij|^2 + 0.01h^2
        accelerationAcc += kernelGradient * (sphFactor * (num / denom));
    }
    accelerationAcc = accelerationAcc * 2.2f * VISCOSITY;
    particle.accelerationViscosity = accelerationAcc;
}

// ____________________________________________________________________________________________________________________________________
void ComputeTotalAcceleration(Particle &particle)
{
    particle.accelerationTotal = particle.accelerationExternal + particle.accelerationPressure +
                                 particle.accelerationViscosity;
}

// ____________________________________________________________________________________________________________________________________
void Integrate(Particle &particle)
{
    particle.velocity += particle.accelerationTotal * TIMESTEP;
    particle.position += particle.velocity * TIMESTEP;
}

// ____________________________________________________________________________________________________________________________________
void OmitLostParticles(VectorParticles &vectorParticles, std::vector<float> minsAndMaxs)
{
    float minX = minsAndMaxs[0];
    float maxX = minsAndMaxs[1];
    float minY = minsAndMaxs[2];
    float maxY = minsAndMaxs[3];
    int particleIndex = 0;
    for (const Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            float x = particle.position.x;
            float y = particle.position.y;
            if (x < minX || x > maxX || y < minY || y > maxY)
            {
                auto it = vectorParticles.begin() + particleIndex;
                vectorParticles.erase(it);
                NUM_PARTICLES_FLUID_CURRENT--;
            }
            else
            {
                particleIndex++;
            }
        }
    }
}

// ____________________________________________________________________________________________________________________________________
void SimulationStep(VectorParticles &vectorParticles, std::vector<float> minsAndMaxs, int numLayers)
{
    // Clear all forces and acceleration.
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            ResetForces(particle);
            ResetAccelerations(particle);
        }
    }

    // Apply external forces to the particles.
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid) ApplyExternalForces(particle);
    }

    // Hash the particles after omitting to prevent invalid indices.
    hashGrid.clear();
    for (int i = 0; i < vectorParticles.size(); i++)
    {
        HashParticle(vectorParticles[i], i);
    }

    // Compute neighbours for fluid particles
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid) UpdateNeighbours(particle, vectorParticles);
    }

    // Compute density and pressure for fluid particles.
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            ComputeDensity(particle, numLayers);
            ComputePressure(particle);
        }
    }

    // Compute accelerations.
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            ComputeExternalAcceleration(particle);
            ComputePressureAcceleration(particle, numLayers);
            ComputeViscosityAcceleration(particle);
            ComputeTotalAcceleration(particle);
        }
    }

    // Perform an integration step.
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid) Integrate(particle);
    }

    // Omit the lost particles with a specifc world size.
    OmitLostParticles(vectorParticles, minsAndMaxs);
}