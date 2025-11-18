#include "GameScreen.h"
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <iostream>
#include <sstream>
#include <ctime>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

// Ham khoi tao man choi
GameScreen::GameScreen(SDL_Renderer* r, TTF_Font* f, int m)
    : renderer(r), font(f), mode(m), screenW(1000), screenH(800), topBar(80) {
    if (mode == 1) { rows = 2; cols = 4; }
    else if (mode == 2) { rows = 3; cols = 4; }
    else { rows = 4; cols = 4; }

    matchSfx = NULL;
    wrongSfx = NULL;
    attempts = 0;
    matchedPairs = 0;
}

// Ham huy man choi
GameScreen::~GameScreen() {
    map<string, SDL_Texture*>::iterator it;
    for (it = textures.begin(); it != textures.end(); ++it)
        SDL_DestroyTexture(it->second);

    if (matchSfx) Mix_FreeChunk(matchSfx);
    if (wrongSfx) Mix_FreeChunk(wrongSfx);
}

// Tai hinh anh va am thanh
bool GameScreen::loadAssets() {
    loadBackground(renderer);
    textures["back"] = IMG_LoadTexture(renderer, "assets/images/back.jpg");

    int pairs = rows * cols / 2;
    for (int i = 0; i < pairs; i++) {
        string k(1, char('A' + i));
        string path = "assets/images/" + k + ".jpg";
        textures[k] = IMG_LoadTexture(renderer, path.c_str());
    }

    matchSfx = Mix_LoadWAV("assets/sounds/match.wav");
    wrongSfx = Mix_LoadWAV("assets/sounds/wrong.wav");

    return true;
}

// Ham tron bai
void shuffleDeck(vector<string> &deck) {
    int n = (int)deck.size();
    srand((unsigned int)time(NULL));

    for (int i = 0; i < n; ++i) {
        int j = rand() % n;
        string temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Tao bo bai ngau nhien
void GameScreen::createCards() {
    cards.clear();
    attempts = 0;
    matchedPairs = 0;

    vector<string> deck;
    int pairs = rows * cols / 2;
    for (int i = 0; i < pairs; i++) {
        string s(1, char('A' + i));
        deck.push_back(s);
        deck.push_back(s);
    }

    shuffleDeck(deck);

    // Tinh kich thuoc va vi tri cac la bai
    int pad = 10;
    int usableH = screenH - topBar - pad * (rows + 1);
    int usableW = screenW - pad * (cols + 1);
    int cardH = usableH / rows;
    int cardW = usableW / cols;
    int offsetY = topBar + (screenH - topBar - (cardH * rows + pad * (rows + 1))) / 2;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int i = r * cols + c;
            string name = deck[i];

            SDL_Rect rect;
            rect.x = pad + c * (cardW + pad);
            rect.y = offsetY + r * (cardH + pad);
            rect.w = cardW;
            rect.h = cardH;

            cards.push_back(Card(textures[name], name, rect));
        }
    }
}

// Ham ve man hinh
void GameScreen::render() {
    SDL_SetRenderDrawColor(renderer, 20, 80, 120, 255);
    SDL_RenderClear(renderer);
    renderBackground(renderer);

    for (size_t i = 0; i < cards.size(); ++i)
        cards[i].draw(renderer, textures["back"]);

    SDL_Color white = {255, 255, 255};
    stringstream ss;
    ss << "Attempts: " << attempts << "  Matched: "
       << matchedPairs << "/" << (rows * cols / 2);
    SDL_Surface* s = TTF_RenderText_Solid(font, ss.str().c_str(), white);
    SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
    SDL_Rect r = {20, 20, s->w, s->h};
    SDL_RenderCopy(renderer, t, NULL, &r);
    SDL_FreeSurface(s);
    SDL_DestroyTexture(t);

    SDL_RenderPresent(renderer);
}


