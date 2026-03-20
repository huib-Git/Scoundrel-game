#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SDL3/SDL.h>

class Player {
public:
    Player(float x, float y);
    void render(SDL_Renderer* renderer);

private:
    float m_x;
    float m_y;
    float m_width = 50.0f;
    float m_height = 50.0f;
};

#endif