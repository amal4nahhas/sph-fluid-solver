/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include "Particle.h"

// Vertex array as a global vec
extern bool particleVAInitialized;
extern sf::VertexArray particlesVA;

/// @brief Update the color of a particle based on its speed using linear interpolation.
/// @param particle
void UpdateParticleColorLerp(Particle &particle);

/// @brief Returns a texture with a white circular gradient in alpha (premultiplied NOT required)
// size should be power-of-two like 32, 64, 128.
/// @param size
/// @return
sf::Texture CreateCircleTexture(unsigned size = 64);

/// @brief Initialize a vertex with the given number of particles.
/// @param maxParticles
void InitializeVertexArray(std::size_t numParticles);

/// @brief Build or resize vertex array container
/// @param maxParticles
void EnsureParticleVAInitialized(std::size_t numParticles);

/// @brief Update vertices for a particle by using two triangles to form a quad.
/// @param particle
/// @param particleIndex
/// @param particlesVA
/// @param texWidth
/// @param texHeight
void UpdateVerticesForParticle(const Particle &particle, std::size_t particleIndex,
                               sf::VertexArray &particlesVA, float texWidth, float texHeight);

/// @brief Draw particles using a single draw call with a vertex array of textured quads.
/// @param window
/// @param vectorParticles
/// @param particlesVA
/// @param particleTexture
/// @param numParticles
void DrawParticlesSingleCall(sf::RenderWindow &window, VectorParticles &vectorParticles,
                             sf::VertexArray &particlesVA, sf::Texture &particleTexture,
                             std::size_t numParticles);

/// @brief Draw particles using multiple draw calls with individual shapes. Used for smaller number
/// of particles for better documentation quality.
/// @param window
/// @param vectorParticles
void DrawParticlesMultipleCalls(sf::RenderWindow &window, VectorParticles &vectorParticles);

/// @brief Draw the particles at their given locations. If number of particles is
/// smaller than threshold use sf::CircleShape, otherwise use big vertex array of textured quads.
/// @param window
/// @param vectorParticles
/// @param particlesVA
void DrawParticles(sf::RenderWindow &window, VectorParticles &vectorParticles,
                   sf::VertexArray &particlesVA, sf::Texture &particleTexture);

/// @brief Draw a text box with simulation parameters in the top-left corner.
/// @param window
/// @param font
/// @param simView
/// @param windowWidth
/// @param windowHeight
void DrawParameters(sf::RenderWindow &window, const sf::Font &font, sf::View simView,
                    int windowWidth, int windowHeight, bool paused, bool recording, bool logging,
                    float densityError, float cflNumber);

/// @brief Draw the entire scene: particles and parameters.
/// @param window
/// @param vectorParticles
/// @param particlesVA
/// @param particleTexture
/// @param font
/// @param simView
/// @param windowWidth
/// @param windowHeight
/// @param paused
/// @param recording
/// @param logging
/// @param showParameters
void DrawScene(sf::RenderWindow &window, VectorParticles &vectorParticles,
               sf::VertexArray &particlesVA, sf::Texture &particleTexture, const sf::Font &font,
               sf::View simView, int windowWidth, int windowHeight, bool paused, bool recording,
               bool logging, bool showParameters = true);

/// @brief Initialize the visualization components such as the particle texture and vertex array.
/// @param particleTexture
/// @param numParticlesFluid
/// @param numParticlesBoundary
/// @param font
/// @param fontPath
void InitializeVisualization(sf::Texture &particleTexture, int numParticlesFluid,
                             int numParticlesBoundary, sf::Font &font, const std::string &fontPath);

/// @brief Set the simulation view based on particle positions.
/// @param window
/// @param vectorParticles
void SetSimulationView(sf::RenderWindow &window, VectorParticles &vectorParticles);
