/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once

#include "Particle.h"

extern const unsigned int WINDOW_WIDTH;
extern const unsigned int WINDOW_HEIGHT;

extern const float PRESSURE_BOUNDARY_FACTOR;
extern const float DENSITY_BOUNDARY_FACTOR;

/// @brief Reset the forces to zero in all directions.
/// @param particle
void ResetForces(Particle &particle);

/// @brief Reset the acceleration in all directioons.
/// @param particle
void ResetAccelerations(Particle &particle);

/// @brief Add external or gravitational forces (one earth) to each particle.
/// @param particle
void ApplyExternalForces(Particle &particle);

/// @brief Compute external acceleration.
/// @param particle
void ComputeExternalAcceleration(Particle &particle);

/// @brief Compute the density for a given particle.
/// @param particle
void ComputeDensity(Particle &particle, int numLayers);

/// @brief Compute pressure for a given particles.
/// @param particle
void ComputePressure(Particle &particle);

/// @brief Compute the pressure acceleration.
/// @param particle
void ComputePressureAcceleration(Particle &particle, int numLayers);

/// @brief Compute viscosity acceleration.
/// @param particle
void ComputeViscosityAcceleration(Particle &particle);

/// @brief Compute the total acceleration by summing all acceleration contributions.
/// @param particle
void ComputeTotalAcceleration(Particle &particle);

/// @brief Perform an integration step using
/// @param particle
void Integrate(Particle &particle);

/// @brief Omit particles that pass the boundary particles and float freely, assuming that the
/// container is not rotated.
/// @param vectorParticles
/// @param minsAndMaxs
void OmitLostParticles(VectorParticles &vectorParticles, std::vector<float> minsAndMaxs);

/// @brief Perform a simulation step.
/// @param vectorParticles
void SimulationStep(VectorParticles &vectorParticles, std::vector<float> minsAndMaxs,
                    int numLayers);
