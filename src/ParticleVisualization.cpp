/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "ParticleVisualization.h"

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "Analysis.h"
#include "HelperFunctions.h"
#include "ParticleSettings.h"

// The vertex array for all particles, initialized once and reused for all frames.
sf::VertexArray particlesVA;

bool particleVAInitialized = false;

// ____________________________________________________________________________________________________________________________________
void UpdateParticleColorLerp(Particle &particle)
{
    float v = ComputeVelocityMagnitude(particle);
    const float v0 = 1.f;  // below -> blue
    const float v1 = 3.f;  // above -> white

    sf::Color color;
    sf::Color color0 = blue;
    sf::Color color1 = white;
    // sf::Color color0 = sf::Color(150, 0, 150);
    // sf::Color color1 = sf::Color(255, 255, 0);
    if (v <= v0)
    {
        color = color0;  // Blue color.
    }
    else if (v >= v1)
    {
        color = color1;  // White color.
    }
    else
    {
        // linear interpolation parameter.
        float t = (v - v0) / (v1 - v0);
        // Channel-wise interpolate the color.
        color = lerpColor(color0, color1, t);
    }
    UpdateColorParticle(particle, color);
}

// ___________________________________________________________________________________________________________________________________
void UpdateColorLerp(VectorParticles &vectorParticles)
{
    // Update the color of each particle based on its speed using linear interpolation.
    for (Particle &particle : vectorParticles)
    {
        if (particle.type == ParticleType::Fluid) UpdateParticleColorLerp(particle);
    }
}

// ____________________________________________________________________________________________________________________________________
sf::Texture CreateCircleTexture(unsigned size)
{
    sf::Image img;
    img.resize(sf::Vector2u(size, size), sf::Color::Transparent);

    // Center coordinate of the circle
    const float centerX = (size - 1) / 2.0f;
    const float centerY = (size - 1) / 2.0f;
    const float radius = (size / 2.0f) - 1.0f;  // leave border for filtering
    const float falloff = 1.0f / 6.0f;          // controls softness of edge

    // Draw the circular gradient.
    for (unsigned y = 0; y < size; ++y)
    {
        for (unsigned x = 0; x < size; ++x)
        {
            float dx = x - centerX;
            float dy = y - centerY;
            float distance = std::sqrt(dx * dx + dy * dy);
            // Use a value beta that is ~ 1.0 at center, ~0.0 at radius and beyond (through
            // clamping).
            float beta = (radius - distance) / (radius * falloff);
            beta = std::clamp(beta, 0.0f, 1.0f);
            // Using beta to compute the opacity of the pixel (for computing alpha).
            std::uint8_t alpha = static_cast<std::uint8_t>(beta * 255.0f);
            img.setPixel(sf::Vector2u(x, y), sf::Color(255, 255, 255, alpha));
        }
    }

    sf::Texture tex;
    if (!tex.loadFromImage(img)) std::cout << "Failed to load texture from image\n";
    tex.setSmooth(true);  // bilinear filtering helps soften edges
    return tex;
}

// ____________________________________________________________________________________________________________________________________
void InitializeVertexArray(std::size_t numParticles)
{
    particlesVA.setPrimitiveType(sf::PrimitiveType::Triangles);
    particlesVA.resize(numParticles * 6);  // 6 vertices per particle (two triangles)
}

// ____________________________________________________________________________________________________________________________________
void EnsureParticleVAInitialized(std::size_t numParticles)
{
    if (!particleVAInitialized)
    {
        // Initialize the vertex array once during the simulation.
        InitializeVertexArray(numParticles);
        particleVAInitialized = true;
    }
    else
    {
        // Resize the vertex array in case some particles are omitted.
        if (particlesVA.getVertexCount() != numParticles * 6) particlesVA.resize(numParticles * 6);
    }
}

