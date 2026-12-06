// #include <iostream>

// #include "config/SimulationConfig.hpp"
// #include "core/Controller.hpp"
// #include "core/Request.hpp"

// int main() {

//     SimulationConfig config(12, 2, 3);
//     Controller controller(config);

//     int departure;
//     int destination;
//     char continueSimulation;

//     std::cout << "\n========== SIMULATEUR D'ASCENSEUR =========="
//               << std::endl;

//     while (true) {

//         std::cout << "\nEntrez votre niveau de depart : ";

//         while (!(std::cin >> departure)) {
//             std::cout << "Erreur : entrez un niveau numerique : ";
//             std::cin.clear();
//             std::cin.ignore(10000, '\n');
//         }

//         std::cout << "Entrez votre destination : ";

//         while (!(std::cin >> destination)) {
//             std::cout << "Erreur : entrez une destination numerique : ";
//             std::cin.clear();
//             std::cin.ignore(10000, '\n');
//         }

//         Request request(departure, destination);

//         bool success = controller.requestElevator(request);

//         if (!success) {
//             std::cout << "\nDemande non traitee. Veuillez recommencer."
//                       << std::endl;
//             continue;
//         }

//         do {
//             std::cout << "\nVoulez-vous effectuer une autre demande ? (o/n) : ";
//             std::cin >> continueSimulation;

//             if (continueSimulation != 'o' &&
//                 continueSimulation != 'O' &&
//                 continueSimulation != 'n' &&
//                 continueSimulation != 'N') {

//                 std::cout << "Reponse invalide. Entrez o ou n."
//                           << std::endl;
//             }

//         } while (continueSimulation != 'o' &&
//                  continueSimulation != 'O' &&
//                  continueSimulation != 'n' &&
//                  continueSimulation != 'N');

//         if (continueSimulation == 'n' || continueSimulation == 'N') {
//             break;
//         }
//     }

//     std::cout << "\nFin de la simulation." << std::endl;

//     return 0;
// }
