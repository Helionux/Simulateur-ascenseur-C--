#include "ui/GraphicUI.hpp"

#include <iostream>

GraphicUI::GraphicUI(Controller& controller)
    : window(nullptr),
      renderer(nullptr),
      controller(controller),
      running(false)
{
}

GraphicUI::~GraphicUI()
{
    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
    }

    if (window != nullptr) {
        SDL_DestroyWindow(window);
    }

    SDL_Quit();
}
bool GraphicUI::initialize()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Erreur SDL_Init : "
                  << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow(
        "HELIONUX - Simulateur d'ascenseurs",
        1200,
        800,
        SDL_WINDOW_RESIZABLE
    );

    if (window == nullptr) {
        std::cerr << "Erreur creation fenetre : "
                  << SDL_GetError() << std::endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);

    if (renderer == nullptr) {
        std::cerr << "Erreur creation renderer : "
                  << SDL_GetError() << std::endl;
        return false;
    }

    running = true;

    return true;
}

void GraphicUI::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }
    }
}

void GraphicUI::update()
{
    if (controller.isSimulationRunning()) {
        controller.updateSimulation();
    }
}

void GraphicUI::render()
{
    // Couleur de fond : gris très sombre
    SDL_SetRenderDrawColor(
        renderer,
        25, 25, 30, 255
    );

    // Effacer l'écran
    SDL_RenderClear(renderer);

    // Afficher le rendu
    SDL_RenderPresent(renderer);
}

void GraphicUI::renderBuilding()
{
    int totalLevels = 15;

    int buildingHeight = totalLevels * FLOOR_HEIGHT;

    int buildingY = BUILDING_Y;

    SDL_FRect buildingRect = {
        static_cast<float>(BUILDING_X),
        static_cast<float>(buildingY),
        400.0f,
        static_cast<float>(buildingHeight)
    };

    // Contour de l'immeuble
    SDL_SetRenderDrawColor(renderer, 90, 90, 100, 255);
    SDL_RenderRect(renderer, &buildingRect);

    // Séparation des étages
    for (int i = 0; i < totalLevels; i++) {

        int y = buildingY + i * FLOOR_HEIGHT;

        SDL_SetRenderDrawColor(renderer, 65, 65, 75, 255);

        SDL_RenderLine(
            renderer,
            BUILDING_X,
            y,
            BUILDING_X + 400,
            y
        );
    }
}

void GraphicUI::run()
{
    while (running) {

        handleEvents();

        update();

        render();

        SDL_Delay(16);
    }
}