// ____________________________________________________________________________________________________________________________________
void UpdateVerticesForParticle(const Particle &particle, std::size_t particleIndex,
                               sf::VertexArray &particlesVA, float texWidth, float texHeight)
{
    // retrieve particle properties
    float radius = particle.radius;  // center-to-edge in world units
    float x = particle.position.x;
    float y = particle.position.y;

    // Get the base index in the vertex array for this particle.
    std::size_t currentParticleVA = particleIndex * 6;  // six vertices per particle

    // For each particle, 6 vertices are written, representing two triangles forming a quad.
    // Triangles used: (v0, v1, v2) and (v2, v3, v0)
    //  v0----v1
    //  | \  / |
    //  |  \/  |
    //  |  /\  |
    //  | /  \ |
    //  v3----v2

    // Compute quad corners' positions.
    sf::Vector2f topLeft(x - radius, y - radius);   // v0
    sf::Vector2f topRight(x + radius, y - radius);  // v1
    sf::Vector2f botRight(x + radius, y + radius);  // v2
    sf::Vector2f botLeft(x - radius, y + radius);   // v3

    // Interpolated particle's color.
    sf::Color color = particle.color;

    // triangle 1: top left, top right, bottom right
    particlesVA[currentParticleVA + 0].position = topLeft;
    particlesVA[currentParticleVA + 0].texCoords = sf::Vector2f(0.f, 0.f);
    particlesVA[currentParticleVA + 0].color = color;

    particlesVA[currentParticleVA + 1].position = topRight;
    particlesVA[currentParticleVA + 1].texCoords = sf::Vector2f(texWidth, 0.f);
    particlesVA[currentParticleVA + 1].color = color;

    particlesVA[currentParticleVA + 2].position = botRight;
    particlesVA[currentParticleVA + 2].texCoords = sf::Vector2f(texWidth, texHeight);
    particlesVA[currentParticleVA + 2].color = color;

    // triangle 2: bottom right, bottom left, top left
    particlesVA[currentParticleVA + 3].position = botRight;
    particlesVA[currentParticleVA + 3].texCoords = sf::Vector2f(texWidth, texHeight);
    particlesVA[currentParticleVA + 3].color = color;

    particlesVA[currentParticleVA + 4].position = botLeft;
    particlesVA[currentParticleVA + 4].texCoords = sf::Vector2f(0.f, texHeight);
    particlesVA[currentParticleVA + 4].color = color;

    particlesVA[currentParticleVA + 5].position = topLeft;
    particlesVA[currentParticleVA + 5].texCoords = sf::Vector2f(0.f, 0.f);
    particlesVA[currentParticleVA + 5].color = color;
}

// ____________________________________________________________________________________________________________________________________
void DrawParticlesSingleCall(sf::RenderWindow &window, VectorParticles &vectorParticles,
                             sf::VertexArray &particlesVA, sf::Texture &particleTexture,
                             std::size_t numParticles)
{
    // Ensure texture is created and get its size for computing texture coordinates.
    if (particleTexture.getSize().x == 0) particleTexture = CreateCircleTexture(64);
    const float texW = static_cast<float>(particleTexture.getSize().x);
    const float texH = static_cast<float>(particleTexture.getSize().y);

    // ensure vertex array capacity
    EnsureParticleVAInitialized(numParticles);

    // Iterate over all particles and update the corresponding vertices in the vertex array.
    for (std::size_t i = 0; i < numParticles; ++i)
    {
        const Particle &particle = vectorParticles[i];
        UpdateVerticesForParticle(particle, i, particlesVA, texW, texH);
    }

    sf::RenderStates states;
    states.texture = &particleTexture;
    window.draw(particlesVA, states);
}

// ___________________________________________________________________________________________________________________________________
void DrawParticlesMultipleCalls(sf::RenderWindow &window, VectorParticles &vectorParticles)
{
    sf::CircleShape cirlceShape;
    auto fluidColor = blue;
    auto boundaryColor = lightGray;
    for (Particle &particle : vectorParticles)
    {
        cirlceShape.setRadius(particle.radius);
        cirlceShape.setOrigin({particle.radius, particle.radius});  // center origin
        cirlceShape.setPosition(particle.position);
        cirlceShape.setFillColor(particle.color);
        window.draw(cirlceShape);
    }
}

