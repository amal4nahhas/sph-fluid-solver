/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include "Particle.h"

/// @brief Process user input events.
/// @param window
/// @param record
/// @param showParameters
/// @param paused
/// @param particleTexture
void ProcessUserInput(sf::RenderWindow &window, bool &record, bool &showParameters, bool &paused,
                      sf::Texture &particleTexture, VectorParticles &vectorParticles,
                      sf::VertexArray &particlesVA, int &numLayers, int &currentScene);