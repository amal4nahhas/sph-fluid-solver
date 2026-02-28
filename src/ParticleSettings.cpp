/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "ParticleSettings.h"

// ____________________________________________________________________________________________________________________________________
unsigned int NUM_FLUID_PER_ROW;
unsigned int NUM_FLUID_PER_COLUMN;
unsigned int NUM_PARTICLES_FLUID;
unsigned int NUM_PARTICLES_FLUID_CURRENT;

// ____________________________________________________________________________________________________________________________________
unsigned int CONTAINER_SIZE_X;
unsigned int CONTAINER_SIZE_Y;

// ____________________________________________________________________________________________________________________________________
unsigned int NUM_BOUNDARY_PER_ROW;
unsigned int NUM_BOUNDARY_PER_COLUMN;
unsigned int NUM_PARTICLES_BOUNDARY;

// ____________________________________________________________________________________________________________________________________
float TIMESTEP;
float GAS_STIFFNESS;
float VISCOSITY;

// ____________________________________________________________________________________________________________________________________
float REST_DENSITY;
float PARTICLE_VOLUME = 0.01f;  // [mm^2]
float FLUID_VOLUME;
float SPACING;
float PARTICLE_MASS;

// ____________________________________________________________________________________________________________________________________
VectorParticles vectorParticles;

// ************************************************************************************************************************************
// Set global variables:
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
void SetNumFluidParticles(unsigned int numFluidPerRow, unsigned int numFluidPerColumn)
{
    NUM_FLUID_PER_ROW = numFluidPerRow;
    NUM_FLUID_PER_COLUMN = numFluidPerColumn;
    NUM_PARTICLES_FLUID = NUM_FLUID_PER_ROW * NUM_FLUID_PER_COLUMN;
    NUM_PARTICLES_FLUID_CURRENT = NUM_PARTICLES_FLUID;
}

// ____________________________________________________________________________________________________________________________________
void SetContainerSize(unsigned int containerSizeX, unsigned int containerSizeY)
{
    CONTAINER_SIZE_X = containerSizeX;
    CONTAINER_SIZE_Y = containerSizeY;
}

// ____________________________________________________________________________________________________________________________________
void ComputeNumBoundaryParticles(int numLayers)
{
    NUM_BOUNDARY_PER_ROW = CONTAINER_SIZE_X + 2 * numLayers;
    NUM_BOUNDARY_PER_COLUMN = CONTAINER_SIZE_Y + 2 * numLayers;
    NUM_PARTICLES_BOUNDARY =
        NUM_BOUNDARY_PER_ROW * NUM_BOUNDARY_PER_COLUMN - CONTAINER_SIZE_Y * CONTAINER_SIZE_X;
}

// ____________________________________________________________________________________________________________________________________
void ComputeFluidVolume()
{
    FLUID_VOLUME = NUM_BOUNDARY_PER_COLUMN * NUM_BOUNDARY_PER_ROW * PARTICLE_VOLUME;
}

// ____________________________________________________________________________________________________________________________________
void ComputeSpacing() { SPACING = sqrt(PARTICLE_VOLUME); }

// ____________________________________________________________________________________________________________________________________
void ComputeParticleMass() { PARTICLE_MASS = REST_DENSITY * PARTICLE_VOLUME; }

// ____________________________________________________________________________________________________________________________________
void SetTimeStep(float timeStep) { TIMESTEP = timeStep; }

// ____________________________________________________________________________________________________________________________________
void SetGasStiffnes(float gatStiffnes) { GAS_STIFFNESS = gatStiffnes; }

// ____________________________________________________________________________________________________________________________________
void SetViscosity(float viscosity) { VISCOSITY = viscosity; }

// ____________________________________________________________________________________________________________________________________
void SetRestDensity(float restDensity) { REST_DENSITY = restDensity; }

