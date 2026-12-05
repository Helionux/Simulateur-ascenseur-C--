#include "core/Controller.hpp"

Controller::Controller(const SimulationConfig& config) {
    for (int i = 1; i <= config.getNumberOfElevators(); i++){
        elevators.emplace_back(i, 0);
    }
}


int Controller::getNumberOfElevators() const {
    return elevators.size();
}


Elevator* Controller::getElevator(int elevatorId) {
    for (Elevator& elevator : elevators) {
        if(elevator.getId() == elevatorId) {
            return &elevator;
        }
    }

    return nullptr;
}