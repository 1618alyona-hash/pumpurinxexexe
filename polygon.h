#ifndef POLYGON_H
#define POLYGON_H
#include <vector>
#include "idraw.h"
namespace paint {
  struct Polygon: IDraw {
    explicit Polygon(const std::vector< p_t >& vertices);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    std::vector< p_t > v;
  };
}
#endif
