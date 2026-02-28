/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once
#include <unordered_map>

#include "Particle.h"

extern const float PI;

// Local radius support of the kernel function.
extern const int LOCAL_RADIUS_SUPPORT;

// A compact uniform hash grid.
extern std::unordered_map<int, std::vector<int>> hashGrid;

/// @brief Compute cell size, equal to or greater than the local radius support of the kernel
/// function.
/// @param spacing
/// @return
float ComputeCellSize(float spacing);

/// @brief Map float coordinates to cell indices assuming a grid of cells with a given cell size.
/// @param position
/// @param cellSize
/// @return
std::pair<int, int> MapToCellIndices(const sf::Vector2f &position, float cellSize);

/// @brief Compute the hash key for a given cell.
/// @param cell
/// @return
int ComputeHashKey(std::pair<int, int> cell);

/// @brief Hash the particles to the hash grid.
/// @param particle
/// @param particleInd
void HashParticle(Particle &particle, int particleInd);

/// @brief Test whether two particles are neighbours.
/// @param particle1
/// @param particle2
/// @return
bool AreParticlesNeighbours(const Particle &particle1, const Particle &particle2);

/// @brief Test whether the particles laying in the surroinding cell are neighbours, and if so, add
/// them to the neighbours vector of the particle.
/// @param particle
/// @param vectorParticles
void TestCandidateNeighbours(Particle &particle, const VectorParticles &vectorParticles);

/// @brief Update the neighbours for a given particle.
/// @param particle
/// @param vectorParticles
void UpdateNeighbours(Particle &particle, const VectorParticles &vectorParticles);

/// @brief Compute the neighbours for a given particle and save the result in the
/// attribute 'neighbours' of a particle.
/// @param particle
/// @param vectorParticles
void ComputeNeighboursForParticle(Particle &particle, const VectorParticles &vectorParticles);

/// @brief Find the neighbours for all particles and update the attribute neighbours for
/// each particle.
/// @param vectorParticles
void FindNeighbours(VectorParticles &vectorParticles);

/// @brief Compute the average number of neighbours for all particles.
/// @param vectorParticles
/// @param windowWidth
/// @param windowHeight
/// @return
float ComputeAverageNeighbours(VectorParticles &vectorParticles, unsigned int windowWidth,
                               unsigned int windowHeight);

/// @brief Perform all the neighbour search tests.
/// @param vectorParticles
/// @param windowWidth
/// @param windowHeight
void PerformNeighboursSearchTests(VectorParticles &vectorParticles, unsigned int windowWidth,
                                  unsigned int windowHeight);

/// @brief Print out the neighbours of all particles.
/// @param vectorParticles
/// @param printNeighbours
/// @param printAll
void PrintOutNeighbours(VectorParticles &vectorParticles, bool printNeighbours = true,
                        bool printAll = false);
