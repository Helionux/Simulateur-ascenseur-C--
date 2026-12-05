#include "core/Elevator.hpp"


// Constructeur

Elevator::Elevator(int elevatorId, int initialFloor)
    :id(elevatorId), currentFloor(initialFloor), targetFloor(initialFloor)
{}

// Récupérer l'identifiant
int Elevator::getId() const {
    return id;
}

// Récupérer le niveau actuel
int Elevator::getCurrentFloor() const {
    return currentFloor;
}
// Récupérer la destination
int Elevator::getTargetFloor() const {
    return targetFloor;
}
// Définir la destination
void Elevator::setTargetFloor(int floor) {
    targetFloor = floor;
}
// Deplacer l'ascenseur d'un etage
void Elevator::move() {
    if(currentFloor < targetFloor) {
        currentFloor++;
    }
    else if (currentFloor > targetFloor) {
        currentFloor--;
    }
}
// Vérifier si l'ascenseur est arrivé

bool Elevator::isAtTarget() const {
    return currentFloor == targetFloor;
}