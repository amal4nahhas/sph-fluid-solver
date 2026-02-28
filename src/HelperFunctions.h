/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once
#include "Particle.h"

/// @brief Check whether two float numbers are equal.
/// @param a
/// @param b
/// @param epsilon
/// @return
bool AreFloatsEqual(float a, float b, float epsilon = 0.0001f);

/// @brief Check whether two 2D float vectors are equal.
/// @param a
/// @param b
/// @param epsilon
/// @return
bool AreVector2fEqual(const sf::Vector2f &a, const sf::Vector2f &b, float epsilon = 0.0001f);

/// @brief Compute the distance between two particles.
/// @param a
/// @param b
/// @return The distance between the two particles.
float ComputeDistance(const Particle &a, const Particle &b);

/// @brief Check whether a particle is close to the boundary.
/// @param particle The particle to check
/// @param windowWidth
/// @param windowHeight
/// @return
bool IsCloseToBoundary(Particle &particle, unsigned int windowWidth, unsigned int windowHeight);

// ************************************************************************************************************************************
// Computation functionsComputation functions for omitting fluid particles and setting the word size
// and center to project it to the screen.
// ************************************************************************************************************************************

/// @brief Compute the minimum and maximum positions of the particles.
/// @param vectorParticles The vector of particles
/// @param numParticlesFluid The number of fluid particles
/// @param boundaryOnly Whether to consider only boundary particles
/// @return A vector containing the minimum and maximum positions [minX, maxX, minY, maxY]
std::vector<float> ComputeMinsAndMaxs(VectorParticles &vectorParticles, int numParticlesFluid,
                                      bool boundaryOnly = true);

/// @brief Compute the world size by finding the min and max positions of the particles.
/// @param vectorParticles The vector of particles
/// @param numParticlesFluid The number of fluid particles
/// @param boundaryOnly Whether to consider only boundary particles
/// @return The size of the world in the x and y dimensions as a 2D vector.
sf::Vector2f ComputeWorldSize(VectorParticles &vectorParticles, int numParticlesFluid,
                              bool boundaryOnly = true);

/// @brief Compute the center position of the world.
/// @param vectorParticles The vector of particles
/// @param numParticlesFluid The number of fluid particles
/// @param boundaryOnly Whether to consider only boundary particles
/// @return The center position of the world
sf::Vector2f ComputeCenterPosition(VectorParticles &vectorParticles, int numParticlesFluid,
                                   bool boundaryOnly = true);

/// @brief Load a font from file.
/// @param font The font object to load the font into.
/// @param fontPath The path to the font file.
void LoadFont(sf::Font &font, const std::string &fontPath);

/// @brief Take a screenshot of the current window and save it to the specified directory and file
/// name.
/// @param window The render window to capture
/// @param dirName The directory to save the screenshot
/// @param fileName The name of the screenshot file (e.g., "frame_001.png")
void ScreenShot(sf::RenderWindow &window, std::string dirName, std::string fileName);

/// @brief Record the current frame by taking a screenshot and saving it to the specified directory.
/// @param window The render window to capture
/// @param dirName The directory to save the screenshot
/// @param frameCounter The current frame counter used to generate unique file names
void Record(sf::RenderWindow &window, std::string dirName, int &frameCounter);

/// @brief Export recorded frames as an animated GIF using ImageMagick.
/// @param frameDir Directory containing the recorded frames
/// @param outputPath Path for the output GIF file
/// @param delay Delay between frames in the GIF (in hundredths of a second, e.g., 5 = 50ms)
void ExportGIF(const std::string &frameDir, const std::string &outputPath, int delay);

/// @brief Clear all PNG files from the specified directory. Useful for clearing old frames before
/// recording a new simulation.
/// @param dirName Directory containing the recorded frames
void ClearFrameDirectory(const std::string &dirName);

/// @brief Linearly interpolate between two 8-bit integer values.
/// @param a First integer value
/// @param b Second integer value
/// @param t Interpolation parameter (0 = a, 1 = b)
/// @return Interpolated integer value
std::uint8_t lerp8(std::uint8_t a, std::uint8_t b, float t);

/// @brief Linearly interpolate between two colors channel-wise.
/// @param color0 First color
/// @param color1 Second color
/// @param t Interpolation parameter (0 = color0, 1 = color1)
/// @return Interpolated color
sf::Color lerpColor(sf::Color color0, sf::Color color1, float t);