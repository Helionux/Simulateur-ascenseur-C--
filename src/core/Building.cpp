#include "core/Building.hpp"

Building::Building(const SimulationConfig& configuration) : config(configuration)
{
    for (int level = getLowestLevel();
        level <= getHighestLevel();
        level++) {
            floors.emplace_back(level);
        }
}
int Building::getTotalLevels() const {
    return config.getTotalLevels();
}

int Building::getLowestLevel() const {
    return config.getLowestLevel();
}
int Building::getHighestLevel() const {
    return config.getHighestLevel();
}

bool Building::levelExists(int level) const {
    return level >= getLowestLevel() && level <= getHighestLevel();
}

const std::vector<Floor>& Building::getFloors() const {
    return floors;
}
