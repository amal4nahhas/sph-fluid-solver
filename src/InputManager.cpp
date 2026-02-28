/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/
#include "InputManager.h"

#include <optional>

#include "HelperFunctions.h"
#include "ParticleSettings.h"
#include "ParticleVisualization.h"

void ProcessUserInput(sf::RenderWindow &window, bool &record, bool &showParameters, bool &paused,
                      sf::Texture &particleTexture, VectorParticles &vectorParticles,
                      sf::VertexArray &particlesVA, int &numLayers, int &currentScene)
{
    // Process events
    while (const std::optional event = window.pollEvent())
    {
        // Close window: exit
        if (event->is<sf::Event::Closed>())
        {
            particleTexture.~Texture();  // manually call destructor
            window.close();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
        {
            // Q key: exit
            window.clear();
            vectorParticles.clear();     // destroy particle shapes
            particlesVA.clear();         // destroy vertex array
            particleTexture.~Texture();  // manually call destructor
            window.close();
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
        {
            showParameters = !showParameters;
            // simple debounce: wait one frame after toggle (optional)
            sf::sleep(sf::milliseconds(150));
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            paused = !paused;
            // simple debounce: wait one frame after toggle (optional)
            sf::sleep(sf::milliseconds(150));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
        {
            vectorParticles.clear();
            currentScene = 1;
            InitializeFluidSimulation(vectorParticles, numLayers, currentScene);
            SetSimulationView(window, vectorParticles);
            sf::sleep(sf::milliseconds(150));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
        {
            vectorParticles.clear();
            currentScene = 2;
            InitializeFluidSimulation(vectorParticles, numLayers, currentScene);
            SetSimulationView(window, vectorParticles);
            sf::sleep(sf::milliseconds(150));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
        {
            vectorParticles.clear();
            currentScene = 3;
            InitializeFluidSimulation(vectorParticles, numLayers, currentScene);
            SetSimulationView(window, vectorParticles);
            sf::sleep(sf::milliseconds(150));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4))
        {
            vectorParticles.clear();
            currentScene = 4;
            InitializeFluidSimulation(vectorParticles, numLayers, currentScene);
            SetSimulationView(window, vectorParticles);
            sf::sleep(sf::milliseconds(150));
        }
        //  toggle record with 'R'
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
        {
            record = !record;
            // simple debounce: wait one frame after toggle (optional)
            sf::sleep(sf::milliseconds(150));
        }
        // Take a screenshot.
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            ScreenShot(window, "screenshots", "s");
            // sf::sleep(sf::milliseconds(150));
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
        {
            numLayers = (numLayers % 3) + 1;  // Cycle between 1, 2, 3 layers.
            sf::sleep(sf::milliseconds(150));
            paused = true;  // Pause the simulation when changing layers.
            vectorParticles.clear();
            InitializeFluidSimulation(vectorParticles, numLayers, currentScene);
            SetSimulationView(window, vectorParticles);
        }
    }
}