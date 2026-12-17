#ifndef RECT_H
#define RECT_H
#include <vector>
#include "idraw.h"
namespace paint {
  struct Rect: IDraw {
    Rect(p_t a, p_t b);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    p_t lt, rb;
  };
}
#endif
