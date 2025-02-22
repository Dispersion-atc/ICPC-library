/*
- `Point p(x, y)` で座標/ベクトルを宣言できる
- `cout << fixed << setprecision(10);` で小数出力の桁数を指定できる
*/
using Real = long double;
using Point = complex<Real>;
using Poly = vector<Point>;
Real eps = 1e-9;

// 符号関数
int sgn(Real a) {
  if(abs(a) < eps) return 0;
  return a > 0 ? 1 : -1;
}
// 同じか判定
bool equal(Point a, Point b) { return abs(a - b) < eps; }

// 整数への丸め
int Round(Real x) { return static_cast<int>(round(x)); }

struct Line {
  // 点 a, b を通る直線
  Point a, b;
  Line() = default;
  Line(Point a, Point b) : a(a), b(b) {}
  Line(Real A, Real B, Real C) {
    // 直線の方程式 Ax + By = C;
    if(equal(A, 0)) a = Point(0, C / B), b = Point(1, C / B);
    else a = Point(C / A, 0), b = Point((C - B) / A, 1);
  }
};

using Segment = Line;

struct Circle {
  Point c; // 中心
  Real r;  // 半径
  Circle() = default;
  Circle(Point c, Real r) : c(c), r(r) {}
};

Real norm(Point p) { return pow(p.real(), 2) + pow(p.imag(), 2); }
// 単位ベクトル
Point unitVector(Point p) { return p / abs(p); }
// 内積(dot product): a・b=|a||b|cosΘ
Real dot(Point a, Point b) { return a.real() * b.real() + a.imag() * b.imag(); }
// 外積(cross product): a×b=|a||b|sinΘ
Real cross(Point a, Point b) {
  return a.real() * b.imag() - a.imag() * b.real();
}
// 点 p を反時計回りに theta(rad) 回転
Point rotate(Point p, Real theta) {
  Real x = cos(theta) * p.real() - sin(theta) * p.imag();
  Real y = sin(theta) * p.real() + cos(theta) * p.imag();
  return {x, y};
}

// 射影(projection): 直線 L に点 p から引いた垂線の足を求める
Point projection(Line L, Point p) {
  Real t = dot(p - L.a, L.a - L.b) / norm(L.a - L.b);
  return L.a + (L.a - L.b) * t;
}

// 反射(reflection): 直線 L を対称軸として点 p と線対称の位置にある点を求める
Point reflection(Line L, Point p) { return p + (projection(L, p) - p) * 2.0; }

int ccw(Point a, Point b, Point c) {
  // a,b,c が反時計回り : 1
  // a,b,c が時計回り : -1
  // c,a,b がこの順で同一直線上 : 2
  // a,b,c がこの順で同一直線上 : -2
  // b,c,a がこの順で同一直線上 : 0
  Point p = b - a;
  Point q = c - a;

  if(cross(p, q) > eps) return 1;
  if(cross(p, q) < -eps) return -1;
  if(dot(p, q) < 0) return 2;
  if(norm(p) < norm(q)) return -2;
  return 0;
}

// 2 直線の直交判定
bool isOrthiogonal(Line L1, Line L2) {
  return equal(dot(L1.b - L1.a, L2.b - L2.a), 0);
}
// 2 直線の平行判定
bool isParallel(Line L1, Line L2) {
  return equal(cross(L1.b - L1.a, L2.b - L2.a), 0);
}
// 線分の交差判定
bool isIntersect(Segment s, Segment t) {
  rep(i, 2) {
    if(ccw(s.a, s.b, t.a) * ccw(s.a, s.b, t.b) > 0) return false;
    swap(s, t);
  }
  return true;
}

// 2 直線の交点
Point crossPoint(Line s, Line t) {
  Real d1 = cross(s.b - s.a, t.b - t.a);
  Real d2 = cross(s.b - s.a, s.b - t.a);
  if(equal(abs(d1), 0.0) && equal(abs(d2), 0.0)) return t.a;
  return t.a + (t.b - t.a) * (d2 / d1);
}

