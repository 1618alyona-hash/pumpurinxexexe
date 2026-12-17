#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

#include "shapes.h"
#include "moved.h"
#include <chrono>
#include <thread>

using paint::p_t;

namespace {

  struct Canvas {
    Canvas(int w, int h):
      w(w),
      h(h),
      cells(static_cast< size_t >(w) * h, 0)
    {}

    bool inside(p_t p) const
    {
      return p.x >= 0 && p.y >= 0 && p.x < w && p.y < h;
    }

    int& at(p_t p)
    {
      return cells[static_cast< size_t >(p.y) * w + p.x];
    }

    void draw(const paint::IDraw& shp, int color)
    {
      p_t* pts = nullptr;
      size_t sz = 0;
      paint::points(shp, &pts, sz);
      for (size_t i = 0; i < sz; ++i) {
        if (inside(pts[i])) {
          at(pts[i]) = color;
        }
      }
      delete[] pts;
    }

    void fill(p_t seed, int color)
    {
      int target = at(seed);
      if (target == color) {
        return;
      }
      std::queue< p_t > q;
      at(seed) = color;
      q.push(seed);
      const p_t d[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
      while (!q.empty()) {
        p_t c = q.front();
        q.pop();
        for (const p_t& s: d) {
          p_t n{c.x + s.x, c.y + s.y};
          if (inside(n) && at(n) == target) {
            at(n) = color;
            q.push(n);
          }
        }
      }
    }

    void print()
    {
      // цвета
      const int rgb[][3] = {
        {0, 0, 0},        // 0: ничего
        {40, 25, 30},     // 1: черни
        {255, 255, 175},  // 2: жёлтый
        {120, 70, 45},    // 3: беретик
        {255, 150, 165},  // 4: румяшки
        {255, 255, 255}   // 5: блик
      };
      for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
          int c = at({x, y});
          if (c == 0) {
            std::cout << "  ";
          } else {
            std::cout << "\033[48;2;" << rgb[c][0] << ';' << rgb[c][1] << ';' << rgb[c][2] << "m  \033[0m";
          }
        }
        std::cout << '\n';
      }
    }

    int w, h;
    std::vector< int > cells;
  };

  void tests()
  {
    using namespace paint;

    assert((p_t{1, 2} == p_t{1, 2}));
    assert((p_t{1, 2} != p_t{2, 1}));

    IDraw* shp = new Pt(p_t{1, 2});
    p_t* dots = nullptr;
    size_t sz = 0;
    try {
      points(*shp, &dots, sz);
    } catch (...) {
      delete shp;
      throw;
    }
    assert(sz == 1 && "bad points extraction");
    assert(dots[0] == (p_t{1, 2}) && "bad point inside");
    delete[] dots;
    delete shp;

    Rect r(p_t{0, 0}, p_t{2, 2});
    points(r, &dots, sz);
    assert(sz == 8);
    delete[] dots;
  }

}

int main()
{
  using namespace paint;

  const int BLACK = 1, YELLOW = 2, BROWN = 3, PINK = 4, WHITE = 5;

  try {
    tests();

    std::cout << "\033[2J";
    for (size_t t = 0; t < 80; ++t) {
    Canvas c(26, 34);
    auto B = [t](const IDraw& s) { return Moved(s, jump, t); };
    auto H = [t](const IDraw& s) { return Moved(s, beret_jump, t); };

    // Контур
    Polygon body({{8, 5}, {17, 5}, {17, 6}, {20, 6}, {20, 7}, {22, 7}, {22, 8}, {23, 8}, {23, 9}, {24, 9},
                  {24, 10}, {25, 10}, {25, 13}, {24, 13}, {24, 14}, {23, 14}, {23, 15}, {20, 15}, {20, 25},
                  {19, 25}, {19, 26}, {18, 26}, {18, 27}, {7, 27}, {7, 26}, {6, 26}, {6, 25}, {5, 25},
                  {5, 15}, {2, 15}, {2, 14}, {1, 14}, {1, 13}, {0, 13}, {0, 10}, {1, 10}, {1, 9}, {2, 9},
                  {2, 8}, {3, 8}, {3, 7}, {5, 7}, {5, 6}, {8, 6}});
    Polygon beret({{10, 2}, {15, 2}, {15, 3}, {17, 3}, {17, 4}, {18, 4}, {18, 5},
                   {7, 5}, {7, 4}, {8, 4}, {8, 3}, {10, 3}});
    Rect left_arm({2, 19}, {5, 21});
    Rect right_arm({20, 19}, {23, 21});
    Rect left_foot({7, 27}, {11, 29});
    Rect right_foot({14, 27}, {18, 29});

    c.draw(B(body), BLACK);
    c.draw(H(beret), BLACK);
    c.draw(B(left_arm), BLACK);
    c.draw(B(right_arm), BLACK);
    c.draw(B(left_foot), BLACK);
    c.draw(B(right_foot), BLACK);
    c.draw(H(Pt({12, 1})), BLACK);               // хвостик берета
    c.draw(H(Pt({13, 0})), BLACK);

    // ушки
    for (int y = 7; y <= 15; ++y) {
      c.draw(B(Pt({5, y})), BLACK);
      c.draw(B(Pt({20, y})), BLACK);
    }

    // Заливка
    c.fill(B(Pt({12, 10})).begin(), YELLOW);
    c.fill(H(Pt({13, 3})).begin(), BROWN);
    c.fill(B(Pt({2, 11})).begin(), YELLOW);     // ушки
    c.fill(B(Pt({23, 11})).begin(), YELLOW);
    c.fill(B(Pt({3, 20})).begin(), YELLOW);     // ручки
    c.fill(B(Pt({22, 20})).begin(), YELLOW);
    c.fill(B(Pt({9, 28})).begin(), YELLOW);     // лапки
    c.fill(B(Pt({16, 28})).begin(), YELLOW);

    // мордашка
    c.draw(B(Rect({7, 10}, {8, 11})), BLACK);
    c.draw(B(Rect({17, 10}, {18, 11})), BLACK);
    c.draw(B(Pt({7, 10})), WHITE);
    c.draw(B(Pt({17, 10})), WHITE);
    c.draw(B(Rect({6, 12}, {7, 13})), PINK);
    c.draw(B(Rect({18, 12}, {19, 13})), PINK);
    c.draw(B(Pt({10, 12})), BLACK);
    c.draw(B(Pt({11, 13})), BLACK);
    c.draw(B(Pt({12, 12})), BLACK);
    c.draw(B(Pt({13, 12})), BLACK);
    c.draw(B(Pt({14, 13})), BLACK);
    c.draw(B(Pt({15, 12})), BLACK);

    std::cout << "\033[H";
    c.print();
    std::cout.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(120));
    }
  } catch (const std::exception& e) {
    std::cerr << "Ошибка: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
