#include "pt.h"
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
