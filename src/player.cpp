#include "player.hpp"

Player::Player(float x, float y)
    : m_x(x), m_y(y) {
}

void Player::render(SDL_Renderer* renderer) {
    SDL_FRect rect = { m_x - m_width / 2, m_y - m_height / 2, m_width, m_height };
    SDL_SetRenderDrawColor(renderer, 100, 200, 100, 255);
    SDL_RenderFillRect(renderer, &rect);
}