#include "BaseScreen.h"

BaseScreen::BaseScreen() {
    background = NULL;
}

BaseScreen::~BaseScreen() {
    if (background != NULL)
        SDL_DestroyTexture(background);
}

void BaseScreen::loadBackground(SDL_Renderer* renderer) {
    background = IMG_LoadTexture(renderer, "assets/images/background.jpg");
    if (background == NULL) {
        cout << "Warning: cannot load background.jpg: " << IMG_GetError() << endl;
    }
}

void BaseScreen::renderBackground(SDL_Renderer* renderer) {
    if (background != NULL)
        SDL_RenderCopy(renderer, background, NULL, NULL);
}

