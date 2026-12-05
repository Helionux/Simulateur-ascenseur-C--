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

    return 0;
}