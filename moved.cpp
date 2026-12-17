#include "moved.h"

paint::p_t paint::jump(size_t frame)
{
  const int y[] = {4, 3, 2, 1, 1, 2, 3, 4};
  return {0, y[frame % 8]};
}

paint::p_t paint::beret_jump(size_t frame)
{
  const int y[] = {4, 3, 2, 1, 0, 1, 2, 4};
  return {0, y[frame % 8]};
}

paint::Moved::Moved(const IDraw& shp, p_t (*path)(size_t), size_t frame):
  s(shp),
  d(path(frame))
{}

paint::p_t paint::Moved::begin() const
{
  p_t p = s.begin();
  return {p.x + d.x, p.y + d.y};
}

paint::p_t paint::Moved::next(p_t c) const
{
  p_t p = s.next({c.x - d.x, c.y - d.y});
  return {p.x + d.x, p.y + d.y};
}
