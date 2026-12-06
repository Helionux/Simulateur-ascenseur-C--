#include "ui/GraphicUI.hpp"
#include <cstdio>
#include <iostream>

GraphicUI::GraphicUI(Controller& controller)
    : window(nullptr),
      renderer(nullptr),
      font(nullptr),
      controller(controller),
      running(false),
      lastSimulationUpdate(0),
      previousFrameTime(0),
      departureInput(""),
      destinationInput(""),
      passengerInput(""),
      activeField(ActiveField::NONE),
      statusMessage("Entrez les informations de votre demande.")
{
}

void GraphicUI::handleTextInput(const char* text)
{
    switch (activeField)
    {
        case ActiveField::DEPARTURE:
            departureInput += text;
            break;

        case ActiveField::DESTINATION:
            destinationInput += text;
            break;

        case ActiveField::PASSENGERS:
            passengerInput += text;
            break;

        case ActiveField::NONE:
            break;
    }
}

void GraphicUI::renderControlPanel()
{
    // Fond du panneau
    SDL_FRect panel = {
        static_cast<float>(PANEL_X),
        static_cast<float>(PANEL_Y),
        static_cast<float>(PANEL_WIDTH),
        static_cast<float>(PANEL_HEIGHT)
    };

    SDL_SetRenderDrawColor(renderer, 35, 35, 35, 255);
    SDL_RenderFillRect(renderer, &panel);

    // Titre
    renderText("CONTROLE ASCENSEUR", PANEL_X + 20, PANEL_Y + 20);

    // Labels
    renderText("Depart :", INPUT_X, DEPARTURE_Y - 25);
    renderText("Destination :", INPUT_X, DESTINATION_Y - 25);
    renderText("Passagers :", INPUT_X, PASSENGERS_Y - 25);

    // Champs de saisie
    SDL_FRect departure = {
        static_cast<float>(INPUT_X),
        static_cast<float>(DEPARTURE_Y),
        static_cast<float>(INPUT_WIDTH),
        static_cast<float>(INPUT_HEIGHT)
    };

    SDL_FRect destination = {
        static_cast<float>(INPUT_X),
        static_cast<float>(DESTINATION_Y),
        static_cast<float>(INPUT_WIDTH),
        static_cast<float>(INPUT_HEIGHT)
    };

    SDL_FRect passengers = {
        static_cast<float>(INPUT_X),
        static_cast<float>(PASSENGERS_Y),
        static_cast<float>(INPUT_WIDTH),
        static_cast<float>(INPUT_HEIGHT)
    };

    // Couleurs des champs
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_RenderFillRect(renderer, &departure);
    SDL_RenderFillRect(renderer, &destination);
    SDL_RenderFillRect(renderer, &passengers);

    // Valeurs saisies
    renderText(departureInput.c_str(), INPUT_X + 10, DEPARTURE_Y + 12);
    renderText(destinationInput.c_str(), INPUT_X + 10, DESTINATION_Y + 12);
    renderText(passengerInput.c_str(), INPUT_X + 10, PASSENGERS_Y + 12);

    // Bouton
    SDL_FRect button = {
        static_cast<float>(INPUT_X),
        static_cast<float>(BUTTON_Y),
        static_cast<float>(INPUT_WIDTH),
        static_cast<float>(BUTTON_HEIGHT)
    };

    SDL_SetRenderDrawColor(renderer, 40, 120, 220, 255);
    SDL_RenderFillRect(renderer, &button);

    renderText("Appeler l'ascenseur", INPUT_X + 20, BUTTON_Y + 15);

    // Message de statut
    renderText(statusMessage.c_str(), PANEL_X + 10, PANEL_Y + PANEL_HEIGHT + 20);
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

    SDL_StartTextInput(window);
    return true;
}

