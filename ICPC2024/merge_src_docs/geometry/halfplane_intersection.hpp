#include "../geometry/geometry.hpp"

// O(N^2) sol, polygon counterclockwise order
// i.e., left side of vector v1->v2 is the valid half plane
const int maxn = 1e5;
const Real maxd = 1e5;
int n, cnt;
Point p[maxn];

void init() { // order reversed if right side
  cnt = 4;
  p[1] = Point(-maxd, -maxd);
  p[2] = Point(maxd, -maxd);
  p[3] = Point(maxd, maxd);
  p[4] = Point(-maxd, maxd);
}

void cut(Point p1, Point p2) {
  int tcnt = 0;
  static Point tp[maxn];
  p[cnt + 1] = p[1];
  for(int i = 1; i <= cnt; ++i) {
    Real v1 = cross(p2 - p1, p[i] - p1);
    Real v2 = cross(p2 - p1, p[i + 1] - p1);
    if(sgn(v1) >= 0) tp[++tcnt] = p[i]; // <= if right side
    // 交点を持たない時の処理を入れていので注意
    if(sgn(v1) * sgn(v2) < 0) tp[++tcnt] = crossPoint(Line(p1, p2), Line(p[i], p[i + 1]));
  }
  cnt = tcnt;
  for(int i = 1; i <= cnt; ++i) p[i] = tp[i];
}

// O(NlogN) sol, Left is valid half plane. Note that the edge of hull may degenerate to a point.
struct hp_t {
  Point p1, p2;
  Real a;
  hp_t() {}
  hp_t(Point tp1, Point tp2) : p1(tp1), p2(tp2) { Real a = arg(tp2 - tp1); }
  bool operator==(const hp_t &r) const { return sgn(a - r.a) == 0; }
  bool operator<(const hp_t &r) const {
    if(sgn(a - r.a) == 0) return sgn(cross(r.p2 - r.p1, p2 - r.p1)) >= 0;
    else return a < r.a;
  }
} hp[maxn];

void addhp(Point p1, Point p2) { hp[++cnt] = hp_t(p1, p2); }

void init() {
  cnt = 0;
  addhp(Point(-maxd, -maxd), Point(maxd, -maxd));
  addhp(Point(maxd, -maxd), Point(maxd, maxd));
  addhp(Point(maxd, maxd), Point(-maxd, maxd));
  addhp(Point(-maxd, maxd), Point(-maxd, -maxd));
}

bool checkhp(hp_t h1, hp_t h2, hp_t h3) {
  Point p = crossPoint(Line(h1.p1, h1.p2), Line(h2.p1, h2.p2));
  return sgn(cross(p - h3.p1, h3.p2 - h3.p1)) > 0;
}

vector<Point> hp_inter() {
  sort(hp + 1, hp + 1 + cnt);
  cnt = unique(hp + 1, hp + 1 + cnt) - hp - 1;
  deque<hp_t> DQ;
  DQ.push_back(hp[1]);
  DQ.push_back(hp[2]);
  for(int i = 3; i <= cnt; ++i) {
    while(DQ.size() > 1 && checkhp(*-- --DQ.end(), *--DQ.end(), hp[i])) DQ.pop_back();
    while(DQ.size() > 1 && checkhp(*++DQ.begin(), *DQ.begin(), hp[i])) DQ.pop_front();
    DQ.push_back(hp[i]);
  }
  while(DQ.size() > 1 && checkhp(*-- --DQ.end(), *--DQ.end(), DQ.front())) DQ.pop_back();
  while(DQ.size() > 1 && checkhp(*++DQ.begin(), *DQ.begin(), DQ.back())) DQ.pop_front();
  DQ.push_front(DQ.back());
  vector<Point> res;
  while(DQ.size() > 1) {
    hp_t tmp = DQ.front();
    DQ.pop_front();
    res.push_back(crossPoint(Line(tmp.p1, tmp.p2), Line(DQ.front().p1, DQ.front().p2)));
  }
  return res;
}