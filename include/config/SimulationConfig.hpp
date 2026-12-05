#ifndef SIMULATION_CONFIG_HPP
#define SIMULATION_CONFIG_HPP

class SimulationConfig {
    private: 
        int numberOfFloors;
        int numberOfBasements;
        int  numberOfElevators;
    
    public: 
    // Constructeur
        SimulationConfig(
            int floors,
            int basements,
            int elevators
        );

        // Ascenseurs
        int getNumberOfFloors() const;
        int getNumberOfBasements() const;
        int getNumberOfElevators() const;

        // Information sur la simulation
        int getTotalLevels() const;
        int getLowestLevel() const;
        int getHighestLevel() const;
};

#endif