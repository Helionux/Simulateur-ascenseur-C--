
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
    float currentPosition;
    int targetFloor;
    int targetFloor;
    ElevatorPhase phase;
    ElevatorDirection direction;

    int capacity;
    int passengerCount;

public:
    Elevator(int elevatorId, int initialFloor, int maxCapacity);

    int getId() const;
    int getCurrentFloor() const;
    float getCurrentPosition() const;
    int getTargetFloor() const;

    ElevatorPhase getPhase() const;
    void setPhase(ElevatorPhase newPhase);
    bool isIdle() const;

    ElevatorDirection getDirection() const;
    void setDirection(ElevatorDirection newDirection);

    void setTargetFloor(int floor);
    void move(float deltaTime);
    bool isAtTarget() const;

    int getCapacity() const;
    int getPassengerCount() const;
    int getAvailableCapacity() const;

    bool canAcceptPassengers(int count) const;
    bool boardPassengers(int count);
    bool dropOffPassengers(int count);
};
#endif
