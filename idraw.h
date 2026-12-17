#ifndef IDRAW_H
#define IDRAW_H

#include <cstddef>
#include <vector>

namespace paint {

  struct p_t {
    int x, y;
  };

  bool operator==(p_t a, p_t b);
  bool operator!=(p_t a, p_t b);

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  template< class T >
  T* extend(const T* a, size_t sz, size_t d)
  {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete[] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz);


}

#endif
