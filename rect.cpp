#include "rect.h"
#include <algorithm>
#include <stdexcept>
paint::Rect::Rect(p_t a, p_t b):
  lt{std::min(a.x, b.x), std::min(a.y, b.y)},
  rb{std::max(a.x, b.x), std::max(a.y, b.y)}
{
  if (lt.x == rb.x || lt.y == rb.y) {
    throw std::invalid_argument("rectangle must be at least 2x2");
  }
}

paint::p_t paint::Rect::begin() const
{
  return lt;
}

// Обход по часовой стрелке: верх -> право -> низ -> лево
paint::p_t paint::Rect::next(p_t c) const
{
  if (c.y == lt.y && c.x < rb.x) {
    return {c.x + 1, c.y};
  }
  if (c.x == rb.x && c.y < rb.y) {
    return {c.x, c.y + 1};
  }
  if (c.y == rb.y && c.x > lt.x) {
    return {c.x - 1, c.y};
  }
  return {c.x, c.y - 1};
}
