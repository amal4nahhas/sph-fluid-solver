/************************************************************
 * Project: SPH Fluid Solver in 2D
 * Author: Amal Nahhas <amal4nahhas@gmail.com>
 ************************************************************/

#include "HelperFunctions.h"
#include <cmath>
#include <iostream>
#include <sstream>

// ____________________________________________________________________________________________________________________________________
bool AreFloatsEqual(float a, float b, float epsilon) { return std::fabs(a - b) < epsilon; }

// ____________________________________________________________________________________________________________________________________
bool AreVector2fEqual(const sf::Vector2f &a, const sf::Vector2f &b, float epsilon)
{
    return AreFloatsEqual(a.x, b.x, epsilon) && AreFloatsEqual(a.y, b.y, epsilon);
}

// _________________________________________________________________________________________________
float ComputeDistance(const Particle &a, const Particle &b)
{
    float dx = b.position.x - a.position.x;
    float dy = b.position.y - a.position.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    return distance;
}

// _____________________________________________________________________________
bool IsCloseToBoundary(Particle &particle, unsigned int windowWidth, unsigned int windowHeight)
{
    float offset = particle.spacing / 2.0f;
    float xStart = windowWidth / 4;
    xStart += offset;
    float xEnd = 3 * windowWidth / 4;
    xEnd += offset;
    float yStart = (windowHeight - (xEnd - xStart)) / 2;
    yStart += offset;
    float yEnd = windowHeight - yStart;
    yEnd += offset;
    if (particle.position.x <= xStart + particle.spacing * 2 ||
        particle.position.x >= xEnd - particle.spacing * 2 ||
        particle.position.y <= yStart + particle.spacing * 2 ||
        particle.position.y >= yEnd - particle.spacing * 2)
    {
        return true;
    }
    return false;
}

// ************************************************************************************************************************************
// ____________________________________________________________________________________________________________________________________
// ************************************************************************************************************************************

// ____________________________________________________________________________________________________________________________________
std::vector<float> ComputeMinsAndMaxs(VectorParticles &vectorParticles, int numParticlesFluid,
                                      bool boundaryOnly)
{
    std::vector<float> minsAndMaxs(4);  // minX, maxX, minY, maxY
    // Use numerical limits to compare the values.
    minsAndMaxs[0] = std::numeric_limits<float>::max();     // minX
    minsAndMaxs[1] = std::numeric_limits<float>::lowest();  // maxX
    minsAndMaxs[2] = std::numeric_limits<float>::max();     // minY
    minsAndMaxs[3] = std::numeric_limits<float>::lowest();

    // If boundary only, ignore the fluid particles.
    int particleIndex = boundaryOnly ? numParticlesFluid : 0;
    for (int i = particleIndex; i < vectorParticles.size(); i++)
    {
        // Set the min and max values for x and y positions.
        Particle &particle = vectorParticles[i];
        if (particle.position.x < minsAndMaxs[0]) minsAndMaxs[0] = particle.position.x;
        if (particle.position.x > minsAndMaxs[1]) minsAndMaxs[1] = particle.position.x;
        if (particle.position.y < minsAndMaxs[2]) minsAndMaxs[2] = particle.position.y;
        if (particle.position.y > minsAndMaxs[3]) minsAndMaxs[3] = particle.position.y;
    }
    return minsAndMaxs;
}

// ____________________________________________________________________________________________________________________________________
sf::Vector2f ComputeWorldSize(VectorParticles &vectorParticles, int numParticlesFluid,
                              bool boundaryOnly)
{
    std::vector<float> minsAndMaxs =
        ComputeMinsAndMaxs(vectorParticles, numParticlesFluid, boundaryOnly);
    // Go over all particles to find min and max positions.
    float minX = minsAndMaxs[0];
    float maxX = minsAndMaxs[1];
    float minY = minsAndMaxs[2];
    float maxY = minsAndMaxs[3];
    float worldSizeX = (maxX - minX);
    float worldSizeY = (maxY - minY);
    return sf::Vector2f(worldSizeX, worldSizeY);
}

