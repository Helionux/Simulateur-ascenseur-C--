
cmake_minimum_required(VERSION 3.16)

project(asc_simu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Recherche de SDL3
find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)

# Création de l'exécutable
add_executable(asc_simu

    src/main.cpp

    src/config/SimulationConfig.cpp

    src/core/Elevator.cpp
    src/core/Floor.cpp
    src/core/Building.cpp
    src/core/Controller.cpp

    src/ui/ConsoleUI.cpp
    src/ui/GraphicUI.cpp
    src/core/Request.cpp
)

# Répertoire des fichiers headers
target_include_directories(asc_simu PRIVATE include)

# Liaison avec SDL3
target_link_libraries(asc_simu PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf)
