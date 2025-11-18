#pragma once
#include "BaseScreen.h"
#include "Card.h"
#include <vector>
#include <map>
#include <string>
#include <SDL_mixer.h>

using namespace std;

class GameScreen : public BaseScreen {
private:
    SDL_Renderer* renderer;
    TTF_Font* font;
    int mode;
    const int screenW;
    const int screenH;
    const int topBar;
    map<string, SDL_Texture*> textures;
    Mix_Chunk *matchSfx;
    Mix_Chunk *wrongSfx;
    vector<Card> cards;
    int rows, cols;
    int attempts;
    int matchedPairs;

public:
    GameScreen(SDL_Renderer* r, TTF_Font* f, int m);
    ~GameScreen();

    bool loadAssets();
    void createCards();
    void showLeaderboard(int& nextAction);
    int run(SDL_Renderer*, TTF_Font*);
    void render();
};

