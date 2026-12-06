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
