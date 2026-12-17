#ifndef PT_H
#define PT_H
#include <vector>
#include "idraw.h"
namespace paint {
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
    p_t a;
  };
}
#endif
