/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/

#include "Analysis.h"

#include <fstream>

#include "HelperFunctions.h"
#include "ParticleSettings.h"

bool LogStats(clock_t begin, clock_t &lastRecord, float loggingTime,
              VectorParticles &vectorParticles, std::ofstream &Time, std::ofstream &Error,
              std::ofstream &CFL, std::ofstream &Param, bool loggingEnabled)
{
    if (!loggingEnabled) return true;

    // Current time.
    clock_t current = clock() - begin;

    // Optional timer-based stop. Disabled when loggingTime < 0.
    if (loggingTime >= 0.f && current / CLOCKS_PER_SEC > loggingTime)
    {
        return false;
    }

    if (current - lastRecord >= CLOCKS_PER_SEC / 200)  // Record every 0.005 seconds
    {
        lastRecord = current;
        float densityError = ComputeDensityError(ComputeAverageDensity(vectorParticles));
        float cflNumber = ComputeCFLNumber(FindMaxSpeed(vectorParticles));

        // Write the current time to the times file.
        Time << (float)current / CLOCKS_PER_SEC << "\n";

        // Write the density error to the corresponding file.
        Error << densityError << "\n";

        // Log the CFL number in the current simulation step.
        CFL << cflNumber << "\n";

        // Log the parameters to a file:
        Param << NUM_PARTICLES_FLUID << "\n"
              << TIMESTEP << "\n"
              << GAS_STIFFNESS << "\n"
              << VISCOSITY << "\n"
              << SPACING << "\n"
              << densityError << "\n";
    }
    return true;
}

// ____________________________________________________________________________________________________________________________________
void UpdateColorTest(VectorParticles &vectorParticles)
{
    // A particle in the center
    // numRow * numCols + col
    Particle &p1 = vectorParticles[0];
    UpdateColorParticleNeighbours(p1, vectorParticles, focusedParticleColor,
                                  focusedNeighboursColor);

    // A particle near the top left
    Particle &p2 = vectorParticles[44];
    UpdateColorParticleNeighbours(p2, vectorParticles, focusedParticleColor,
                                  focusedNeighboursColor);
    // A particle near the bottom right
    Particle &p3 = vectorParticles[99];
    UpdateColorParticleNeighbours(p3, vectorParticles, focusedParticleColor,
                                  focusedNeighboursColor);

    // // // A particle near the right edge
    // Particle &p4 = vectorParticles[10 * 21 + 20];
    // UpdateColorParticleNeighbours(p4, vectorParticles, focusedParticleColor,
    // focusedNeighboursColor);
}

// ____________________________________________________________________________________________________________________________________
float ComputeAverageVelocity(VectorParticles &vectorParticles)
{
    float speedSum = 0.f;
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            speedSum += ComputeVelocityMagnitude(particle);
        }
    }
    float averageSpeed = speedSum / NUM_PARTICLES_FLUID_CURRENT;
    return averageSpeed;
}

// ____________________________________________________________________________________________________________________________________
float FindMaxSpeed(VectorParticles &vectorParticles)
{
    float maxSpeed = 0.f;
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            float speed = ComputeVelocityMagnitude(particle);
            if (speed > maxSpeed) maxSpeed = speed;
        }
    }
    return maxSpeed;
}

// ____________________________________________________________________________________________________________________________________
float ComputeAverageDensity(VectorParticles &vectorParticles)
{
    float densitySum = 0.f;
    for (const Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            densitySum += particle.density;
        }
    }
    float averageDensity = densitySum / (float)NUM_PARTICLES_FLUID_CURRENT;
    return averageDensity;
}

// ____________________________________________________________________________________________________________________________________
float ComputeDensityError(float averageDensity)
{
    float densityErrorPercentage = 0.f;
    float densityError = (averageDensity - REST_DENSITY) / REST_DENSITY;
    densityError = densityError < 0 ? -densityError : densityError;
    densityErrorPercentage = densityError * 100.f;
    return densityErrorPercentage;
}

// ____________________________________________________________________________________________________________________________________
float ComputeCFLNumber(float maxSpeed)
{
    if (maxSpeed == 0.f) return 0.f;
    float cflNumber = (maxSpeed * TIMESTEP) / SPACING;
    return cflNumber;
}

// ____________________________________________________________________________________________________________________________________
float ComputeCFLThreshold(float cflNumber, float maxSpeed)
{
    if (maxSpeed == 0.f) return 0.f;
    float cflBoundary;
    cflBoundary = cflNumber * (SPACING / maxSpeed);
    return cflBoundary;
}

// __________________________________________________________________________________________________________________________________
bool IsEquilibrium(VectorParticles &vectorParticles, int frameCounter, float threshold)
{
    float speedMax = FindMaxSpeed(vectorParticles);
    printf("Max speed: %.6f\n", speedMax);
    bool reached;
    if (frameCounter < 1000)
    {
        reached = false;
    }
    else
    {
        reached = speedMax < threshold;
    }
    return reached;
}