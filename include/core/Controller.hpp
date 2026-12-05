#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "core/Elevator.hpp"
#include "config/SimulationConfig.hpp"
#include <vector>

class Controller {
private:
    std::vector<Elevator> elevators;

public:
    Controller(const SimulationConfig& config);

    int getNumberOfElevators() const;
    Elevator* getElevator(int elevatorId);
};

#endif