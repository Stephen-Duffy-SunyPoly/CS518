#include "qnd/math.hpp"

SDL_FPoint operator+(const SDL_FPoint & a, const SDL_FPoint & b) {
    SDL_FPoint result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
}

SDL_FPoint &operator+=(SDL_FPoint & a, const SDL_FPoint & b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}

SDL_FPoint operator-(const SDL_FPoint & a, const SDL_FPoint & b) {
    SDL_FPoint result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
}

SDL_FPoint& operator-=(SDL_FPoint& a, const SDL_FPoint& b) {
    a.x -= b.x;
    a.y -= b.y;
    return a;
}

SDL_FPoint &operator*=(SDL_FPoint & a, const float b) {
    a.x *= b;
    a.y *= b;
    return a;
}

SDL_FPoint operator*(const SDL_FPoint & a, const float b) {
    SDL_FPoint result;
    result.x = a.x * b;
    result.y = a.y * b;
    return result;
}

SDL_FPoint normalize(const SDL_FPoint& a) {
    float lengthF = length(a);
    return {a.x / lengthF, a.y/ lengthF};
}

float length(const SDL_FPoint & a) {
    return SDL_sqrtf(a.x*a.x + a.y*a.y);
}

bool operator^(const SDL_FRect& r, const SDL_FPoint& p) {
    return p.x >= r.x && p.x <= r.x+r.w && p.y >= r.y && p.y <= r.y+r.h;
}

float operator*(const SDL_FPoint &a) {
    return a.x*a.x + a.y*a.y;
}

bool squareCircleCollide(const SDL_FPoint &squareCorner, const float size, const SDL_FPoint &circleCenter, const float radius) {
    const float closestX = SDL_max(squareCorner.x, SDL_min(circleCenter.x, squareCorner.x + size));
    const float closestY = SDL_max(squareCorner.y, SDL_min(circleCenter.y, squareCorner.y + size));
    const float dx = circleCenter.x - closestX;
    const float dy = circleCenter.y - closestY;

    return dx * dx + dy * dy <= radius * radius;
}

bool operator^(const SDL_FRect& r, const SDL_FRect& r2) {
    return r.x <= r2.x+r2.w &&
   r.x+r.w >= r2.x &&
   r.y <= r2.y+r2.h &&
   r.y+r.h >= r2.y;
}
