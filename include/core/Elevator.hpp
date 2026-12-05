
#ifndef ELEVATOR_HPP
#define ELEVATOR_HPP

class Elevator {
private:
    int id;
    int currentFloor;
    int targetFloor;

public:
    // Constructeur
    Elevator(int elevatorId, int initialFloor);

    // Informations sur l'ascenseur
    int getId() const;
    int getCurrentFloor() const;
    int getTargetFloor() const;

    // Modifier la destination
    void setTargetFloor(int floor);

    void move();

    // Vérifier la position
    bool isAtTarget() const;
};

#endif
