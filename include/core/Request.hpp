#ifndef REQUEST_HPP
#define REQUEST_HPP

class Request {
private:
    int departureFloor;
    int destinationFloor;

public:
    // Constructeur
    Request(int departure, int destination);

    // Informations sur la demande
    int getDepartureFloor() const;
    int getDestinationFloor() const;
};

#endif