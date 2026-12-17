#include "idraw.h"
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
