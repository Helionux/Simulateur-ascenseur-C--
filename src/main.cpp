#include <iostream>
#include "core/Elevator.hpp"
#include "config/SimulationConfig.hpp"
#include "core/Controller.hpp"
#include <iostream>

int main() {

    // Configuration du bâtiment
    SimulationConfig config(12, 2, 3);

    // Création du contrôleur
    Controller controller(config);

    std::cout << "--- TEST DU CONTROLLER ---" << std::endl;

    std::cout << "Nombre d'ascenseurs : "
              << controller.getNumberOfElevators()
              << std::endl;

    
    Elevator* elevator = controller.getElevator(2);

    if (elevator != nullptr) {

        std::cout << "Ascenseur trouve : "
                  << elevator->getId() << std::endl;

        std::cout << "Position actuelle : "
              << elevator->getCurrentFloor() << std::endl;

    }
    else {
        std::cout << "Ascenseur introuvable." << std::endl;
    }   

    // Créer une demande du niveau 3 vers le niveau 8
    Request request(3, 8);

// Transmettre la demande au contrôleur
    controller.requestElevator(request);
    // Simuler le déplacement de l'ascenseur
Elevator* selected = controller.getElevator(1);

std::cout << "\n--- DEPLACEMENT DE L'ASCENSEUR ---"
          << std::endl;



    // Tester la sélection du meilleur ascenseur
Elevator* best = controller.findBestElevator(3);

if (best != nullptr) {

    std::cout << "\n--- MEILLEUR ASCENSEUR ---" << std::endl;

    std::cout << "Identifiant : "
              << best->getId() << std::endl;

    std::cout << "Position : "
              << best->getCurrentFloor() << std::endl;

              // Tester les phases de l'ascenseur
Elevator* elevator = controller.getElevator(1);

std::cout << "\n--- TEST DES PHASES ---" << std::endl;

if (elevator->isIdle()) {
    std::cout << "Ascenseur au repos." << std::endl;
}

elevator->setPhase(ElevatorPhase::PICKUP);

std::cout << "Phase PICKUP active : "
          << (elevator->getPhase() == ElevatorPhase::PICKUP ? "Oui" : "Non")
          << std::endl;

elevator->setPhase(ElevatorPhase::DROPOFF);

std::cout << "Phase DROPOFF active : "
          << (elevator->getPhase() == ElevatorPhase::DROPOFF ? "Oui" : "Non")
          << std::endl;
}
    return 0;
}