void GraphicUI::handleEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            running = false;
        }

        else if (event.type == SDL_EVENT_TEXT_INPUT)
        {
            handleTextInput(event.text.text);
        }

        else if (event.type == SDL_EVENT_KEY_DOWN)
        {
            if (event.key.key == SDLK_BACKSPACE)
            {
                switch (activeField)
                {
                    case ActiveField::DEPARTURE:
                        if (!departureInput.empty())
                            departureInput.pop_back();
                        break;

                    case ActiveField::DESTINATION:
                        if (!destinationInput.empty())
                            destinationInput.pop_back();
                        break;

                    case ActiveField::PASSENGERS:
                        if (!passengerInput.empty())
                            passengerInput.pop_back();
                        break;

                    case ActiveField::NONE:
                        break;
                }
            }
        }

        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            float mouseX = static_cast<float>(event.button.x);
            float mouseY = static_cast<float>(event.button.y);

            if (mouseX >= INPUT_X &&
                mouseX <= INPUT_X + INPUT_WIDTH &&
                mouseY >= DEPARTURE_Y &&
                mouseY <= DEPARTURE_Y + INPUT_HEIGHT)
            {
                activeField = ActiveField::DEPARTURE;
            }
            else if (mouseX >= INPUT_X &&
                     mouseX <= INPUT_X + INPUT_WIDTH &&
                     mouseY >= DESTINATION_Y &&
                     mouseY <= DESTINATION_Y + INPUT_HEIGHT)
            {
                activeField = ActiveField::DESTINATION;
            }
            else if (mouseX >= INPUT_X &&
                     mouseX <= INPUT_X + INPUT_WIDTH &&
                     mouseY >= PASSENGERS_Y &&
                     mouseY <= PASSENGERS_Y + INPUT_HEIGHT)
            {
                activeField = ActiveField::PASSENGERS;
            }
            else if (mouseX >= INPUT_X &&
                mouseX <= INPUT_X + INPUT_WIDTH &&
                mouseY >= BUTTON_Y &&
                mouseY <= BUTTON_Y + BUTTON_HEIGHT)
            {
                activeField = ActiveField::NONE;
                submitRequest();
            }
            else
            {
                activeField = ActiveField::NONE;
            }
        }
    }
}

void GraphicUI::submitRequest()
{
    // Vérifier que tous les champs sont remplis
    if (departureInput.empty() ||
        destinationInput.empty() ||
        passengerInput.empty())
    {
        statusMessage = "Veuillez remplir tous les champs.";
        return;
    }

    // Empêcher une nouvelle demande pendant une simulation
    if (controller.isSimulationRunning())
    {
        lastSimulationUpdate = SDL_GetTicks();
        statusMessage = "Une simulation est deja en cours.";
        return;
    }

    try
    {
        std::size_t posDeparture;
        std::size_t posDestination;
        std::size_t posPassengers;

        int departure = std::stoi(departureInput, &posDeparture);
        int destination = std::stoi(destinationInput, &posDestination);
        int passengers = std::stoi(passengerInput, &posPassengers);

        // Vérifier que les champs contiennent uniquement des entiers
        if (posDeparture != departureInput.size() ||
            posDestination != destinationInput.size() ||
            posPassengers != passengerInput.size())
        {
            statusMessage = "Veuillez saisir uniquement des nombres.";
            return;
        }

        // Vérifier les niveaux
      

        if (departure < controller.getLowestLevel() ||
            departure > controller.getHighestLevel() ||
            destination < controller.getLowestLevel() ||
            destination > controller.getHighestLevel())
        {
            statusMessage = "Niveau invalide.";
            return;
        }

        if (departure == destination)
        {
            statusMessage = "Depart et destination identiques.";
            return;
        }

        if (passengers <= 0)
        {
            statusMessage = "Nombre de passagers invalide.";
            return;
        }

        Request request(departure, destination, passengers);

        if (controller.startRequest(request))
        {
            statusMessage = "Demande envoyee avec succes.";
        }
        else
        {
            statusMessage = "Aucun ascenseur disponible.";
        }
    }
    catch (const std::exception&)
    {
        statusMessage = "Valeurs numeriques invalides.";
    }
}

void GraphicUI::update()
{
    Uint64 currentTime = SDL_GetTicks();

    if (previousFrameTime == 0) {
        previousFrameTime = currentTime;
    }

    float deltaTime =
        static_cast<float>(currentTime - previousFrameTime) / 1000.0f;

    previousFrameTime = currentTime;

    if (controller.isSimulationRunning()) {
        controller.updateSimulation(deltaTime);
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
    renderControlPanel();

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