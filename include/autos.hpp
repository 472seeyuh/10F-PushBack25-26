#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "testing/Primitives.hpp"
#include "ports.h"
#include "pros/rtos.hpp"
#include <atomic>
#include <memory>
#include <algorithm>
// #include "testing/CubicBezier.hpp"
// #include "testing/Pose.hpp"

// extern lemlib::PID lateralPID;
// extern lemlib::PID angularPID;
// extern void follow(CubicBezier curve, bool forwards, float timeout);
static inline std::vector<QuinticHermiteSpline> buildSplines(const std::vector<Knot2>& knots) {
    if (knots.size() < 2) throw std::runtime_error("need at least 2 knots");
    std::vector<QuinticHermiteSpline> splines;
    splines.reserve(knots.size() - 1);
    for (size_t i = 0; i + 1 < knots.size(); ++i) {
        splines.emplace_back(knots[i], knots[i + 1]);
    }
    return splines;
}

static inline Line orthogonalLineAtEnd(const QuinticHermiteSpline& s) {
    const Point2 endPoint = s.getPointAt(1.0f);
    Vector2 endVec = s.getFirstDerivativeAt(1.0f).getUnitVector();// * (forwards ? 1.0f : -1.0f);
    Vector2 ortho(-endVec.y, endVec.x);
    return Line(endPoint, ortho);
}

static inline float endAngleDeg(const QuinticHermiteSpline& s) {
    Vector2 endVec = s.getFirstDerivativeAt(1.0f).getUnitVector();//* (forwards ? 1.0f : -1.0f);
    return endVec.getAngle() * 180.0f / M_PI;
}

inline pros::Mutex followMutex;
inline volatile bool followRunning = false;
inline pros::Task* followTask = nullptr; // optional, if you want to track it
inline const float HALF_PI = static_cast<float>(M_PI_2);
extern void follow(const QuinticHermiteSpline& spline, int timeout, Params params = {});
extern void followPath(const std::vector<Knot2>& knots, int timeout, Params params = {});

// extern void follow(const QuinticHermiteSpline& spline, int timeout, Params params = {}, bool async = true);

// static inline bool atRest(const std::vector<double>& velocities, const Params& params) {
//     for (double v : velocities) {
//         if (std::fabs(v) > params.velocityExitRange) return false;
//     }
//     return true;
// };
static inline float clamp01(float v) {
    return std::max(0.0f, std::min(1.0f, v));
}

static inline float advanceByArc(const QuinticHermiteSpline& s, float t, float lookaheadInches) {
    float lo = t, hi = 1.0f;
    for (int i = 0; i < 12; i++) {
        float mid = 0.5f * (lo + hi);
        float L = s.getArcLengthBetween(t, mid);
        if (L < lookaheadInches) lo = mid;
        else hi = mid;
    }
    return 0.5f * (lo + hi);
}

static inline float getWrappedAngle(float deg) {
    deg = std::fmod(deg, 360.0f);
    if (deg < 0) deg += 360.0f;
    return deg;
}
static inline float getAngleError(float targetDeg, float currentDeg) {
    targetDeg = getWrappedAngle(targetDeg);
    currentDeg = getWrappedAngle(currentDeg);
    float diff = targetDeg - currentDeg;
    diff = std::fmod(diff + 180.0f, 360.0f);
    if (diff < 0) diff += 360.0f;
    return diff - 180.0f;
}
static inline int getSignOf(float x) { return (x > 0) - (x < 0); }
// static bool findLookaheadIntersection(
//     const QuinticHermiteSpline& spline,
//     const Point2& center,
//     float tStart,
//     float R,
//     Point2& outPoint
// ) {
//     // March forward in parameter space to bracket a sign change of f(t)=||p(t)-c||-R
//     // Then bisection refine.
//     constexpr int MARCH_STEPS = 80;     // increase if needed for very curvy / long splines
//     constexpr int BISECT_ITERS = 18;

//     tStart = clamp01(tStart);

//     // If we're basically at the end, nothing to do
//     if (tStart >= 1.0f) {
//         outPoint = spline.getPointAt(1.0f);
//         return true;
//     }

//     float t0 = tStart;
//     Point2 p0 = spline.getPointAt(t0);
//     float f0 = p0.getDistanceTo(center) - R;

//     // March towards 1.0; look for first segment where f changes sign (or hits ~0)
//     float lastT = t0;
//     float lastF = f0;

//     for (int i = 1; i <= MARCH_STEPS; ++i) {
//         float u = (float)i / (float)MARCH_STEPS;
//         float t1 = tStart + (1.0f - tStart) * u;
//         Point2 p1 = spline.getPointAt(t1);
//         float f1 = p1.getDistanceTo(center) - R;

