#ifndef CONTROLLER_HPP
#define CONTROLLER_HPP

#include "core/Elevator.hpp"
#include "core/Request.hpp"
#include "core/Building.hpp"
#include "config/SimulationConfig.hpp"
#include <vector>


class Controller {
private:
    std::vector<Elevator> elevators;

    void moveElevatorToTarget(Elevator& elevator);

    Building building;

public:
    Controller(const SimulationConfig& config);

    int getNumberOfElevators() const;

    Elevator* getElevator(int elevatorId);

    bool requestElevator(const Request& request);

    Elevator* findBestElevator(int departureFloor);

    void displayElevators() const;
};

#endif