// Vong lap chinh cua man choi
int GameScreen::run(SDL_Renderer*, TTF_Font*) {
    loadAssets();
    createCards();

    SDL_Event e;
    int first = -1, second = -1;
    Uint32 flipTime = 0;
    bool running = true;

    while (running) {
        // Xu ly su kien
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) return 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_r) createCards();

            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                if (first != -1 && second != -1) break;
                int mx = e.button.x, my = e.button.y;
                for (int i = 0; i < (int)cards.size(); i++) {
                    if (!cards[i].isRevealed() && !cards[i].isMatched() && cards[i].isInside(mx, my)) {
                        cards[i].setRevealed(true);
                        if (first == -1) first = i;
                        else if (second == -1 && i != first) {
                            second = i;
                            flipTime = SDL_GetTicks();
                        }
                        break;
                    }
                }
            }
        }

        // Kiem tra ghep dung hay sai
        if (first != -1 && second != -1 && SDL_GetTicks() - flipTime > 700) {
            attempts++;
            if (cards[first].getName() == cards[second].getName()) {
                cards[first].setMatched(true);
                cards[second].setMatched(true);
                matchedPairs++;
                Mix_PlayChannel(-1, matchSfx, 0);
            } else {
                cards[first].setRevealed(false);
                cards[second].setRevealed(false);
                Mix_PlayChannel(-1, wrongSfx, 0);
            }
            first = -1;
            second = -1;
        }

        // Khi nguoi choi thang
		if (matchedPairs == rows * cols / 2) {
		    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
		    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
		    SDL_Rect overlay = {0, 0, screenW, screenH};
		    SDL_RenderFillRect(renderer, &overlay);
		
		    SDL_Color yellow = {255, 255, 0};
		    SDL_Color white = {255, 255, 255};
		    stringstream ss;
		    ss << "Congratulations! You won in " << attempts << " attempts!";
		    SDL_Surface* s = TTF_RenderText_Solid(font, ss.str().c_str(), yellow);
		    SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
		    SDL_Rect r = {(screenW - s->w) / 2, screenH / 2 - 100, s->w, s->h};
		    SDL_RenderCopy(renderer, t, NULL, &r);
		    SDL_FreeSurface(s);
		    SDL_DestroyTexture(t);
		    SDL_RenderPresent(renderer);
		    SDL_Delay(3000);
		
		    //Nhap ten nguoi choi
		    SDL_StartTextInput();
		    string playerName = "";
		    bool entering = true;
		    SDL_Event e;
		    while (entering) {
		        while (SDL_PollEvent(&e)) {
		            if (e.type == SDL_QUIT) return 0;
		            if (e.type == SDL_TEXTINPUT && playerName.size() < 15)
		                playerName += e.text.text;
		            if (e.type == SDL_KEYDOWN) {
		                if (e.key.keysym.sym == SDLK_BACKSPACE && !playerName.empty())
		                    playerName.erase(playerName.size() - 1);
		                else if (e.key.keysym.sym == SDLK_RETURN)
		                    entering = false;
		            }
		        }
		
				if (background) renderBackground(renderer);
		        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
		        SDL_RenderFillRect(renderer, &overlay);
		
		        SDL_Surface* sName = TTF_RenderText_Solid(font, ("Enter your name: " + playerName).c_str(), white);
		        SDL_Texture* tName = SDL_CreateTextureFromSurface(renderer, sName);
		        SDL_Rect rn = {(screenW - sName->w) / 2, screenH / 2, sName->w, sName->h};
		        SDL_RenderCopy(renderer, tName, NULL, &rn);
		        SDL_FreeSurface(sName);
		        SDL_DestroyTexture(tName);
		        SDL_RenderPresent(renderer);
		        SDL_Delay(16);
		    }
		    SDL_StopTextInput();
		    if (playerName.empty()) playerName = "Player";
		
		    string filename;
		    if (mode == 1) filename = "assets/data/scores_easy.txt";
		    else if (mode == 2) filename = "assets/data/scores_medium.txt";
		    else filename = "assets/data/scores_hard.txt";
		
		    ofstream out(filename.c_str(), ios::app);
		    if (out.is_open()) {
		        out << playerName << " " << attempts << endl;
		        out.close();
		    }
		
		    int nextAction = 1;
		    showLeaderboard(nextAction);
		
		    if (nextAction == 2) {
		        createCards();
		        attempts = 0;
		        matchedPairs = 0;
		        continue;
		    } else if (nextAction == 1) {
		        return 1;
		    }
		}
        render();
		SDL_Delay(10);
    }
    return 0;
}

bool compareScores(pair<string,int> a, pair<string,int> b) {
	return a.second < b.second;
}

//Bang xep hang
void GameScreen::showLeaderboard(int& nextAction) {
    string filename;
    if (mode == 1) filename = "assets/data/scores_easy.txt";
    else if (mode == 2) filename = "assets/data/scores_medium.txt";
    else filename = "assets/data/scores_hard.txt";

    ifstream in(filename.c_str());
    vector< pair<string, int> > scores;
    string name; int attempts;
    while (in >> name >> attempts)
    scores.push_back(make_pair(name, attempts));

	in.close();

	sort(scores.begin(), scores.end(), compareScores);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    if (background) renderBackground(renderer);

    SDL_Color black = {0, 0, 0};
    SDL_Color yellow = {255, 255, 0};
    SDL_Color white = {255, 255, 255};

    string title = "LEADERBOARD - ";
    if (mode == 1) title += "EASY";
    else if (mode == 2) title += "MEDIUM";
    else title += "HARD";

    SDL_Surface* sTitle = TTF_RenderText_Solid(font, title.c_str(), white);
    SDL_Texture* tTitle = SDL_CreateTextureFromSurface(renderer, sTitle);
    SDL_Rect rt = {(1000 - sTitle->w) / 2, 50, sTitle->w, sTitle->h};
    SDL_RenderCopy(renderer, tTitle, NULL, &rt);
    SDL_FreeSurface(sTitle);
    SDL_DestroyTexture(tTitle);

    int y = 160;
    for (int i = 0; i < (int)scores.size() && i < 5; i++) {
        stringstream ss;
        ss << i + 1 << ". " << scores[i].first << " - " << scores[i].second << " attempts";
        SDL_Surface* s = TTF_RenderText_Solid(font, ss.str().c_str(), yellow);
        SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
        SDL_Rect r = {380, y, s->w, s->h};
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s);
        SDL_DestroyTexture(t);
        y += 60;
    }

    SDL_Surface* s2 = TTF_RenderText_Solid(font, "Press N to return to menu | R to replay", black);
    SDL_Texture* t2 = SDL_CreateTextureFromSurface(renderer, s2);
    SDL_Rect r2 = {(1000 - s2->w) / 2, 650, s2->w, s2->h};
    SDL_RenderCopy(renderer, t2, NULL, &r2);
    SDL_FreeSurface(s2);
    SDL_DestroyTexture(t2);

    SDL_RenderPresent(renderer);

    SDL_Event e;
    bool waiting = true;
    while (waiting) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) { nextAction = 1; return; }
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_n) { nextAction = 1; waiting = false; break; }
                if (e.key.keysym.sym == SDLK_r) { nextAction = 2; waiting = false; break; }
            }
        }
        SDL_Delay(10);
	}
}


