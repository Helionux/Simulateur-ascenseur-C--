#include "config/SimulationConfig.hpp"
#include <stdexcept>


// Constructeur

SimulationConfig::SimulationConfig(
    int floors,
    int basements,
    int elevators
) : numberOfFloors(floors), numberOfBasements(basements),
    numberOfElevators(elevators) {
    if(floors < 1 || basements < 0 || elevators < 1) {
        throw std::invalid_argument("Configuration invalide : le nombre d'étages doit être supérieur ou égal à 1, le nombre de sous-sols doit être supérieur ou égal à 0 et le nombre d'ascenseurs doit être supérieur ou égal à 1.");
    }

    numberOfFloors =floors;
    numberOfBasements = basements;
    numberOfElevators = elevators;
}

// Ascenseurs

int SimulationConfig::getNumberOfFloors() const {
    return numberOfFloors;
}
int SimulationConfig::getNumberOfBasements() const {
    return numberOfBasements;
}
int SimulationConfig::getNumberOfElevators() const {
    return numberOfElevators;
}

// Nombre total de niveaux

int SimulationConfig::getTotalLevels() const {
    return numberOfFloors + numberOfBasements + 1;
}
// niveau le plus bas

int SimulationConfig::getLowestLevel() const {
    return -numberOfBasements;
}

int SimulationConfig::getHighestLevel() const {
    return numberOfFloors;
}


