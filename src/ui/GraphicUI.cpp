#include "ui/GraphicUI.hpp"
#include <cstdio>
#include <iostream>

GraphicUI::GraphicUI(Controller& controller)
    : window(nullptr),
      renderer(nullptr),
      font(nullptr),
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
    if (!TTF_Init()) {
        std::cerr << "Erreur TTF_Init : "
                  << SDL_GetError() << std::endl;
        return false;
    }
    font = TTF_OpenFont(
        "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
        18
    );

    if (font == nullptr) {
        std::cerr << "Erreur chargement police : "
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

    renderBuilding();
    renderElevatorShafts();
    renderElevators();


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

void GraphicUI::renderElevatorShafts()
{
    for (int i = 0; i < 3; i++) {

        int x = BUILDING_X + 40 + i * (ELEVATOR_WIDTH + ELEVATOR_GAP);

        SDL_FRect shaft = {
            static_cast<float>(x),
            static_cast<float>(BUILDING_Y),
            static_cast<float>(ELEVATOR_WIDTH),
            static_cast<float>(15 * FLOOR_HEIGHT)
        };

        // Fond de la cage
        SDL_SetRenderDrawColor(renderer, 12, 12, 18, 255);
        SDL_RenderFillRect(renderer, &shaft);

        // Contour de la cage
        SDL_SetRenderDrawColor(renderer, 110, 110, 125, 255);
        SDL_RenderRect(renderer, &shaft);
    }
}
void GraphicUI::renderElevators()
{
    for (int i = 1; i <= controller.getNumberOfElevators(); i++) {

        Elevator* elevator = controller.getElevator(i);

        if (elevator == nullptr) {
            continue;
        }

        int x = BUILDING_X + 40 + (i - 1) * (ELEVATOR_WIDTH + ELEVATOR_GAP);

        int level = elevator->getCurrentFloor();

        // Conversion du niveau réel en position graphique

        int y = BUILDING_Y + (12 - level) * FLOOR_HEIGHT;
        SDL_FRect cabin = {
            static_cast<float>(x + 5),
            static_cast<float>(y + 5),
            static_cast<float>(ELEVATOR_WIDTH - 10),
            static_cast<float>(FLOOR_HEIGHT - 10)
        };

        // Couleur de la cabine
        SDL_SetRenderDrawColor(renderer, 255, 77, 77, 255);

        SDL_RenderFillRect(renderer, &cabin);
    }
}

void GraphicUI::renderFloorLabels()
{
    for (int level = -2; level <= 12; level++) {
        int y = BUILDING_Y + (12 - level) * FLOOR_HEIGHT + 12;

        char label[8];
        std::snprintf(label, sizeof(label), "%d", level);

        renderText(label, BUILDING_X - 45, y);
    }
}