/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "NeighbourSearch.h"

#include <cmath>
#include <utility>
#include <vector>

#include "HelperFunctions.h"

// Cell size should 2h.
constexpr int LOCAL_RADIUS_SUPPORT = 2;

std::unordered_map<int, std::vector<int>> hashGrid;

// ____________________________________________________________________________________________________________________________________
float ComputeCellSize(float spacing) { return spacing * LOCAL_RADIUS_SUPPORT; }

// ____________________________________________________________________________________________________________________________________
std::pair<int, int> MapToCellIndices(const sf::Vector2f &position, float cellSize)
{
    int cellX = static_cast<int>(std::floor(position.x / cellSize));
    int cellY = static_cast<int>(std::floor(position.y / cellSize));
    return std::pair<int, int>{cellX, cellY};
}

// ____________________________________________________________________________________________________________________________________
int ComputeHashKey(std::pair<int, int> cell)
{
    // Choose two big prime numbers.
    int prime1 = 73856093;
    int prime2 = 19349663;
    // Compute the hash key by multiplying the cell indices with the prime
    // numbers and taking the XOR of the results.
    int key = cell.first * prime1 ^ cell.second * prime2;
    return key;
}

// ____________________________________________________________________________________________________________________________________
void HashParticle(Particle &particle, int particleInd)
{
    float cellSize = ComputeCellSize(particle.spacing);
    particle.cellIndices = MapToCellIndices(particle.position, cellSize);
    int hashKey = ComputeHashKey(particle.cellIndices);
    hashGrid[hashKey].push_back(particleInd);
}

// ____________________________________________________________________________________________________________________________________
bool AreParticlesNeighbours(const Particle &particle1, const Particle &particle2)
{
    float distance = ComputeDistance(particle1, particle2);
    bool areNeighbours = (distance / particle1.spacing) <= 2.3f ? true : false;
    return areNeighbours;
}

// ____________________________________________________________________________________________________________________________________
void TestCandidateNeighbours(Particle &particle, const VectorParticles &vectorParticles)
{
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            std::pair<int, int> cell = particle.cellIndices;
            auto cellNeighbour = std::pair<int, int>{cell.first + dx, cell.second + dy};
            int cellNeighbourKey = ComputeHashKey(cellNeighbour);
            // Check whether candidate neighbours in the surrounding cells are indeed neighbours.
            for (auto candidateIndex : hashGrid[cellNeighbourKey])
            {
                const Particle &candidate = vectorParticles[candidateIndex];
                bool isNeighbour = AreParticlesNeighbours(particle, candidate);
                if (isNeighbour) particle.neighbours.push_back(candidateIndex);
            }
        }
    }
}

// ___________________________________________________________________________________________________________________________________
void UpdateNeighbours(Particle &particle, const VectorParticles &vectorParticles)
{
    particle.neighbours.clear();
    TestCandidateNeighbours(particle, vectorParticles);
}

// ____________________________________________________________________________________________________________________________________
void ComputeNeighboursForParticle(Particle &particle, const VectorParticles &vectorParticles)
{
    // A vector of the kernel values of particles.
    // std::vector<float> kernelValues;
    std::vector<int> neighboursVector;
    int neighbourIndex = -1;
    for (const Particle &par : vectorParticles)
    {
        neighbourIndex++;
        // Compute the distance between the two particles.
        float distance = ComputeDistance(particle, par);
        // If the distance is less than 2 * spacing, then the particles are
        // neighbours.
        float q = distance / particle.spacing;
        if (q <= 2.3f)  // Add a small offset to account for floating point errors.
        {
            neighboursVector.push_back(neighbourIndex);
        }
    }
    particle.neighbours = neighboursVector;
}

// ____________________________________________________________________________________________________________________________________
void FindNeighbours(VectorParticles &vectorParticles)
{
    printf("- Finding neighbours for all particles...\n");
    for (Particle &particle : vectorParticles)
    {
        ComputeNeighboursForParticle(particle, vectorParticles);
    }
    printf("√ Found neighbours for all particles.\n");
}

// ____________________________________________________________________________________________________________________________________
float ComputeAverageNeighbours(VectorParticles &vectorParticles, unsigned int windowWidth,
                               unsigned int windowHeight)
{
    float averageNeighbours = 0.f;
    int count = 0;
    int leftOut = 0;
    for (Particle &particle : vectorParticles)
    {
        if (IsCloseToBoundary(particle, windowWidth, windowHeight))
        {
            // Particle is at the boundary, do not count its neighbours.
            count++;
            leftOut++;
            continue;
        }
        averageNeighbours += particle.neighbours.size();
        count++;
    }
    averageNeighbours /= (vectorParticles.size() - leftOut);
    printf("- Average number of neighbours: %.2f\n\n", averageNeighbours);
    return averageNeighbours;
}

// ____________________________________________________________________________________________________________________________________
void PrintOutNeighbours(VectorParticles &vectorParticles, bool printNeighbours, bool printAll)
{
    if (printNeighbours)
    {
        // Iterate over all particles.
        for (int i = 0; i < vectorParticles.size(); i++)
        {
            if (!printAll && IsCloseToBoundary(vectorParticles[i], 800, 600))
            {
                // If boundary neighbours are to be excluded, check whether the
                // particle is close to the binary.
                continue;
            }
            printf("# Particle %d has %lu neighbours: ", i, vectorParticles[i].neighbours.size());
            for (int neighbourIndex : vectorParticles[i].neighbours)
            {
                printf("%d ", neighbourIndex);
            }
            printf("\n");
        }
        printf("\n");
    }
}
