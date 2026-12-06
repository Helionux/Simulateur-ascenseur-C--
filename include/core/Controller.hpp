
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
    Building building;

    // État de la mission en cours
    Elevator* activeElevator;

    int activeDeparture;
    int activeDestination;
    int activePassengerCount;
    
    bool simulationRunning;
    

    void moveElevatorToTarget(Elevator& elevator);

public:
    Controller(const SimulationConfig& config);

    int getNumberOfElevators() const;

    Elevator* getElevator(int elevatorId);

    bool requestElevator(const Request& request);

    Elevator* findBestElevator(int departureFloor, int passengerCount);

    void displayElevators() const;

    // Nouvelles méthodes pour la simulation progressive
    bool startRequest(const Request& request);
    void updateSimulation(float deltaTime);
    bool isSimulationRunning() const;

    int getTotalLevels() const;
    int getLowestLevel() const;
    int getHighestLevel() const;
};

#endif
