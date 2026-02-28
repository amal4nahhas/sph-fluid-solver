/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "KernelFunction.h"

#include <vector>

#include "HelperFunctions.h"

// Define the Pi value because it is not available in c++17.
constexpr float PI = 3.14159265358979323846f;

// ************************************************************************************************************************************
// Kernel Function and Gradient:
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
float KernelFunction(Particle &a, Particle &b, float h)
{
    float kernelValue = 0.0;
    float alpha = 5.0 / (14.0 * PI * h * h);  // 2D normalization factor
    float dist = ComputeDistance(b, a);       // reversed distance for the convolution.
    float q = dist / h;
    float term1 = std::pow(2 - q, 3);
    float term2 = -4 * std::pow(1 - q, 3);
    if (q < 2.1111f)
    {
        kernelValue += term1;
        if (q <= 1.1111f) kernelValue += term2;
        kernelValue *= alpha;
    }
    return kernelValue;
}

// ____________________________________________________________________________________________________________________________________
sf::Vector2f KernelGradient(const Particle &a, const Particle &b, float h)
{
    sf::Vector2f kernelGradient(0.0f, 0.0f);
    float alpha = 5.f / (14.f * PI * h * h);             // 2D normalization factor.
    float dist = ComputeDistance(b, a);                  // reversed distance for the convolution.
    sf::Vector2f displacement(a.position - b.position);  // Compute the displacement vector.
    float q = dist / h;                                  // compute the normalized distance.
    sf::Vector2f nablaQ =
        !AreFloatsEqual(dist, 0.f)
            ? (displacement / (dist * h))
            : sf::Vector2f(0.0f, 0.0f);  // Compute the gradient of the normalized vector.
    float term1 = -3 * std::pow(2 - q, 2);
    float term2 = 12 * std::pow(1 - q, 2);
    if (AreFloatsEqual(q, 0.0f))
        return kernelGradient;  // Return zero vector if particles are at the same position.
    else if (q >= 2.1111f)
        return kernelGradient;  // adjacent particle is out of local support.
    else if (q >= 1.1111f)
        kernelGradient = nablaQ * alpha * term1;
    else
        kernelGradient = nablaQ * alpha * (term1 + term2);
    // Correct negative zeros caused by float computations.
    if (kernelGradient.x == -0.0f) kernelGradient.x = 0.0f;
    if (kernelGradient.y == -0.0f) kernelGradient.y = 0.0f;
    return kernelGradient;
}

// ************************************************************************************************************************************
// Validation Functions:
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
float KernelSum(Particle &particle, VectorParticles &vectorParticles)
{
    float sum = 0.0f;
    for (int neighbour : particle.neighbours)
    {
        sum += KernelFunction(particle, vectorParticles[neighbour], particle.spacing);
        // printf("\nAccumlating sum is equal to %.6f\n\n", sum);
    }
    return sum;
}

// ____________________________________________________________________________________________________________________________________
sf::Vector2f GradientsSum(const Particle &particle, const VectorParticles &vectorParticles)
{
    sf::Vector2f magnitude(0, 0);
    for (int neighbour : particle.neighbours)
    {
        magnitude += KernelGradient(particle, vectorParticles[neighbour], particle.spacing);
        // printf("DEBUG: Accumulating magnitude (%.10f, %.10f)\n", magnitude.x,
        // magnitude.y);
    }
    if (AreFloatsEqual(magnitude.x, 0.0f)) magnitude.x = 0.0f;
    if (AreFloatsEqual(magnitude.y, 0.0f)) magnitude.y = 0.0f;
    return magnitude;
}

// ____________________________________________________________________________________________________________________________________
bool IsKernelSumValid(VectorParticles &vectorParticles, unsigned int windowWidth,
                      unsigned int windowHeight)
{
    float sum;
    std::vector<float> kernelSums;
    int numParticles = vectorParticles.size();
    int numParticlesPerEdge = sqrt(numParticles);
    kernelSums.resize(numParticles);
    float spacing;
    for (int i = 0; i < numParticles; i++)
    {
        Particle &particle = vectorParticles[i];
        if (i == 0) spacing = particle.spacing;
        if (IsCloseToBoundary(particle, windowWidth, windowHeight))
        {
            kernelSums[i] = NAN;
            continue;
        }
        sum = KernelSum(particle, vectorParticles);
        kernelSums[i] = sum;
    }
    bool errorFound = false;
    for (int i = 0; i < kernelSums.size(); i++)
    {
        sum = kernelSums[i];
        if (sum == NAN) continue;
        if (!AreFloatsEqual(sum, 1.f / (spacing * spacing)))
        {
            errorFound = true;
            // printf("x Error: invalid kernel sum %.6f for particle %d\n", sum,
            // i);
        }
    }
    if (errorFound)
    {
        printf(
            "x ERROR: At least on of the kernel sums didn't match the expected "
            "sum %.6f.\n",
            1 / (spacing * spacing));
        int middleParticle =
            (numParticlesPerEdge * numParticlesPerEdge) / 2 - numParticlesPerEdge / 2;
        printf(
            "         Middle Particle %d has for instance a kernel sum of "
            "%.12f...\n\n",
            middleParticle, kernelSums[middleParticle]);
        return false;
    }
    printf("√ Valid kernel sum: %.6f\n", sum);
    return true;
}