// ____________________________________________________________________________________________________________________________________
void DrawParticles(sf::RenderWindow &window, VectorParticles &vectorParticles,
                   sf::VertexArray &particlesVA, sf::Texture &particleTexture)
{
    const std::size_t numParticles = vectorParticles.size();

    // Update the colors of all fluid particles based on their speed using linear interpolation.
    UpdateColorLerp(vectorParticles);

    // For documentation; better quality for smaller number of particles.
    if (numParticles < 200)
        DrawParticlesMultipleCalls(window, vectorParticles);
    else
        DrawParticlesSingleCall(window, vectorParticles, particlesVA, particleTexture,
                                numParticles);
}

// ____________________________________________________________________________________________________________________________________
void DrawParameters(sf::RenderWindow &window, const sf::Font &font, sf::View simView,
                    int windowWidth, int windowHeight, bool paused, bool recording, bool logging,
                    float densityError, float cflNumber)
{
    const char *pausedChar = paused ? "[PAUSED]" : "";
    const char *recordingChar = recording ? "[RECORDING]" : "";
    const char *loggingChar = logging ? "[LOGGING]" : "";
    std::ostringstream oss;

    oss << "n = " << NUM_PARTICLES_FLUID_CURRENT << "\n"
        << "dt = " << TIMESTEP << "\n"
        << "k = " << GAS_STIFFNESS << "\n"
        << "visc = " << VISCOSITY << "\n"
        << "h = " << SPACING << "\n"
        << "error = " << std::fixed << std::setprecision(3) << densityError << "\n"
        << "CFL = " << std::fixed << std::setprecision(3) << cflNumber << "\n"
        << pausedChar << "\n"
        << recordingChar << "\n"
        << loggingChar << "\n";

    sf::Text text(font, oss.str(), 10);
    text.setFillColor(sf::Color::White);
    text.setPosition(sf::Vector2f(10, 5));
    window.setView(window.getDefaultView());  // draw in screen coordinates
    window.draw(text);
    window.setView(simView);  // restore simulation view for next frame's drawing
}

// ____________________________________________________________________________________________________________________________________
void DrawScene(sf::RenderWindow &window, VectorParticles &vectorParticles,
               sf::VertexArray &particlesVA, sf::Texture &particleTexture, const sf::Font &font,
               sf::View simView, int windowWidth, int windowHeight, bool paused, bool recording,
               bool logging, bool showParameters)
{
    DrawParticles(window, vectorParticles, particlesVA, particleTexture);
    if (showParameters)
    {
        // Compute the density error.
        float densityError = ComputeDensityError(ComputeAverageDensity(vectorParticles));
        float cflNumber = ComputeCFLNumber(FindMaxSpeed(vectorParticles));
        DrawParameters(window, font, simView, windowWidth, windowHeight, paused, recording, logging,
                       densityError, cflNumber);
    }
}

// ____________________________________________________________________________________________________________________________________
void InitializeVisualization(sf::Texture &particleTexture, int numParticlesFluid,
                             int numParticlesBoundary, sf::Font &font, const std::string &fontPath)
{
    particleTexture = CreateCircleTexture(64);
    particlesVA.setPrimitiveType(sf::PrimitiveType::Triangles);
    // pre-allocate max or a sensible upper bound
    particlesVA.resize((numParticlesFluid + numParticlesBoundary) * 6);
    LoadFont(font, fontPath);
}

// ____________________________________________________________________________________________________________________________________
void SetSimulationView(sf::RenderWindow &window, VectorParticles &vectorParticles)
{
    // Compute world size.
    sf::Vector2f worldSize = ComputeWorldSize(vectorParticles, NUM_PARTICLES_FLUID, true);
    float worldSizeMax = worldSize.x > worldSize.y ? worldSize.x : worldSize.y;
    sf::View simulationView(
        sf::FloatRect(sf::Vector2f(0, 0), sf::Vector2f(worldSizeMax, worldSizeMax)));
    sf::Vector2f center = ComputeCenterPosition(vectorParticles, NUM_PARTICLES_FLUID_CURRENT, true);
    simulationView.setCenter(center);
    simulationView.zoom(1.4f);  // Zoom out!
    window.setView(simulationView);
}

// magick -delay 5 -loop 0 -dispose Background " + recordings/sceneX/frames + "/*.png " +

