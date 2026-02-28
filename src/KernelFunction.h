/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once
#include "Particle.h"

using Matrix22f = std::array<std::array<float, 2>, 2>;

// ************************************************************************************************************************************
// Kernel Function and Gradient:
// ************************************************************************************************************************************

/// @brief Compute the kernel function value between two particles.
/// @param a
/// @param b
/// @param h
/// @return The kernel function value between the two particles.
float KernelFunction(Particle &a, Particle &b, float h);

/// @brief Compute the gradient of the kernel function between two particles.
/// @param a
/// @param b
/// @param h
/// @return
sf::Vector2f KernelGradient(const Particle &a, const Particle &b, float h);

// ************************************************************************************************************************************
// Validation Functions:
// ************************************************************************************************************************************

/// @brief Compute the sum of the kernel values of a particle's neighbours.
/// @param particle
/// @param vectorParticles
/// @return
float KernelSum(Particle &particle, VectorParticles &vectorParticles);

/// @brief Compute the sum of the gradients of a particle's neighbours.
/// @param particle
/// @param vectorParticles
/// @return
sf::Vector2f GradientsSum(const Particle &particle, const VectorParticles &vectorParticles);

/// @brief Iterate over all particles and check whether the kernel sum for their
/// neighbours is valid. Returns false when the sum of kernel values is not
/// equal to 1 / h**2 for at least one particle.
bool IsKernelSumValid(VectorParticles &vectorParticles, unsigned int windowWidth,
                      unsigned int windowHeight);

/// @brief Computes of the gradients sum magnitude at adjacent particle is equal to
/// zero.
/// @param particleVector
/// @param windowWidth
/// @param windowHeight
/// @return
bool IsGradientsMagnitudeZero(VectorParticles &particleVector, unsigned int windowWidth,
                              unsigned int windowHeight);

/// @brief Check whether the product of the gradient and displacement is valid.
/// @param vectorParticles
/// @param windowWidth
/// @param windowHeight
/// @return
bool IsGradientTimesDisplacementValid(VectorParticles &vectorParticles, unsigned int windowWidth,
                                      unsigned int windowHeight);