// ____________________________________________________________________________________________________________________________________
bool IsGradientsMagnitudeZero(VectorParticles &vectorParticles, unsigned int windowWidth,
                              unsigned int windowHeight)
{
    sf::Vector2f sum;
    for (int i = 0; i < vectorParticles.size(); i++)
    {
        Particle &particle = vectorParticles[i];
        if (IsCloseToBoundary(particle, windowWidth, windowHeight)) continue;
        sum = GradientsSum(particle, vectorParticles);
        // Correct negative zeros.
        // if (AreFloatsEqual(sum.x, 0.0f)) sum.x = 0.0f;
        // if (AreFloatsEqual(sum.y, 0.0f)) sum.y = 0.0f;
        // printf("# Particle %d has a kernel gradient sum of (%.6f, %.6f).\n",
        // i, sum.x, sum.y);
        if (AreVector2fEqual(sum, sf::Vector2f(0.f, 0.f)) == false)
        {
            printf(
                "\nx ERROR: Invalid gradients sum: (%.10f, %.10f) for particle "
                "%d\n",
                sum.x, sum.y, i);
            printf(
                "         For a spacing of %.6f, the expected kernel sum is "
                "(0, 0)\n",
                particle.spacing);
            return false;
        }
    }
    printf("√ Valid gradients sum: (0, 0)\n");
    return true;
}

// ____________________________________________________________________________________________________________________________________
bool IsGradientTimesDisplacementValid(VectorParticles &vectorParticles, unsigned int windowWidth,
                                      unsigned int windowHeight)
{
    float spacing;
    sf::Vector2f gradient;
    sf::Vector2f displacement;
    bool errorFound = false;
    float entryValue;
    for (int i = 0; i < vectorParticles.size(); i++)
    {
        Matrix22f resultMatrix;  // = [[0, 0], [0, 0]];
        resultMatrix[0][0] = 0.0f;
        resultMatrix[0][1] = 0.0f;
        resultMatrix[1][0] = 0.0f;
        resultMatrix[1][1] = 0.0f;
        Particle &particle = vectorParticles[i];
        if (i == 0) spacing = particle.spacing;
        if (IsCloseToBoundary(particle, windowWidth, windowHeight)) continue;
        for (int neighbourIndex : particle.neighbours)
        {
            Particle &neighbour = vectorParticles[neighbourIndex];
            gradient = KernelGradient(particle, neighbour, particle.spacing);
            displacement = neighbour.position - particle.position;
            // The outer product between the kernel gradient and the
            // displacement vector should give a 2x2 matrix (gradient *
            // displacement^T).
            resultMatrix[0][0] += gradient.x * displacement.x;
            resultMatrix[0][1] += gradient.x * displacement.y;
            resultMatrix[1][0] += gradient.y * displacement.x;
            resultMatrix[1][1] += gradient.y * displacement.y;
            // printf("%.10f, %.10f\n", resultMatrix[0][0], resultMatrix[0][1]);
            // printf("%.10f, %.10f\n\n", resultMatrix[1][0],
            // resultMatrix[1][1]);
        }
        resultMatrix[0][0] *= (spacing * spacing);
        resultMatrix[1][1] *= (spacing * spacing);
        if (AreFloatsEqual(resultMatrix[0][1], 0.0f)) resultMatrix[0][1] = 0.0f;
        if (AreFloatsEqual(resultMatrix[1][0], 0.0f)) resultMatrix[1][0] = 0.0f;
        if (!AreFloatsEqual(resultMatrix[0][0], -1.0f) &&
            !AreFloatsEqual(resultMatrix[1][1], -1.0f))
        {
            errorFound = true;
            entryValue = resultMatrix[0][0];
        }
    }
    if (errorFound)
    {
        printf(
            "x ERROR: At least one of the outer products between kernel "
            "gradfient\n");
        printf("         and displacement vector is %.f unequal to:\n", entryValue);
        printf("         (1 / spacing * spacing) * I = %.6f * I\n", (1.0f / spacing * spacing));
        return false;
    }
    printf(
        "√ Valid value for the outer roduct between the gradient and the "
        "displacement vector.: <= 0\n");
    return true;
}

// ____________________________________________________________________________________________________________________________________
void PerformNeighboursSearchTests(VectorParticles &vectorParticles, unsigned int windowWidth,
                                  unsigned int windowHeight)
{
    // Check the kernel sum of each particle
    IsKernelSumValid(vectorParticles, windowWidth, windowHeight);

    // Check whether the gradients sum of adjacent particles is zero.
    IsGradientsMagnitudeZero(vectorParticles, windowWidth, windowHeight);

    IsGradientTimesDisplacementValid(vectorParticles, windowWidth, windowHeight);

    // ComputeAverageNeighbours(vectorParticles, windowWidth, windowHeight);
}