//         // Hit (or very close)
//         if (std::fabs(f1) < 1e-4f) {
//             outPoint = p1;
//             return true;
//         }

//         // Bracketed a root
//         if ((lastF > 0.0f && f1 < 0.0f) || (lastF < 0.0f && f1 > 0.0f)) {
//             float a = lastT, b = t1;
//             float fa = lastF, fb = f1;

//             // Bisection refine
//             for (int it = 0; it < BISECT_ITERS; ++it) {
//                 float m = 0.5f * (a + b);
//                 Point2 pm = spline.getPointAt(m);
//                 float fm = pm.getDistanceTo(center) - R;

//                 if (std::fabs(fm) < 1e-5f) {
//                     a = b = m;
//                     break;
//                 }

//                 // Keep the sub-interval that still brackets a sign change
//                 if ((fa > 0.0f && fm < 0.0f) || (fa < 0.0f && fm > 0.0f)) {
//                     b = m; fb = fm;
//                 } else {
//                     a = m; fa = fm;
//                 }
//             }

//             float tHit = 0.5f * (a + b);
//             outPoint = spline.getPointAt(tHit);
//             return true; // first intersection ahead
//         }

//         lastT = t1;
//         lastF = f1;
//     }

//     return false; // no intersection
// }

// // motion state
// static std::atomic<bool> followRunning{false};
// static std::atomic<bool> followCancel{false};

// static pros::Task* followTask = nullptr;

// struct FollowJob {
//     QuinticHermiteSpline spline;
//     int timeout;
//     Params params;
// };

// static std::unique_ptr<FollowJob> followJob;


void right_elims();
void solo_awp_push();
void testing();
void left_elims();

void solo_awp();
void blue_right();
void blue_left();
void move_forward();
void solo_awp2();
void skills();
void left_auto();
void right_auto();

void red_right();
void red_left();
void blue_solo_awp();
void red_solo_awp();
void skills_auto();
void new_solo_awp();

void anti_jam();
void color_sort_red();
void color_sort_blue();
void double_park_macro();

void tester();
void four_right();
void eight_right();
void eight_left();
void five_three_left();
void five_three_right();


struct Interval {
  float a, b;
  float ka, km, kb;
  float score;     // prioritize splitting this interval
  float maxabs;    // best known |k| in this interval (from samples)
};

static inline float absf(float x){ return x < 0 ? -x : x; }

static inline float maxAbsCurvatureAhead(const QuinticHermiteSpline& s, float t0, float t1, int budgetEvals) {
  auto K = [&](float t){
    float k = s.getCurvatureAt(t);
    if (!std::isfinite(k)) return 0.0f;
    return k;
  };

  // initial interval
  Interval root;
  root.a = t0; root.b = t1;
  float m = 0.5f*(t0+t1);
  root.ka = K(root.a);
  root.km = K(m);
  root.kb = K(root.b);
  root.maxabs = std::max({absf(root.ka), absf(root.km), absf(root.kb)});
  // score = “curvature magnitude + nonlinearity”
  root.score = root.maxabs + 0.5f*absf(root.ka - 2*root.km + root.kb);

  std::vector<Interval> heap;
  heap.push_back(root);

  int evalsUsed = 3;

  auto pushInterval = [&](float a, float b, float ka, float km, float kb){
    Interval in;
    in.a=a; in.b=b; in.ka=ka; in.km=km; in.kb=kb;
    in.maxabs = std::max({absf(ka), absf(km), absf(kb)});
    in.score = in.maxabs + 0.5f*absf(ka - 2*km + kb);
    heap.push_back(in);
  };

  auto popBest = [&](){
    int best = 0;
    for (int i=1;i<(int)heap.size();++i)
      if (heap[i].score > heap[best].score) best = i;
    Interval out = heap[best];
    heap[best] = heap.back();
    heap.pop_back();
    return out;
  };

  float bestMax = root.maxabs;

  while (evalsUsed + 2 <= budgetEvals && !heap.empty()) {
    Interval in = popBest();
    float a=in.a, b=in.b;
    float m=0.5f*(a+b);
    float lm=0.5f*(a+m);
    float rm=0.5f*(m+b);

    // reuse existing samples: endpoints and midpoint
    float ka=in.ka, km=in.km, kb=in.kb;

    // only 2 new curvature evals for quarter points
    float klm = K(lm);
    float krm = K(rm);
    evalsUsed += 2;

    // left interval [a,m] has samples (ka, klm, km)
    pushInterval(a, m, ka, klm, km);
    // right interval [m,b] has samples (km, krm, kb)
    pushInterval(m, b, km, krm, kb);

    bestMax = std::max(bestMax, std::max(absf(klm), absf(krm)));
  }

  return bestMax;
}
