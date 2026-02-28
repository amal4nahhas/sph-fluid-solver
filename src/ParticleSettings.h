/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once

#include "Particle.h"

// Variables related to container.
// These numbers state how many particles are needed to fully fill the container with
extern unsigned int CONTAINER_SIZE_X;
extern unsigned int CONTAINER_SIZE_Y;

// Various variables to describe the number of particles in the simulation.
// Variables related to the fluid particles.
extern unsigned int NUM_FLUID_PER_ROW;
extern unsigned int NUM_FLUID_PER_COLUMN;
extern unsigned int NUM_PARTICLES_FLUID;
extern unsigned int NUM_PARTICLES_FLUID_CURRENT;

// Variables related to the boundary particles.
extern unsigned int NUM_BOUNDARY_PER_ROW;
extern unsigned int NUM_BOUNDARY_PER_COLUMN;
extern unsigned int NUM_PARTICLES_BOUNDARY;

// Time step, gazz stiffnes and viscosity paramteres.
extern float TIMESTEP;
extern float GAS_STIFFNESS;
extern float VISCOSITY;

// Settings of the fluid simulation.
extern float REST_DENSITY;
extern float SPACING;
extern float PARTICLE_VOLUME;
extern float FLUID_VOLUME;
extern float PARTICLE_MASS;

// An array to store all particles.
extern VectorParticles vectorParticles;

// ************************************************************************************************************************************
// Setting and computing global variables:
// ************************************************************************************************************************************

/// @brief Set the container size in number of particles per axis.
/// @param containerSizeX
/// @param containerSizeY
void SetContainerSize(unsigned int containerSizeX, unsigned int containerSizeY);

/// @brief Set the number of fluid per row and column.
/// @param numFluidPerRow
/// @param numFluidPerColumn
void SetNumFluidParticles(unsigned int numFluidPerRow, unsigned int numFluidPerColumn);

/// @brief Compute the number of boundary particles per row and col using the container size.
void ComputeNumBoundaryParticles(int numLayers = 1);

/// @brief Compute the fluid volume from the number of fluid particles and the predefined particle
/// volume. This is for the sake of integrity.
void ComputeFluidVolume();

/// @brief Compute the particles mass from the volume and the rest density.
void ComputeParticleMass();

/// @brief Compute the spacing using the particle's volume.
void ComputeSpacing();

/// @brief Set the time step.
/// @param timeStep
void SetTimeStep(float timeStep);

/// @brief Set the gazz stiffnes.
/// @param gatStiffnes
void SetGasStiffnes(float gatStiffnes);

/// @brief Set the viscoisty coeffecient.
/// @param viscosity
void SetViscosity(float viscosity);

/// @brief Set the rest density of the fluid.
/// @param restDensity
void SetRestDensity(float restDensity = 1111.f);

// ************************************************************************************************************************************
// Instantiation:
// ************************************************************************************************************************************

/// @brief Instantiate fluid particles.
/// @param vectorParticles
void InstantiateFluidParticles(VectorParticles &vectorParticles);

/// @brief Instantiate the boundary particles.
/// @param vectorParticles
void InstantiateBoundaryParticles(VectorParticles &vectorParticles);

/// @brief Instantaite one fluid particle.
/// @param vectorParticles
void InstantiateOneParticle(VectorParticles &vectorParticles);

/// @brief Instantiate one boundary line with length in number of particles.
/// @param vectorParticles
/// @param length
void InstantiateBoundaryLine(VectorParticles &vectorParticles, int length, int numLayers = 1);

/// @brief Instantiate fluid and boundary particles.
/// @param vectorParticles
void InstantiateParticles(VectorParticles &vectorParticles);

// ************************************************************************************************************************************
// Positioning:
// ************************************************************************************************************************************

/// @brief Position fluid particles locally with a fix spacing.
/// @param vectorParticles
void PositionFluidParticlesLocal(VectorParticles &vectorParticles);

/// @brief Position the boundary particles locally.
/// @param vectorParticles
void PositionBoundaryParticlesLocal(VectorParticles &vectorParticles, int numLayers = 1);

/// @brief Position fluid and boundary particles.
/// @param vectorParticles
void PositionParticles(VectorParticles &vectorParticles, int numLayers = 1);

/// @brief Translate the fluid particles by the given values.
/// @param vectorParticles
/// @param dx
/// @param dy
void TranslateParticlesFluid(VectorParticles &vectorParticles, float dx, float dy);

/// @brief Rotate the fluid particles grid by the given angle in degrees.
/// @param vectorParticles
/// @param angleDegrees
void RotateParticles(VectorParticles &vectorParticles, float angleDegrees);

void PositionLineLocal(VectorParticles &vectorParticles, int numLayers = 1);

// ************************************************************************************************************************************
// Initialization of different scenarios:
// ************************************************************************************************************************************

/// @brief Set up the scene with container size, number of fluid particles and rest density.
/// density.
/// @param vectorParticles
/// @param containerSizeX
/// @param containerSizeY
/// @param numFluidParticlesRow
/// @param numFluidParticlesColumn
/// @param restDensity
void SetupScene(VectorParticles &vectorParticles, unsigned int containerSizeX,
                unsigned int containerSizeY, int numFluidParticlesRow, int numFluidParticlesColumn,
                int numLayers = 1, float restDensity = 1111.f);

/// @brief Initialize a water column.
/// @param vectorParticles
/// @param numLayers
void InitializeWaterColumn(VectorParticles &vectorParticles, int numLayers = 1);

/// @brief Initialize a falling mass of fluid.
/// @param vectorParticles
/// @param numLayers
void InitializeBreakingDamElevated(VectorParticles &vectorParticles, int numLayers = 1);

/// @brief Initialize the breaking dam.
/// @param vectorParticles
/// @param numLayers
void InitializeBreakingDamSimple(VectorParticles &vectorParticles, int numLayers = 1);

/// @brief Initialize the advanced breaking dam scenario.
/// @param vectorParticles
/// @param numLayers
void InitializeBreakingDamAdvanced(VectorParticles &vectorParticles, int numLayers = 1);

/// @brief Initialize the fluid simulation with the given scene number.
/// @param vectorParticles
/// @param numLayers
/// @param scene
void InitializeFluidSimulation(VectorParticles &vectorParticles, int numLayers, int scene);

/// @brief Initialize the scene used for testing and documentation. It is a simple scene with a
/// small number of particles to better analyze the behavior of the simulation and the effect of
/// different parameters. The scene consists of a small container with a small block of fluid in the
/// middle. The scene is used for testing and documentation purposes.
/// @param vectorParticles
/// @param numLayers
void InitializeTestScene(VectorParticles &vectorParticles, int numLayers = 1);