// 直線 L と点 p の距離
Real distLinePoint(Line L, Point p) {
  return abs(cross(L.b - L.a, p - L.a)) / abs(L.b - L.a);
}
// 線分 L と点 p の距離
Real distSegPoint(Segment L, Point p) {
  if(dot(L.b - L.a, p - L.a) < eps) return abs(p - L.a);
  if(dot(L.a - L.b, p - L.b) < eps) return abs(p - L.b);
  return abs(cross(L.b - L.a, p - L.a)) / abs(L.b - L.a);
}
// 線分同士の距離
Real distSegSeg(Segment s, Segment t) {
  if(isIntersect(s, t)) return 0;
  Real d = distSegPoint(s, t.a);
  d = min(d, distSegPoint(s, t.b));
  d = min(d, distSegPoint(t, s.a));
  d = min(d, distSegPoint(t, s.b));
  return d;
}

// 多角形の面積
Real PolyArea(Poly p) {
  int n = p.size();
  Real res = 0;
  rep(i, n) { res += cross(p[i], p[(i + 1) % n]); }
  return res / 2;
}

// 凸判定
bool isConvex(Poly p) {
  int n = p.size();
  rep(i, n) {
    if(ccw(p[i], p[(i + 1) % n], p[(i + 2) % n]) == -1) return false;
  }
  return true;
}

// 凸包
Poly ConvexHull(Poly p) {
  int n = p.size();
  if(n <= 2) return p;
  sort(all(p), [&](Point a, Point b) {
    return !equal(real(a), real(b)) ? real(a) < real(b) : imag(a) < imag(b);
  });
  int sz = 0;
  Poly CH(2 * n);
  rep(i, n) {
    // 同一直線上の3点を含める -> (<-eps), 含めない -> (<eps)
    while(sz > 1 && cross(CH[sz - 1] - CH[sz - 2], p[i] - CH[sz - 1]) < -eps)
      sz--;
    CH[sz] = p[i];
    sz++;
  }
  int t = sz;
  for(int i = n - 2; i >= 0; i--) {
    while(sz > t && cross(CH[sz - 1] - CH[sz - 2], p[i] - CH[sz - 1]) < -eps)
      sz--;
    CH[sz] = p[i];
    sz++;
  }
  CH.resize(sz - 1);
  return CH;
}

// 多角形 g に点 p が含まれるか? 含む:2, 辺上:1, 含まない:0
int isContain(Poly g, Point p) {
  int IN = 0;
  int n = g.size();
  rep(i, n) {
    Point a = g[i] - p;
    Point b = g[(i + 1) % n] - p;
    if(a.imag() > b.imag()) swap(a, b);
    if(imag(a) < eps && eps < imag(b) && cross(a, b) < -eps) IN ^= 1;
    if(equal(cross(a, b), 0) && dot(a, b) < eps) return 1;
  }
  return 2 * IN;
}

// 凸多角形の直径(最遠頂点対間距離)
Real ConvexDiametar(Poly p) {
  int n = p.size();
  int i0 = 0, j0 = 0;
  rep2(i, 1, n) {
    if(imag(p[i]) > imag(p[i0])) i0 = i;
    if(imag(p[i]) < imag(p[j0])) j0 = i;
  }
  Real mx = abs(p[i0] - p[j0]);
  int i = i0, j = j0;
  while(i != j0 || j != i0) {
    if(cross(p[(i + 1) % n] - p[i], p[(j + 1) % n] - p[j]) >= 0)
      j = (j + 1) % n;
    else i = (i + 1) % n;
    mx = max(mx, abs(p[i] - p[j]));
  }
  return mx;
}

// 凸多角形の切断: 直線 L.a -> L.b で切断して，その左側の凸多角形を返す
Poly ConvexCut(Poly p, Line L) {
  Poly res;
  int n = p.size();
  rep(i, n) {
    Point now = p[i], nxt = p[(i + 1) % n];
    if(ccw(L.a, L.b, now) != -1) res.push_back(now);
    if(ccw(L.a, L.b, now) * ccw(L.a, L.b, nxt) < 0)
      res.push_back(crossPoint(Line(now, nxt), L));
  }
  return res;
}

int IsIntersectCircle(Circle c1, Circle c2) {
  Real d = abs(c1.c - c2.c);
  if(d > c1.r + c2.r + eps) return 4;      // 2 円が離れている
  if(equal(d, c1.r + c2.r)) return 3;      // 外接
  if(equal(d, abs(c1.r - c2.r))) return 1; // 内接
  if(d < abs(c1.r - c2.r) - eps) return 0; // 内包
  return 2;                                // 2 交点を持つ
}

