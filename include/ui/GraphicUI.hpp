#ifndef GRAPHIC_UI_HPP
#define GRAPHIC_UI_HPP

#include <SDL3/SDL.h>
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
    static constexpr int WINDOW_WIDTH = 1600;
    static constexpr int WINDOW_HEIGHT = 1000;

    static constexpr int FLOOR_HEIGHT = 58;

    static constexpr int BUILDING_X = 650;
    static constexpr int BUILDING_Y = 50;
    static constexpr int BUILDING_WIDTH = 700;

    static constexpr int ELEVATOR_WIDTH = 160;
    static constexpr int ELEVATOR_GAP = 35;

    void renderBuilding();
    void renderElevatorShafts();
    void renderElevators();
    void renderFloorLabels();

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
