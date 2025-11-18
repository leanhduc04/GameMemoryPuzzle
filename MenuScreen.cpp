#include "MenuScreen.h"
#include <SDL.h>
#include <SDL_ttf.h>

using namespace std;

// Ham chinh cua man menu
int MenuScreen::run(SDL_Renderer* renderer, TTF_Font* font) {
    loadBackground(renderer);
    SDL_Event e;
    int winW = 1000, winH = 800;

    SDL_Rect easy; easy.x = (winW - 240) / 2; easy.y = 200; easy.w = 240; easy.h = 80;
    SDL_Rect med;  med.x  = (winW - 240) / 2; med.y  = 320; med.w  = 240; med.h  = 80;
    SDL_Rect hard; hard.x = (winW - 240) / 2; hard.y = 440; hard.w = 240; hard.h = 80;

    while (1) {
        SDL_SetRenderDrawColor(renderer, 25, 25, 40, 255);
        SDL_RenderClear(renderer);
        renderBackground(renderer);

        // Ve nut
        SDL_SetRenderDrawColor(renderer, 60, 160, 60, 255);
        SDL_RenderFillRect(renderer, &easy);
        SDL_SetRenderDrawColor(renderer, 200, 160, 40, 255);
        SDL_RenderFillRect(renderer, &med);
        SDL_SetRenderDrawColor(renderer, 200, 60, 60, 255);
        SDL_RenderFillRect(renderer, &hard);

        // Ve chu
        SDL_Color white = {255,255,255};
        SDL_Surface* s;
        SDL_Texture* t;
        SDL_Rect r;

        s = TTF_RenderText_Solid(font, "MEMORY PUZZLE GAME", white);
        t = SDL_CreateTextureFromSurface(renderer, s);
        r.x = winW/2 - s->w/2; r.y = 80; r.w = s->w; r.h = s->h;
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s); SDL_DestroyTexture(t);

        s = TTF_RenderText_Solid(font, "Easy (2x4)", white);
        t = SDL_CreateTextureFromSurface(renderer, s);
        r.x = winW/2 - s->w/2; r.y = easy.y + 20; r.w = s->w; r.h = s->h;
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s); SDL_DestroyTexture(t);

        s = TTF_RenderText_Solid(font, "Medium (3x4)", white);
        t = SDL_CreateTextureFromSurface(renderer, s);
        r.x = winW/2 - s->w/2; r.y = med.y + 20; r.w = s->w; r.h = s->h;
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s); SDL_DestroyTexture(t);

        s = TTF_RenderText_Solid(font, "Hard (4x4)", white);
        t = SDL_CreateTextureFromSurface(renderer, s);
        r.x = winW/2 - s->w/2; r.y = hard.y + 20; r.w = s->w; r.h = s->h;
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s); SDL_DestroyTexture(t);

        SDL_RenderPresent(renderer);

        // Su kien chuot
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) return 0;
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                SDL_Point p;
                p.x = e.button.x; p.y = e.button.y;
                if (SDL_PointInRect(&p, &easy)) return 1;
                if (SDL_PointInRect(&p, &med))  return 2;
                if (SDL_PointInRect(&p, &hard)) return 3;
            }
        }
        SDL_Delay(10);
    }
}