// ************************************************************************************************************************************
// Instantiation:
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
void InstantiateFluidParticles(VectorParticles &vectorParticles)
{
    for (int i = 0; i < NUM_PARTICLES_FLUID; i++)
    {
        Particle particle(PARTICLE_MASS, REST_DENSITY, SPACING, ParticleType::Fluid);
        vectorParticles.push_back(particle);
    }
    printf("√ Instantiated %u fluid particles.\n", NUM_PARTICLES_FLUID);
}

// ____________________________________________________________________________________________________________________________________
void InstantiateBoundaryParticles(VectorParticles &vectorParticles)
{
    for (int i = 0; i < NUM_PARTICLES_BOUNDARY; i++)
    {
        Particle particle(PARTICLE_MASS, REST_DENSITY, SPACING, ParticleType::Boundary);
        vectorParticles.push_back(particle);
    }
    printf("√ Instantiated %u boundary particles.\n", NUM_PARTICLES_BOUNDARY);
}

// ____________________________________________________________________________________________________________________________________
void InstantiateOneParticle(VectorParticles &vectorParticles)
{
    Particle particle(PARTICLE_MASS, REST_DENSITY, SPACING, ParticleType::Fluid);
    vectorParticles.push_back(particle);
    printf("√ Instantiated one fluid particle.\n");
}

// ____________________________________________________________________________________________________________________________________
void InstantiateBoundaryLine(VectorParticles &vectorParticles, int length, int numLayers)
{
    for (int i = 0; i < length * numLayers; i++)
    {
        Particle particle(PARTICLE_MASS, REST_DENSITY, SPACING, ParticleType::Boundary);
        vectorParticles.push_back(particle);
    }
    printf("√ Instantiated %d boundary particles in a line.\n", length);
}

// ____________________________________________________________________________________________________________________________________
void InstantiateParticles(VectorParticles &vectorParticles)
{
    InstantiateFluidParticles(vectorParticles);
    InstantiateBoundaryParticles(vectorParticles);
}

// ************************************************************************************************************************************
// Positioning:
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
void PositionFluidParticlesLocal(VectorParticles &vectorParticles)
{
    float offset = SPACING / 2.f;
    unsigned int particleIndex = 0;
    int numRows = NUM_FLUID_PER_COLUMN;
    int numCols = NUM_FLUID_PER_ROW;
    for (int row = 0; row < numRows; row++)
    {
        for (int col = 0; col < numCols; col++)
        {
            float x, y;
            // Evenly space the particles in a grid.
            x = col * SPACING + offset;
            y = row * SPACING + offset;
            sf::Vector2f position = sf::Vector2f(x, y);
            Particle &particle = vectorParticles[particleIndex];
            particle.position = position;
            particleIndex++;
        }
    }
    printf("√ Positioned %u fluid particles in a grid.\n", NUM_PARTICLES_FLUID);
}

// ____________________________________________________________________________________________________________________________________
void PositionBoundaryParticlesLocal(VectorParticles &vectorParticles, int numLayers)
{
    float offset = SPACING / 2.f;
    unsigned int particleIndex = NUM_PARTICLES_FLUID;
    int numRows = NUM_BOUNDARY_PER_COLUMN;
    int numCols = NUM_BOUNDARY_PER_ROW;
    for (int row = 0; row < numRows; row++)
    {
        for (int col = 0; col < numCols; col++)
        {
            // Skip the inner fluid particles.
            if (row >= numLayers && row < numRows - numLayers && col >= numLayers &&
                col < numCols - numLayers)
            {
                continue;
            }
            float x, y;
            // Evenly space the particles in a grid.
            x = col * SPACING + offset;
            y = row * SPACING + offset;
            sf::Vector2f position = sf::Vector2f(x, y);
            Particle &particle = vectorParticles[particleIndex];
            particle.position = position;
            particleIndex++;
        }
    }
    printf("√ Positioned %u boundary particles around the fluid.\n", NUM_PARTICLES_BOUNDARY);
}

