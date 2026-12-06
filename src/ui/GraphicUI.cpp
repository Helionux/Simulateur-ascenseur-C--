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