// ____________________________________________________________________________________________________________________________________
sf::Vector2f ComputeCenterPosition(VectorParticles &vectorParticles, int numParticlesFluid,
                                   bool boundaryOnly)
{
    std::vector<float> minsAndMaxs =
        ComputeMinsAndMaxs(vectorParticles, numParticlesFluid, boundaryOnly);
    // Go over all particles to find min and max positions.
    float minX = minsAndMaxs[0];
    float maxX = minsAndMaxs[1];
    float minY = minsAndMaxs[2];
    float maxY = minsAndMaxs[3];
    float centerX = (minX + maxX) / 2.f;
    float centerY = (minY + maxY) / 2.f;
    return sf::Vector2f(centerX, centerY);
}

// ____________________________________________________________________________________________________________________________________
void LoadFont(sf::Font &font, const std::string &fontPath)
{
    if (!font.openFromFile(fontPath))
    {
        std::cerr << "Failed to load font!\n";
    }
}

// ____________________________________________________________________________________________________________________________________
void ScreenShot(sf::RenderWindow &window, std::string dirName, std::string fileName)
{
    std::filesystem::create_directories(dirName);

    sf::Texture tex(window.getSize());
    tex.update(window);

    sf::Image screenshot = tex.copyToImage();

    std::string path = std::string(dirName) + "/" + fileName + ".png";

    (void)screenshot.saveToFile(path);  // Void to ignore unused return value warning
}

// ____________________________________________________________________________________________________________________________________
void Record(sf::RenderWindow &window, std::string dirName, int &frameCounter)
{
    // ensure folder exists (C++17)
    std::filesystem::create_directories(dirName);
    sf::Texture tex(sf::Vector2u(window.getSize().x, window.getSize().y));
    tex.update(window);  // copy framebuffer to texture
    sf::Image screenshot = tex.copyToImage();

    // Zero-pad frame number to 6 digits for correct sorting (0000000.png, 0000001.png, etc.)
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(6) << frameCounter << ".png";
    std::string path = dirName + "/" + oss.str();

    (void)screenshot.saveToFile(path);  // Void to ignore unused return value warning
    ++frameCounter;
}

// ____________________________________________________________________________________________________________________________________
void ExportGIF(const std::string &frameDir, const std::string &outputPath, int delay)
{
    // Use simple numeric filenames that sort correctly both lexicographically and numerically
    std::string cmd = "magick -delay " + std::to_string(delay) + " -loop 0 -dispose Background " +
                      frameDir + "/*.png " + outputPath;
    std::cout << "Exporting GIF: " << cmd << "\n";
    int result = system(cmd.c_str());
    if (result == 0)
    {
        std::cout << "GIF exported successfully to " << outputPath << "\n";
        // Show macOS notification
        std::string notifCmd =
            "osascript -e 'display notification \"GIF export completed\" with title \"SPH "
            "Simulation\"'";
        system(notifCmd.c_str());
        // Also beep to alert user
        std::cout << "\a";  // ASCII bell character
    }
    else
    {
        std::cerr << "Failed to export GIF. Make sure ImageMagick is installed.\n";
    }
}

// ____________________________________________________________________________________________________________________________________
void ClearFrameDirectory(const std::string &dirName)
{
    for (const auto &entry : std::filesystem::directory_iterator(dirName))
    {
        if (entry.path().extension() == ".png")
        {
            std::filesystem::remove(entry.path());
            std::cout << "Deleted: " << entry.path().filename() << "\n";
        }
    }
}

// ____________________________________________________________________________________________________________________________________
std::uint8_t lerp8(std::uint8_t c0, std::uint8_t c1, float t)
{
    float c = c0 + (c1 - c0) * t;
    return static_cast<std::uint8_t>(
        c + 0.5f);  // add 0.5f for uprounding (ceiling instead of flooring).
}

// ____________________________________________________________________________________________________________________________________
sf::Color lerpColor(sf::Color color0, sf::Color color1, float t)
{
    sf::Color result;
    result.r = lerp8(color0.r, color1.r, t);
    result.g = lerp8(color0.g, color1.g, t);
    result.b = lerp8(color0.b, color1.b, t);
    result.a = 255;  // Keep alpha at maximum for full opacity.
    return result;
}