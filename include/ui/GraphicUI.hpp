#ifndef GRAPHIC_UI_HPP
#define GRAPHIC_UI_HPP

#include <SDL3/SDL.h>
#include <string>
#include <SDL3_ttf/SDL_ttf.h>
#include "core/Controller.hpp"

class GraphicUI {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    void renderText(const char* text, int x, int y);
    Controller& controller;

    bool running;
    Uint64 lastSimulationUpdate;
    Uint64 previousFrameTime;
    // Champs de saisie
    std::string departureInput;
    std::string destinationInput;
    std::string passengerInput;

    // Champ actuellement sélectionné
    enum class ActiveField {
        NONE,
        DEPARTURE,
        DESTINATION,
        PASSENGERS
    };

    ActiveField activeField;

    // Message de retour
    std::string statusMessage;
    static constexpr int WINDOW_WIDTH = 1600;
    static constexpr int WINDOW_HEIGHT = 1000;

    static constexpr int FLOOR_HEIGHT = 58;
    static constexpr int PANEL_X = 40;
    static constexpr int PANEL_Y = 100;
    static constexpr int PANEL_WIDTH = 300;
    static constexpr int PANEL_HEIGHT = 350;

    static constexpr int INPUT_HEIGHT = 45;
    static constexpr int BUTTON_HEIGHT = 50;

    static constexpr int INPUT_X = PANEL_X + 20;
    static constexpr int INPUT_WIDTH = PANEL_WIDTH - 40;

    static constexpr int DEPARTURE_Y = PANEL_Y + 90;
    static constexpr int DESTINATION_Y = PANEL_Y + 165;
    static constexpr int PASSENGERS_Y = PANEL_Y + 240;

    static constexpr int BUTTON_Y = PANEL_Y + 300;

    int getBuildingX() const;
    static constexpr int BUILDING_Y = 50;
    static constexpr int ELEVATOR_WIDTH = 160;
    static constexpr int ELEVATOR_GAP = 35;
    int getBuildingWidth() const;

    void renderBuilding();
    void renderElevatorShafts();
    void renderElevators();
    void renderFloorLabels();
    // Gestion du formulaire
    void renderControlPanel();
    void handleTextInput(const char* text);
    void submitRequest();

public:
    explicit GraphicUI(Controller& controller);

    ~GraphicUI();

    bool initialize();

    void handleEvents();

    void update();

    void render();

    void run();
};

#endif
