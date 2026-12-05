#include "core/Controller.hpp"
#include <iostream>
#include <cmath>
#include <limits>


// Constructeur
Controller::Controller(const SimulationConfig& config) : building(config) 
{
    // Créer les ascenseurs selon la configuration
    for (int i = 1; i <= config.getNumberOfElevators(); i++) {
        elevators.emplace_back(i, 0);
    }
}

// Récupérer le nombre d'ascenseurs
int Controller::getNumberOfElevators() const {
    return elevators.size();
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

        std::cout << "Ascenseur : " << elevator.getId()
                  << " | Position : " << elevator.getCurrentFloor()
                  << " | Phase : ";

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
    Elevator* elevator = findBestElevator(departure);

    if (elevator == nullptr) {
        // std::cout << "Aucun ascenseur disponible." << std::endl;
        return false;
    }

    std::cout << "\nAscenseur selectionne : "
              << elevator->getId() << std::endl;

    // PHASE 1 : récupérer le passager
    elevator->setPhase(ElevatorPhase::PICKUP);
    elevator->setTargetFloor(departure);

    std::cout << "\n--- PHASE PICKUP ---" << std::endl;

    moveElevatorToTarget(*elevator);

    std::cout << "Passager recupere au niveau "
              << departure << std::endl;

    // PHASE 2 : transporter le passager
    elevator->setPhase(ElevatorPhase::DROPOFF);
    elevator->setTargetFloor(destination);

    std::cout << "\n--- PHASE DROPOFF ---" << std::endl;

    moveElevatorToTarget(*elevator);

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

Elevator* Controller::findBestElevator(int departureFloor) {
    Elevator* bestElevator = nullptr;

    int minDistance = std::numeric_limits<int>::max();

    for(Elevator& elevator : elevators) {
        if(!elevator.isIdle()){
            continue;
        }
        int distance = std::abs(
            elevator.getCurrentFloor() - departureFloor
        );
        if(distance < minDistance) {
            minDistance = distance;
            bestElevator = &elevator;
        }
    }
    return bestElevator;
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