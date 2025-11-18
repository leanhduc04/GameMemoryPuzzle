#include "Card.h"

Card::Card(SDL_Texture* tex, string n, SDL_Rect r)
    : texture(tex), rect(r), name(n), revealed(false), matched(false) {}

void Card::draw(SDL_Renderer* renderer, SDL_Texture* back) {
    if (revealed || matched)
        SDL_RenderCopy(renderer, texture, NULL, &rect);
    else
        SDL_RenderCopy(renderer, back, NULL, &rect);
}

bool Card::isInside(int x, int y) {
    SDL_Point p;
    p.x = x;
    p.y = y;
    return SDL_PointInRect(&p, &rect) == SDL_TRUE;
}

string Card::getName() const { return name; }
bool Card::isRevealed() const { return revealed; }
bool Card::isMatched() const { return matched; }
void Card::setRevealed(bool val) { revealed = val; }
void Card::setMatched(bool val) { matched = val; }

