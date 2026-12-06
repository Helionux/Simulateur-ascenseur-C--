
#include <iostream>

#include "config/SimulationConfig.hpp"
#include "core/Controller.hpp"
#include "core/Request.hpp"

int main() {

    SimulationConfig config(12, 2, 3);
    Controller controller(config);

    Request request(3, 8, 4);

    std::cout << "========== TEST SIMULATION PROGRESSIVE =========="
              << std::endl;

    if (!controller.startRequest(request)) {
        std::cout << "Impossible de lancer la demande."
                  << std::endl;
        return 1;
    }

    while (controller.isSimulationRunning()) {

        controller.updateSimulation();

        for (int i = 1; i <= controller.getNumberOfElevators(); i++) {

            Elevator* elevator = controller.getElevator(i);

            std::cout << "Ascenseur " << elevator->getId()
                      << " | Niveau : " << elevator->getCurrentFloor()
                      << " | Passagers : " << elevator->getPassengerCount()
                      << std::endl;
        }

        std::cout << "-----------------------------------" << std::endl;
    }

    std::cout << "Mission terminee." << std::endl;

    controller.displayElevators();

    return 0;
}
