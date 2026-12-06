#include "core/Request.hpp"
#include <stdexcept>

// Constructeur
Request::Request(int departure, int destination, int passengers)
    : departureFloor(departure),
      destinationFloor(destination),
      passengerCount(passengers)
{
    if (passengers <= 0) {
        throw std::invalid_argument(
            "Le nombre de passagers doit etre superieur a zero."
        );
    }
}

// Recuperer le niveau de depart
int Request::getDepartureFloor() const {
    return departureFloor;
}

// Recuperer la destination
int Request::getDestinationFloor() const {
    return destinationFloor;
}

// Recuperer le nombre de passagers
int Request::getPassengerCount() const {
    return passengerCount;
}