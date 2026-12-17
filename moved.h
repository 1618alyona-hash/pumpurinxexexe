#ifndef MOVED_H
#define MOVED_H
#include "idraw.h"

namespace paint {

  // смещение фигуры как функция от номера кадра
  p_t jump(size_t frame);
  p_t beret_jump(size_t frame);

  // сдвинутая фигура, IDraw не меняется
  struct Moved: IDraw {
    Moved(const IDraw& shp, p_t (*path)(size_t), size_t frame);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    const IDraw& s;
    p_t d;
  };

}
#endif
