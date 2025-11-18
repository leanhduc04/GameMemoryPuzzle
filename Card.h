#pragma once
#include <SDL.h>
#include <string>

using namespace std;

class Card {
private:
    SDL_Texture* texture;  // hinh anh la bai
    SDL_Rect rect;         // vi tri va kich thuoc
    string name;           // ten la bai (A, B, C...)
    bool revealed;         // da lat chua
    bool matched;          // da ghep dung chua

public:
    Card(SDL_Texture* tex, string n, SDL_Rect r);

    // Ve la bai ra man hinh
    void draw(SDL_Renderer* renderer, SDL_Texture* back);

    // Kiem tra chuot co click vao bai khong
    bool isInside(int x, int y);

    // Getter va Setter
    string getName() const;
    bool isRevealed() const;
    bool isMatched() const;
    void setRevealed(bool val);
    void setMatched(bool val);
};

