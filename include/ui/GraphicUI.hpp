#ifndef GRAPHIC_UI_HPP
#define GRAPHIC_UI_HPP

#include <SDL3/SDL.h>
#include "core/Controller.hpp"

class GraphicUI {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;

    Controller& controller;

    bool running;
    static constexpr int WINDOW_WIDTH = 1200;
    static constexpr int WINDOW_HEIGHT = 800;

    static constexpr int FLOOR_HEIGHT = 45;
    static constexpr int BUILDING_X = 250;
    static constexpr int BUILDING_Y = 80;

    static constexpr int ELEVATOR_WIDTH = 90;
    static constexpr int ELEVATOR_GAP = 20;
    void renderBuilding();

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
