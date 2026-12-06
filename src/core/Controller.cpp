#include "core/Controller.hpp"
#include <iostream>
#include <cmath>
#include <limits>


// Constructeur
Controller::Controller(const SimulationConfig& config)
    : building(config),
      activeElevator(nullptr),
      activeDeparture(0),
      activeDestination(0),
      activePassengerCount(0),
      simulationRunning(false)
{
    const int capacities[] = {11, 9, 13};
    const int defaultCapacity = 11;

    for (int i = 1; i <= config.getNumberOfElevators(); i++) {

        int capacity = (i <= 3)
            ? capacities[i - 1]
            : defaultCapacity;

        elevators.emplace_back(i, 0, capacity);
    }
}
// Récupérer le nombre d'ascenseurs
int Controller::getNumberOfElevators() const {
    return elevators.size();
}
int Controller::getTotalLevels() const
{
    return building.getTotalLevels();
}

int Controller::getLowestLevel() const
{
    return building.getLowestLevel();
}

int Controller::getHighestLevel() const
{
    return building.getHighestLevel();
}

// Récupérer un ascenseur par son identifiant
Elevator* Controller::getElevator(int elevatorId) {

    for (Elevator& elevator : elevators) {

        if (elevator.getId() == elevatorId) {
            return &elevator;
        }
    }

    return nullptr;
}
// Afficher l'état de tous les ascenseurs
void Controller::displayElevators() const {

    std::cout << "\n========== ETAT DES ASCENSEURS =========="
              << std::endl;

    for (const Elevator& elevator : elevators) {

        std::cout << "\nAscenseur : " << elevator.getId() << std::endl;
        std::cout << "Capacite maximale : "
                  << elevator.getCapacity() << std::endl;
        std::cout <<"Passagers : "
                  << elevator.getPassengerCount() << std::endl;
        std::cout <<"Places disponibles : "
                  << elevator.getAvailableCapacity() << std::endl;

        std::cout << "Position : "
                  << elevator.getCurrentFloor() << std::endl;

        std::cout << "Direction : ";

        switch (elevator.getDirection()) {
            case ElevatorDirection::UP:
                std::cout << "UP";
                break;

            case ElevatorDirection::DOWN:
                std::cout << "DOWN";
                break;

            case ElevatorDirection::STOPPED:
                std::cout << "STOPPED";
                break;
        }

        std::cout << std::endl;

        std::cout << "Phase : ";

        switch (elevator.getPhase()) {
            case ElevatorPhase::IDLE:
                std::cout << "IDLE";
                break;

            case ElevatorPhase::PICKUP:
                std::cout << "PICKUP";
                break;

            case ElevatorPhase::DROPOFF:
                std::cout << "DROPOFF";
                break;
        }

        std::cout << std::endl;
    }
}

// Recevoir et traiter une demande d'ascenseur
bool Controller::requestElevator(const Request& request) {

    int departure = request.getDepartureFloor();
    int destination = request.getDestinationFloor();

    if(!building.levelExists(departure)) {
        // std::cout << "Erreur : le niveau de depart n'existe pas."
                //   << std::endl;
        return false;
    }

    if(!building.levelExists(destination)) {
        // std::cout <<  "Erreur : le niveau de destination n'existe pas."
                //   << std::endl;
        return false;
    }

    if(departure == destination) {
        // std::cout << "Erreur : le depart et la destion sont identiques."
                //   << std::endl;
        return false;
    }

    std::cout << "\n--- NOUVELLE DEMANDE ---" << std::endl;

    std::cout << "Niveau de depart : "
              << departure << std::endl;

    std::cout << "Destination : "
              << destination << std::endl;

    // Rechercher le meilleur ascenseur
    int passengerCount = request.getPassengerCount();

    Elevator* elevator = findBestElevator(
        departure,
        passengerCount
    );

    if (elevator == nullptr) {
        std::cout << "Aucun ascenseur ne possede une capacite suffisante "
                  << "pour accueillir "
                  << passengerCount << " passager(s)."
                  << std::endl;

        return false;
    } 

    std::cout << "\nAscenseur selectionne : "
              << elevator->getId() << std::endl;

    // PHASE 1 : récupérer le passager
    elevator->setPhase(ElevatorPhase::PICKUP);
    elevator->setTargetFloor(departure);

    std::cout << "\n--- PHASE PICKUP ---" << std::endl;

    moveElevatorToTarget(*elevator);
    if(!elevator->boardPassengers(passengerCount)) {
        std::cout << "Erreur : impossible d'embarquer les passagers."
                  << std::endl;

        elevator->setPhase(ElevatorPhase::IDLE);
        return false;
    }

    std::cout << passengerCount
              << " passager(s) embarque(s) dans l'ascenseur "
              << elevator->getId() << "."
              << std::endl;

    std::cout << "Passager recupere au niveau "
              << departure << std::endl;

    // PHASE 2 : transporter le passager
    elevator->setPhase(ElevatorPhase::DROPOFF);
    elevator->setTargetFloor(destination);

    std::cout << "\n--- PHASE DROPOFF ---" << std::endl;

    moveElevatorToTarget(*elevator);
    if (!elevator->dropOffPassengers(passengerCount)) {
        std::cout << "Erreur : impossible de faire descendre les passagers."
                  << std::endl;

        elevator->setPhase(ElevatorPhase::IDLE);
        return false;
    }

    std::cout << passengerCount
              << " passager(s) descendu(s) de l'ascenseur "
              << elevator->getId() << "."
              << std::endl;

    std::cout << "Passager depose au niveau "
              << destination << std::endl;

    // FIN DE LA MISSION
    elevator->setPhase(ElevatorPhase::IDLE);

    std::cout << "\n--- MISSION TERMINEE ---" << std::endl;

    std::cout << "Ascenseur : "
              << elevator->getId() << std::endl;

    std::cout << "Position finale : "
              << elevator->getCurrentFloor() << std::endl;

    std::cout << "Phase : IDLE" << std::endl;
    displayElevators();

    return true;
}