// ____________________________________________________________________________________________________________________________________
void PositionLineLocal(VectorParticles &vectorParticles, int numLayers)
{
    float offset = SPACING / 2.f;
    unsigned int particleIndex = 0;
    int length = vectorParticles.size() / numLayers;
    for (int row = 0; row < numLayers; row++)
    {
        for (int i = 0; i < length; i++)
        {
            float x, y;
            // Evenly space the particles in a line along the x-axis.
            x = i * SPACING + offset;
            y = row * SPACING + offset;
            sf::Vector2f position = sf::Vector2f(x, y);
            Particle &particle = vectorParticles[particleIndex];
            particle.position = position;
            particleIndex++;
        }
    }
    printf("√ Positioned %d boundary particles in a line.\n", length);
}

// ____________________________________________________________________________________________________________________________________
void TranslateParticlesFluid(VectorParticles &vectorParticles, float dx, float dy)
{
    for (auto &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid)
        {
            TranslateParticle(particle, dx, dy);
        }
    }
}

// ____________________________________________________________________________________________________________________________________
void TranslateParticles(VectorParticles &vectorParticles, float dx, float dy)
{
    for (auto &particle : vectorParticles)
    {
        TranslateParticle(particle, dx, dy);
    }
}

// ____________________________________________________________________________________________________________________________________
void RotateParticles(VectorParticles &vectorParticles, float angleDegrees)
{
    for (auto &particle : vectorParticles)
    {
        RotateParticle(particle, angleDegrees);
    }
}

// ____________________________________________________________________________________________________________________________________
void PositionParticles(VectorParticles &vectorParticles, int numLayers)
{
    PositionFluidParticlesLocal(vectorParticles);
    PositionBoundaryParticlesLocal(vectorParticles, numLayers);
    TranslateParticlesFluid(vectorParticles, SPACING * numLayers, SPACING * numLayers);
}

// ************************************************************************************************************************************
// Setup and Initialization.
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
void SetupScene(VectorParticles &vectorParticles, unsigned int containerSizeX,
                unsigned int containerSizeY, int numFluidParticlesRow, int numFluidParticlesColumn,
                int numLayers, float restDensity)
{
    SetContainerSize(containerSizeX, containerSizeY);
    SetNumFluidParticles(numFluidParticlesRow, numFluidParticlesColumn);
    ComputeNumBoundaryParticles(numLayers);

    // Set rest density.
    SetRestDensity(restDensity);
    ComputeFluidVolume();  // For the sake of integrity.

    // Compute a particle's volume, the spacing and the particle's mass.
    ComputeSpacing();
    ComputeParticleMass();
}

// ____________________________________________________________________________________________________________________________________
void InitializeWaterColumn(VectorParticles &vectorParticles, int numLayers)
{
    // Set the container size.
    int containerSizeX = 45;
    int containerSizeY = 90;

    // Set the number of fluid particles.
    int fluidX = 45;
    int fluidY = containerSizeY * 2.f / 3.f;  // 30, 60

    // Setup the scene.
    SetupScene(vectorParticles, containerSizeX, containerSizeY, fluidX, fluidY, numLayers);

    // Instantiate the and position the particles.
    InstantiateParticles(vectorParticles);
    PositionParticles(vectorParticles, numLayers);

    // Translate fluid particles to start from the bottom of the container.
    TranslateParticlesFluid(vectorParticles, 0, SPACING * containerSizeY / 3.f);

    // float k0 = 10.f;
    float k0 = 10.f;
    float k1 = 100.f;
    float k2 = 1000.f;
    float k3 = 10000.f;

    // Set the desired k, dt, and visc here:
    float k = k0;
    float dt = 0.001f;
    float visc = 0.3f;

    SetTimeStep(dt);
    SetGasStiffnes(k);
    SetViscosity(visc);
}

