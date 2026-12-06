#include <iostream>

#include "config/SimulationConfig.hpp"
#include "core/Controller.hpp"
#include "ui/GraphicUI.hpp"

int main()
{
    SimulationConfig config(8, 2, 3);

    Controller controller(config);

    GraphicUI ui(controller);

    if (!ui.initialize()) {
        std::cerr << "Impossible d'initialiser l'interface graphique."
                  << std::endl;
        return 1;
    }

    ui.run();

    return 0;
}