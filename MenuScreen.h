#pragma once
#include "BaseScreen.h"

class MenuScreen : public BaseScreen {
public:
    int run(SDL_Renderer* renderer, TTF_Font* font);
};
