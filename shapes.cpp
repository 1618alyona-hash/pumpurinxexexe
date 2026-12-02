#include "shapes.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace {
  int sign(int n)
  {
    return (n > 0) - (n < 0);
  }
}

bool paint::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}

bool paint::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

void paint::points(const IDraw& shp, p_t** pts, size_t& sz)
{
  const p_t start = shp.begin();
  p_t cur = start;
  p_t* res = nullptr;
  size_t cap = 0, n = 0;
  try {
    do {
      if (n == cap) {
        size_t new_cap = cap ? cap * 2 : 1;
        p_t* tmp = extend(res, n, new_cap - n);
        delete[] res;
        res = tmp;
        cap = new_cap;
      }
      res[n++] = cur;
      cur = shp.next(cur);
    } while (cur != start);
  } catch (...) {
    delete[] res;
    throw;
  }
  *pts = res;
  sz = n;
}

paint::Pt::Pt(p_t t):
  a{t}
{}

paint::p_t paint::Pt::begin() const
{
  return a;
}

paint::p_t paint::Pt::next(p_t) const
{
  return a;
}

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
