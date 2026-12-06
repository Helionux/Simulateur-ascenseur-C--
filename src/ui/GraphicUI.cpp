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
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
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
    renderFloorLabels();
    renderElevatorShafts();
    renderElevators();


    SDL_RenderPresent(renderer);

}

void GraphicUI::renderBuilding()
{
    int totalLevels = controller.getTotalLevels();
    int buildingHeight = totalLevels * FLOOR_HEIGHT;

    SDL_FRect building = {
        static_cast<float>(getBuildingX()),
        static_cast<float>(BUILDING_Y),
        static_cast<float>(getBuildingWidth() + 40),
        static_cast<float>(buildingHeight)
    };

    SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
    SDL_RenderFillRect(renderer, &building);

    // Dessiner les séparations entre les étages
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);

    for (int i = 1; i < totalLevels; i++) {
        float y = BUILDING_Y + i * FLOOR_HEIGHT;

        SDL_RenderLine(
            renderer,
            getBuildingX(),
            y,
            getBuildingX() + getBuildingWidth() + 40,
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
    int numberOfElevators = controller.getNumberOfElevators();
    int totalLevels = controller.getTotalLevels();

    // Calculer la largeur totale des cages
    int totalShaftsWidth = getBuildingWidth();

    int startX = getBuildingX() + 20;

    for (int i = 0; i < numberOfElevators; i++) {

        int x = startX + i * (ELEVATOR_WIDTH + ELEVATOR_GAP);

        SDL_FRect shaft = {
            static_cast<float>(x),
            static_cast<float>(BUILDING_Y),
            static_cast<float>(ELEVATOR_WIDTH),
            static_cast<float>(totalLevels * FLOOR_HEIGHT)
        };

        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderFillRect(renderer, &shaft);

        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderRect(renderer, &shaft);
    }
}
void GraphicUI::renderElevators()
{
    int numberOfElevators = controller.getNumberOfElevators();

    int startX = getBuildingX() + 20;

    for (int i = 1; i <= numberOfElevators; i++) {

        Elevator* elevator = controller.getElevator(i);

        if (elevator == nullptr) {
            continue;
        }

        int x = startX + (i - 1) * (ELEVATOR_WIDTH + ELEVATOR_GAP);

        int level = elevator->getCurrentFloor();

        // Conversion du niveau réel en position verticale
        int y = BUILDING_Y +
                (controller.getHighestLevel() - level) * FLOOR_HEIGHT;

        SDL_FRect cabin = {
            static_cast<float>(x + 8),
            static_cast<float>(y + 5),
            static_cast<float>(ELEVATOR_WIDTH - 16),
            static_cast<float>(FLOOR_HEIGHT - 10)
        };

        SDL_SetRenderDrawColor(renderer, 40, 140, 220, 255);
        SDL_RenderFillRect(renderer, &cabin);

        SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
        SDL_RenderRect(renderer, &cabin);
    }
}
void GraphicUI::renderFloorLabels()
{
    int lowestLevel = controller.getLowestLevel();
    int highestLevel = controller.getHighestLevel();

    for (int level = lowestLevel; level <= highestLevel; level++) {

        int y = BUILDING_Y +
                (highestLevel - level) * FLOOR_HEIGHT + 12;

        char label[8];
        std::snprintf(label, sizeof(label), "%d", level);

        renderText(label, getBuildingX() - 45, y);
    }
}

void GraphicUI::renderText(const char* text, int x, int y)
{
    SDL_Color color = {240, 240, 240, 255};

    SDL_Surface* surface = TTF_RenderText_Blended(
        font, text, 0, color
    );

    if (surface == nullptr) {
        std::cerr << "Erreur rendu texte : "
                  << SDL_GetError() << std::endl;
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(
        renderer, surface
    );

    if (texture == nullptr) {
        std::cerr << "Erreur creation texture texte : "
                  << SDL_GetError() << std::endl;
        SDL_DestroySurface(surface);
        return;
    }

    SDL_FRect destination = {
        static_cast<float>(x),
        static_cast<float>(y),
        static_cast<float>(surface->w),
        static_cast<float>(surface->h)
    };

    SDL_DestroySurface(surface);

    SDL_RenderTexture(renderer, texture, nullptr, &destination);

    SDL_DestroyTexture(texture);
}

int GraphicUI::getBuildingWidth() const
{
    int numberOfElevators = controller.getNumberOfElevators();

    if (numberOfElevators <= 0) {
        return 0;
    }

    return numberOfElevators * ELEVATOR_WIDTH
           + (numberOfElevators - 1) * ELEVATOR_GAP;
}

int GraphicUI::getBuildingX() const
{
    int buildingWidth = getBuildingWidth() + 40;

    return (WINDOW_WIDTH - buildingWidth) / 2;
}