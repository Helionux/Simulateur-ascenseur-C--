#ifndef REQUEST_HPP
#define REQUEST_HPP

class Request {
private:
    int departureFloor;
    int destinationFloor;
    int passengerCount;

public:
    Request(int departure, int destination, int passengers = 1);

    int getDepartureFloor() const;
    int getDestinationFloor() const;
    int getPassengerCount() const;
};

#endif