// ____________________________________________________________________________________________________________________________________
void InitializeBreakingDamSimple(VectorParticles &vectorParticles, int numLayers)
{
    // Set the container size.
    int containerSizeX = 90;
    int containerSizeY = 90;

    // Set the number of fluid particles.
    int fluidX = 45;
    int fluidY = 60;

    // Set up the scene.
    SetupScene(vectorParticles, containerSizeX, containerSizeY, fluidX, fluidY, numLayers);

    // Instantiate the and position the particles.
    InstantiateParticles(vectorParticles);
    PositionParticles(vectorParticles, numLayers);

    // Translate fluid particles to start from the bottom of the container.
    TranslateParticlesFluid(vectorParticles, 0, SPACING * containerSizeY / 3.f);

    // The first gas stiffness coeffcient and the corresponding time steps.
    float k1 = 100.f;
    float dt11 = 0.01f;
    float dt12 = 0.02f;

    // ...
    float k2 = 1000.f;
    float dt21 = 0.005f;
    float dt22 = 0.007f;

    // ...
    float k3 = 10000.f;
    float dt31 = 0.0018f;
    float dt32 = 0.0019f;

    // Set the desired k and dt here:
    float k = k2;
    float dt = dt22;
    float visc = 0.3f;

    SetGasStiffnes(k);
    SetTimeStep(dt);
    SetViscosity(visc);
}

// ____________________________________________________________________________________________________________________________________
void InitializeBreakingDamAdvanced(VectorParticles &vectorParticles, int numLayers)
{
    // Not implemented for the submission.
}

// ____________________________________________________________________________________________________________________________________
void InitializeBreakingDamElevated(VectorParticles &vectorParticles, int numLayers = 1)
{
    // Not implemented for the submission.
}

// ___________________________________________________________________________________________________________________________________
void InitializeFluidSimulation(VectorParticles &vectorParticles, int numLayers, int scene)
{
    if (scene == 1)
    {
        InitializeWaterColumn(vectorParticles, numLayers);
    }
    else if (scene == 2)
    {
        InitializeBreakingDamSimple(vectorParticles, numLayers);
    }
    else if (scene == 3)
    {
        InitializeBreakingDamAdvanced(vectorParticles, numLayers);
    }
    else if (scene == 4)
    {
        InitializeBreakingDamElevated(vectorParticles, numLayers);
    }
}

void InitializeTestScene(VectorParticles &vectorParticles, int numLayers)
{
    // Set the container size.
    int containerSizeX = 5;
    int containerSizeY = 5;
    // Set the number of fluid particles.
    int fluidX = 1;  // Change to 1 when initializing only one particle.
    int fluidY = 1;
    // Fluid volume.
    float fluidV = 1 / 5.f;

    // Setup the scene.
    SetupScene(vectorParticles, containerSizeX, containerSizeY, fluidX, fluidY, fluidV, numLayers);

    // Instantiate the and position the particles.
    // InstantiateOneParticle(vectorParticles);
    InstantiateFluidParticles(vectorParticles);
    InstantiateBoundaryParticles(vectorParticles);
    PositionFluidParticlesLocal(vectorParticles);
    TranslateParticlesFluid(vectorParticles, SPACING * numLayers, SPACING * numLayers);
    TranslateParticlesFluid(vectorParticles, SPACING * (2), SPACING * (containerSizeY - 0.6f));
    // TranslateParticlesFluid(vectorParticles, - SPACING / 2.f, - SPACING / 2.f);
    PositionBoundaryParticlesLocal(vectorParticles, numLayers);
    // TranslateParticlesFluid(vectorParticles, SPACING * 4, SPACING * 2);
    // TranslateParticlesFluid(vectorParticles, 0, SPACING * 4);

    // RotateParticles(vectorParticles, -30.f);

    // Translate fluid particles to start from the bottom of the container.
    // TranslateParticlesFluid(vectorParticles, SPACING * numLayers, SPACING * numLayers);

    // Set the parameters.
    float dt = 0.003f;
    float k = 100.f;
    float visc = 0.03f;

    SetTimeStep(dt);
    SetGasStiffnes(k);
    SetViscosity(visc);
}