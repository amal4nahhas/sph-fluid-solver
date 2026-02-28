cmake_minimum_required(VERSION 3.16)
project(SPH VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#-- - macOS toolchain defaults -- -- -- -- -- -- -- -- -- -- -- -- -- -- -
set(CMAKE_OSX_ARCHITECTURES "arm64")
set(CMAKE_OSX_SYSROOT "/Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk") # <
# -THIS IS THE FIX
#-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --

#Tell CMake where SFML 3 is installed(Homebrew prefix)
#set(SFML_DIR "/opt/homebrew/opt/sfml/lib/cmake/SFML")

#Use the SFML 3 package name and components
find_package(SFML 3 COMPONENTS Graphics Audio Window System REQUIRED)

add_executable(SPH
            src/SPH.cpp
            src/Particle.cpp
            src/NeighbourSearch.cpp
            src/ParticleSimulation.cpp
            src/ParticleVisualization.cpp
            src/ParticleSettings.cpp
            src/Analysis.cpp
            src/InputManager.cpp
            src/KernelFunction.cpp
            src/HelperFunctions.cpp
)

# Add src directory for header includes
target_include_directories(SPH PRIVATE src)

#Link SFML targets(note capitalized 'SFML::' namespace in v3)
target_link_libraries(SPH PRIVATE SFML::Graphics SFML::Audio SFML::Window SFML::System)
