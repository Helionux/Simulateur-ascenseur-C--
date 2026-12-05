
#include <iostream>

#include "config/SimulationConfig.hpp"
#include "core/Controller.hpp"
#include "core/Request.hpp"

int main() {

    // Configuration du bâtiment
    SimulationConfig config(12, 2, 3);

    // Création du contrôleur
    Controller controller(config);

    int departure;
    int destination;

    std::cout << "\n========== SIMULATEUR D'ASCENSEUR =========="
              << std::endl;

    // Saisie du niveau de départ
    std::cout << "Entrez votre niveau de depart : ";

    if (!(std::cin >> departure)) {
        std::cout << "Erreur : veuillez entrer un nombre valide."
                  << std::endl;
        return 1;
    }

    // Saisie de la destination
    std::cout << "Entrez votre destination : ";

    if (!(std::cin >> destination)) {
        std::cout << "Erreur : veuillez entrer un nombre valide."
                  << std::endl;
        return 1;
    }

    // Création de la demande
    Request request(departure, destination);

    // Transmission de la demande au contrôleur
    controller.requestElevator(request);

    return 0;
}
