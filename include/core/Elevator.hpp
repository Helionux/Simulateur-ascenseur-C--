
#ifndef ELEVATOR_HPP
#define ELEVATOR_HPP

enum class ElevatorPhase {
    IDLE,
    PICKUP,
    DROPOFF
};
enum class ElevatorDirection {
    UP,
    DOWN,
    STOPPED
};

class Elevator {
private:
    int id;
    int currentFloor;
    int targetFloor;
    ElevatorPhase phase;
    ElevatorDirection direction;

public:
    // Constructeur
    Elevator(int elevatorId, int initialFloor);

    // Informations sur l'ascenseur
    int getId() const;
    int getCurrentFloor() const;
    int getTargetFloor() const;

    // Gestion de la phase
    ElevatorPhase getPhase() const;
    void setPhase(ElevatorPhase newPhase);
    bool isIdle() const;

    ElevatorDirection getDirection() const;
    void setDirection(ElevatorDirection newDirection);

    // Modifier la destination
    void setTargetFloor(int floor);

    // Déplacement
    void move();

    // Vérifier la position
    bool isAtTarget() const;
};

#endif