Elevator* Controller::findBestElevator(
    int departureFloor,
    int passengerCount
) {
    Elevator* bestElevator = nullptr;
    int minDistance = std::numeric_limits<int>::max();

    for (Elevator& elevator : elevators) {

        // Ignorer les ascenseurs déjà occupés.
        if (!elevator.isIdle()) {
            continue;
        }

        // Ignorer les ascenseurs dont la capacité est insuffisante.
        if (!elevator.canAcceptPassengers(passengerCount)) {
            continue;
        }

        int distance = std::abs(
            elevator.getCurrentFloor() - departureFloor
        );

        if (distance < minDistance) {
            minDistance = distance;
            bestElevator = &elevator;
        }
    }

    return bestElevator;
}


bool Controller::startRequest(const Request& request) {

    // Empêcher le lancement d'une nouvelle mission
    // si une autre est déjà en cours.
    if (simulationRunning) {
        return false;
    }

    int departure = request.getDepartureFloor();
    int destination = request.getDestinationFloor();
    int passengers = request.getPassengerCount();

    // Vérifier les niveaux
    if (!building.levelExists(departure) ||
        !building.levelExists(destination) ||
        departure == destination) {
        return false;
    }

    // Rechercher le meilleur ascenseur
    Elevator* elevator = findBestElevator(
        departure,
        passengers
    );

    if (elevator == nullptr) {
        return false;
    }

    // Enregistrer les informations de la mission
    activeElevator = elevator;
    activeDeparture = departure;
    activeDestination = destination;
    activePassengerCount = passengers;

    // Préparer la phase de récupération
    activeElevator->setPhase(ElevatorPhase::PICKUP);
    activeElevator->setTargetFloor(activeDeparture);

    simulationRunning = true;

    return true;
}


// Déplacer un ascenseur jusqu'à sa destination
void Controller::moveElevatorToTarget(Elevator& elevator) {

    while (!elevator.isAtTarget()) {

        elevator.move();

        std::cout << "Ascenseur "
                  << elevator.getId()
                  << " : niveau "
                  << elevator.getCurrentFloor()
                  << std::endl;
    }
}


void Controller::updateSimulation(float deltaTime) {

    // Vérifier qu'une mission est en cours
    if (!simulationRunning || activeElevator == nullptr) {
        return;
    }

    // Déplacer l'ascenseur d'un seul niveau
    if (!activeElevator->isAtTarget()) {
        activeElevator->move(deltaTime);
        return;
    }

    // Arrivée au niveau de récupération
    if (activeElevator->getPhase() == ElevatorPhase::PICKUP) {

        if (!activeElevator->boardPassengers(activePassengerCount)) {
            simulationRunning = false;
            activeElevator->setPhase(ElevatorPhase::IDLE);
            activeElevator = nullptr;
            return;
        }

        // Préparer le trajet vers la destination
        activeElevator->setPhase(ElevatorPhase::DROPOFF);
        activeElevator->setTargetFloor(activeDestination);

        return;
    }

    // Arrivée à la destination
    if (activeElevator->getPhase() == ElevatorPhase::DROPOFF) {

        activeElevator->dropOffPassengers(activePassengerCount);

        activeElevator->setPhase(ElevatorPhase::IDLE);

        // Libérer la mission
        activeElevator = nullptr;
        simulationRunning = false;
    }
}

bool Controller::isSimulationRunning() const {
    return simulationRunning;
}