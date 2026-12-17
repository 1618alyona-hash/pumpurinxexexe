#include "polygon.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
namespace {
  int sign(int n)
  {
    return (n > 0) - (n < 0);
  }
}
paint::Polygon::Polygon(const std::vector< p_t >& vertices):
  v(vertices)
{
  if (v.size() < 3) {
    throw std::invalid_argument("polygon needs at least 3 vertices");
  }
  for (size_t i = 0; i < v.size(); ++i) {
    p_t a = v[i];
    p_t b = v[(i + 1) % v.size()];
    int dx = std::abs(b.x - a.x);
    int dy = std::abs(b.y - a.y);
    if (a == b || !(dx == 0 || dy == 0 || dx == dy)) {
      throw std::invalid_argument("bad polygon side");
    }
  }
}

paint::p_t paint::Polygon::begin() const
{
  return v[0];
}

paint::p_t paint::Polygon::next(p_t c) const
{
  for (size_t i = 0; i < v.size(); ++i) {
    p_t a = v[i];
    p_t b = v[(i + 1) % v.size()];
    int dx = sign(b.x - a.x);
    int dy = sign(b.y - a.y);
    int len = std::max(std::abs(b.x - a.x), std::abs(b.y - a.y));
    int t = dx != 0 ? (c.x - a.x) * dx : (c.y - a.y) * dy;
    // точка лежит на стороне [a, b) -- вершина b относится уже к следующей стороне
    if (t >= 0 && t < len && c.x == a.x + t * dx && c.y == a.y + t * dy) {
      return {c.x + dx, c.y + dy};
    }
  }
  throw std::logic_error("point is not on polygon");
}