// 三角形の内接円
Circle InscribedCircle(Point a, Point b, Point c) {
  Real A = abs(b - c), B = abs(c - a), C = abs(b - a);
  Point p(A * real(a) + B * real(b) + C * real(c),
          A * imag(a) + B * imag(b) + C * imag(c));
  p /= (A + B + C);
  Real r = distLinePoint(Line(a, b), p);
  return Circle(p, r);
}

// 三角形の外接円
Circle CircumscribedCircle(Point a, Point b, Point c) {
  Point p = (a - b) * norm(c) + (b - c) * norm(a) + (c - a) * norm(b);
  p /= (a - b) * conj(c) + (b - c) * conj(a) + (c - a) * conj(b);
  Real r = abs(p - a);
  return Circle(p, r);
}

// 円 C と直線Lの交点
vector<Point> CrossPointCircleLine(Circle C, Line L) {
  Real d = distLinePoint(L, C.c);
  if(d > C.r + eps) return {};
  Point h = projection(L, C.c);
  if(abs(d - C.r) < eps) return {h};
  Point e = unitVector(L.b - L.a);
  Real ph = sqrt(C.r * C.r - d * d);
  return {h - e * ph, h + e * ph};
}

// 2 円の交点
vector<Point> CrossPointCircles(Circle c1, Circle c2) {
  int t = IsIntersectCircle(c1, c2);
  Real d = abs(c1.c - c2.c);
  if(t == 4 || t == 0) return {};
  if(t == 3) return {c1.c + (c2.c - c1.c) * (c1.r / (c1.r + c2.r))};
  if(t == 1) {
    if(c2.r < c1.r - eps) return {c1.c + (c2.c - c1.c) * (c1.r / d)};
    else return {c2.c + (c1.c - c2.c) * (c2.r / d)};
  }
  Real rc1 = (c1.r * c1.r + d * d - c2.r * c2.r) / (2 * d);
  Real rs1 = sqrt(c1.r * c1.r - rc1 * rc1);
  if(c1.r - abs(rc1) < eps) rs1 = 0;
  Point e12 = unitVector(c2.c - c1.c);
  return {c1.c + rc1 * e12 + rs1 * e12 * Point(0, 1),
          c1.c + rc1 * e12 + rs1 * e12 * Point(0, -1)};
}

// 点 p を通る円 c の接線
vector<Point> tangentToCircle(Point p, Circle c) {
  return CrossPointCircles(c, Circle(p, sqrt(norm(c.c - p) - c.r * c.r)));
}

Real intersection_area(Circle c1, Circle c2) {
  Real d = abs(c1.c - c2.c);
  if(d > c1.r + c2.r - eps) return 0;
  if(abs(c1.r - c2.r) >= d - eps) return pow(min(c1.r, c2.r), 2) * M_PI;
  Real rd = c1.r * c1.r - c2.r * c2.r;
  long double cos1 = (d * d + rd) / (2 * d * c1.r);
  long double cos2 = (d * d - rd) / (2 * d * c2.r);
  Real ans1 = c1.r * c1.r * (acosl(cos1) - cos1 * sqrtl(1 - cos1 * cos1));
  Real ans2 = c2.r * c2.r * (acosl(cos2) - cos2 * sqrtl(1 - cos2 * cos2));
  return ans1 + ans2;
}

bool in_circle(Circle c, Point p) { return abs(c.c - p) < c.r + eps; }

Circle c2(Point a, Point b) {
  return Circle((a + b) / (Real)2.0, abs(a - b) / (Real)2.0);
}

// 最小包含円
Circle smallest_enclosing_disc(vector<Point> p) {
  if(p.size() == 1) { return {p[0], 0}; }
  mt19937 rng(2024);
  int sz = p.size();
  shuffle(p.begin(), p.end(), rng);
  Circle c = c2(p[0], p[1]);
  rep2(i, 2, sz) {
    if(!in_circle(c, p[i])) {
      c = c2(p[0], p[i]);
      rep2(j, 1, i) {
        if(!in_circle(c, p[j])) {
          c = c2(p[i], p[j]);
          rep(k, j) {
            if(!in_circle(c, p[k])) {
              c = CircumscribedCircle(p[i], p[j], p[k]);
            }
          }
        }
      }
    }
  }
  return c;
}