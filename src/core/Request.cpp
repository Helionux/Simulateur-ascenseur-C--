#include "core/Request.hpp"

// Constructeur
Request::Request(int departure, int destination)
    : departureFloor(departure),
      destinationFloor(destination)
{}
// Récupérer le niveau de départ
int Request::getDepartureFloor() const {
    return departureFloor;
}

// Récupérer le niveau de destination

int Request::getDestinationFloor() const {
    return destinationFloor;
}