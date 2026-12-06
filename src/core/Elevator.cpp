    #include "core/Elevator.hpp"
    #include <stdexcept>
    // Constructeur

    Elevator::Elevator(int elevatorId, int initialFloor, int maxCapacity)
        : id(elevatorId),
        currentFloor(initialFloor),
        currentPosition(initialFloor),
        targetFloor(initialFloor),
        phase(ElevatorPhase::IDLE),
        direction(ElevatorDirection::STOPPED),
        capacity(maxCapacity),
        passengerCount(0)
    {
        if (maxCapacity <= 0) {
            throw std::invalid_argument(
                "La capacite doit etre superieure a zero."
            );
        }
    }

    // Récupérer l'identifiant
    int Elevator::getId() const {
        return id;
    }

    // Récupérer le niveau actuel
    int Elevator::getCurrentFloor() const {
        return currentFloor;
    }
    float Elevator::getCurrentPosition() const {
    return currentPosition;
    }
    // Récupérer la destination
    int Elevator::getTargetFloor() const {
        return targetFloor;
    }
    // Définir la destination
    void Elevator::setTargetFloor(int floor) {
        targetFloor = floor;
    }
    // Récupérer la phase actuelle
    ElevatorPhase Elevator::getPhase() const {
        return phase;
    }

    // Modifier la phase
    void Elevator::setPhase(ElevatorPhase newPhase) {
        phase = newPhase;
    }

    // Retourner la direction actuelle
    ElevatorDirection Elevator::getDirection() const {
        return direction;
    }

    // Modifier la direction
    void Elevator::setDirection(ElevatorDirection newDirection) {
        direction = newDirection;
    }

    // Vérifier si l'ascenseur est libre
    bool Elevator::isIdle() const {
        return phase == ElevatorPhase::IDLE;
    }
    // Deplacer l'ascenseur d'un etage
    void Elevator::move(float deltaTime)
    {
        constexpr float SPEED = 1.5f; // Etages par seconde

        if (currentPosition < targetFloor)
        {
            direction = ElevatorDirection::UP;
            currentPosition += SPEED * deltaTime;

            if (currentPosition >= targetFloor)
            {
                currentPosition = static_cast<float>(targetFloor);
            }
        }
        else if (currentPosition > targetFloor)
        {
            direction = ElevatorDirection::DOWN;
            currentPosition -= SPEED * deltaTime;

            if (currentPosition <= targetFloor)
            {
                currentPosition = static_cast<float>(targetFloor);
            }
        }

        // Synchroniser le niveau logique
        currentFloor = static_cast<int>(currentPosition);

        // Arrêter l'ascenseur à destination
        if (currentPosition == static_cast<float>(targetFloor))
        {
            direction = ElevatorDirection::STOPPED;
        }
    }
    void Elevator::move()
{
    if (currentPosition < targetFloor)
    {
        direction = ElevatorDirection::UP;
        currentPosition += 1.0f;

        if (currentPosition > targetFloor)
        {
            currentPosition = static_cast<float>(targetFloor);
        }
    }
    else if (currentPosition > targetFloor)
    {
        direction = ElevatorDirection::DOWN;
        currentPosition -= 1.0f;

        if (currentPosition < targetFloor)
        {
            currentPosition = static_cast<float>(targetFloor);
        }
    }

    currentFloor = static_cast<int>(currentPosition);

    if (isAtTarget())
    {
        direction = ElevatorDirection::STOPPED;
    }
}

    // Synchroniser le niveau logique
    

    // Vérifier si l'ascenseur est arrivé

    bool Elevator::isAtTarget() const {
        return currentPosition == static_cast<float>(targetFloor);
    }

    // Recuperer la capacite maximale
    int Elevator::getCapacity() const {
        return capacity;
    }

    // Recuperer le nombre actuel de passagers
    int Elevator::getPassengerCount() const {
        return passengerCount;
    }

    // Calculer le nombre de places disponibles
    int Elevator::getAvailableCapacity() const {
        return capacity - passengerCount;
    }

    // Verifier si l'ascenseur peut accepter des passagers
    bool Elevator::canAcceptPassengers(int count) const {
        return count > 0 && getAvailableCapacity() >= count;
    }
    // Faire monter des passagers dans l'ascenseur
    bool Elevator::boardPassengers(int count) {
        if (!canAcceptPassengers(count)) {
            return false;
        }

        passengerCount += count;
        return true;
    }

    // Faire descendre des passagers de l'ascenseur
    bool Elevator::dropOffPassengers(int count) {
        if (count <= 0 || count > passengerCount) {
            return false;
        }

        passengerCount -= count;
        return true;
    }