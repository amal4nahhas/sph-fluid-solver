/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>

#include "Analysis.h"
#include "HelperFunctions.h"
#include "InputManager.h"
#include "Particle.h"
#include "ParticleSettings.h"
#include "ParticleSimulation.h"
#include "ParticleVisualization.h"

constexpr unsigned int WINDOW_WIDTH = 600;
constexpr unsigned int WINDOW_HEIGHT = 600;

int NUM_BOUNDARY_LAYERS = 2;
static bool SHOW_PARAMETERS = 1;
static bool PAUSED = 0;
// Frame capture and GIF export
static bool RECORDING_ENABLED = 1;
static bool LOGGING_ENABLED = 0;
static float LOGGING_TIME = 120.f * 4000.f;
int FRAME_COUNTER = 0;
static int CURRENT_SCENE = 2;
static bool TEST = false;
static bool framesDirCleared = false;
int capturedFrames = 1;

int main()
{
    // Initialize simulation.
    InitializeFluidSimulation(vectorParticles, NUM_BOUNDARY_LAYERS, CURRENT_SCENE);
    // InitializeTestScene(vectorParticles, NUM_BOUNDARY_LAYERS);

    // Instantiate a texture to be passed on teh shader.
    sf::Font font;
    sf::Texture particleTexture;
    InitializeVisualization(particleTexture, NUM_PARTICLES_FLUID, NUM_PARTICLES_BOUNDARY, font,
                            "fonts/arial.ttf");

    // Create the main window
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "SPH Simulation",
                            sf::Style::Default);

    SetSimulationView(window, vectorParticles);

    clock_t begin = clock();
    clock_t lastRecord = 0;

    // // Create new files to store the time, density error, CFL number and parameters.
    // std::ofstream Time("stats/scene2/k3/bDTime2.txt");
    // std::ofstream Error("stats/scene2/k3/bDError2.txt");
    // std::ofstream CFL("stats/scene2/k3/bDCFL2.txt");
    // std::ofstream Param("stats/scene2/k3/bDParam2.txt");

    auto minsAndMAx = ComputeMinsAndMaxs(vectorParticles, NUM_PARTICLES_FLUID_CURRENT);

    // Start the main loop
    while (window.isOpen())
    {
        FRAME_COUNTER++;
        // Log the statics of the simulation.
        if (LOGGING_ENABLED && !PAUSED && NUM_PARTICLES_FLUID_CURRENT > 0)
        {
            // if (!LogStats(begin, lastRecord, LOGGING_TIME, vectorParticles, Time, Error, CFL,
            // Param,
            //               LOGGING_ENABLED))
            // {
            //     break;
            // }
        }

        // if (IsEquilibrium(vectorParticles, FRAME_COUNTER, 0.45) &&
        //     (RECORDING_ENABLED || LOGGING_ENABLED))
        // {
        //     std::cout << "Simulation has reached equilibrium. Stopping simulation." << std::endl;
        //     break;
        // }
        // if (NUM_PARTICLES_FLUID_CURRENT < 70)
        // {
        //     std::cout << "Too few particles remaining. Stopping simulation." << std::endl;
        //     break;
        // }

        ProcessUserInput(window, RECORDING_ENABLED, SHOW_PARAMETERS, PAUSED, particleTexture,
                         vectorParticles, particlesVA, NUM_BOUNDARY_LAYERS, CURRENT_SCENE);

        // Clear screen
        window.clear(lightGray);

        // Perform one simulation step if not paused.
        if (!PAUSED)
            SimulationStep(vectorParticles,
                           ComputeMinsAndMaxs(vectorParticles, NUM_PARTICLES_FLUID_CURRENT),
                           NUM_BOUNDARY_LAYERS);

        // if (!TEST)
        // {
        //     FindNeighbours(vectorParticles);
        //     int particleToFocus = 0;
        //     FocusOnParticle(vectorParticles, vectorParticles[particleToFocus]);
        //     TEST = true;
        // }

        // Draw the scene: particles and parameters. If SHOW_PARAMETERS is true, parameters are
        // drawn.
        DrawScene(window, vectorParticles, particlesVA, particleTexture, font, window.getView(),
                  WINDOW_WIDTH, WINDOW_HEIGHT, PAUSED, RECORDING_ENABLED, LOGGING_ENABLED,
                  SHOW_PARAMETERS);

        // Record the current frame if recording is enabled.
        if (RECORDING_ENABLED && (FRAME_COUNTER % 5 == 0))
        {
            Record(window, "recordings/scene2/k2/dt2Frames", capturedFrames);
        };

        window.display();
    }
}