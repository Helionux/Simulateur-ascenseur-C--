#ifndef BUILDING_HPP
#define BUILDING_HPP

#include "config/SimulationConfig.hpp"
#include "core/Floor.hpp"
#include <vector>

class Building {
    private: 
        SimulationConfig config;
        std::vector<Floor> floors;

    public: 
        Building(const SimulationConfig& configuration);

        int getTotalLevels() const;
        int getLowestLevel() const;
        int getHighestLevel() const;
        
        bool levelExists(int level) const;

        const std::vector<Floor>& getFloors() const;
};

#endif