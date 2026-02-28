/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/

#pragma once
#include "Particle.h"

/// @brief Log the simulation statistics to files.
/// @param begin
/// @param lastRecord
/// @param loggingTime
/// @param vectorParticles
/// @param Time
/// @param Error
/// @param CFL
/// @param Param
/// @param loggingEnabled
/// @return
bool LogStats(clock_t begin, clock_t &lastRecord, float loggingTime,
              VectorParticles &vectorParticles, std::ofstream &Time, std::ofstream &Error,
              std::ofstream &CFL, std::ofstream &Param, bool loggingEnabled);

/// @brief For the sake of testing and visualising choose some particles and assign them
/// and their neighbours each different colors as the rest.
/// @param vectorParticles
void UpdateColorTest(VectorParticles &vectorParticles);

/// @brief Compute the average speed of all fluid particles in the simulation.
/// @param vectorParticles
/// @return
float ComputeAverageVelocity(VectorParticles &vectorParticles);

/// @brief Find the maximum speed in one simulation step.
/// @param vectorParticles
/// @param maxSpeed
/// @return
float FindMaxSpeed(VectorParticles &vectorParticles);

/// @brief Compute the CFL number given the maximum speed.
/// @param maxSpeed
/// @return
float ComputeCFLNumber(float maxSpeed);

/// @brief Compute CFL threshold given a CFL number and maximum speed.
/// @param cflNumber
/// @param maxSpeed
/// @return
float ComputeCFLThreshold(float cflNumber, float maxSpeed);

/// @brief Compute the average density for all fluid particles in a simulation step.
/// @param vectorParticles
/// @return
float ComputeAverageDensity(VectorParticles &vectorParticles);

/// @brief Compute the density error for all particles in percentage.
/// @param averageDensity
/// @return
float ComputeDensityError(float averageDensity);

/// @brief Check if the simulation has reached equilibrium based on the maximum speed of fluid
/// particles.
/// @param vectorParticles
/// @param frameCounter
/// @param threshold
/// @return
bool IsEquilibrium(VectorParticles &vectorParticles, int frameCounter, float threshold = 0.2f);
