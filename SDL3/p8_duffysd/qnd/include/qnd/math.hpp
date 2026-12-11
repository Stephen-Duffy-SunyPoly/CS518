//quick and dirty math functions and operator overloads
#ifndef QND_MATH_HPP
#define QND_MATH_HPP
#include "SDL3/SDL_rect.h"
SDL_FPoint operator+(const SDL_FPoint & a, const SDL_FPoint & b);

SDL_FPoint &operator+=(SDL_FPoint & a, const SDL_FPoint & b);

SDL_FPoint operator-(const SDL_FPoint & a, const SDL_FPoint & b);

SDL_FPoint &operator-=(SDL_FPoint & a, const SDL_FPoint & b);

SDL_FPoint &operator*=(SDL_FPoint & a, float b);

SDL_FPoint operator*(const SDL_FPoint & a, float b);

SDL_FPoint normalize(const SDL_FPoint & a);

float length(const SDL_FPoint & a);

/**Check if a point is inside a rectangle
 * @param r The rectangle to check
 * @param p The point to check
 * @return true if the point is in the rectangle
 */
bool operator^(const SDL_FRect& r, const SDL_FPoint& p);

/**Get the squared distance of a point
 * @param a The point
 * @return The squared distance from a point to 0,0
 */
float operator*(const SDL_FPoint &a);

/**Check if 2 rectangles overlap
 * @param r The rectangle to check
 * @param r2 The other rectangle to check
 * @return true if the point is in the rectangle
 */
bool operator^(const SDL_FRect& r, const SDL_FRect& r2);

bool squareCircleCollide(const SDL_FPoint & squareCorner, float size, const SDL_FPoint & circleCenter, float radius);
#endif //QND_MATH_HPP
