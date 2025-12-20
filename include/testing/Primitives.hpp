#pragma once

#include <cmath>
#include <stdexcept>
#include <vector>

struct Params {
    bool forwards = true;
    float maxPower = 127;
    float minPower = 0;
    float exitDistance = 1;
    float crossTrackGain = 6;
    float kEpsilon = 1e-6;
};

// ==================== Vector2 ==================== //

class Vector2 {
public:
    float x, y;

    Vector2() : x(0.0f), y(0.0f) {}
    Vector2(float x, float y) : x(x), y(y) {}

    float getDistanceTo(const Vector2& v) const {
        float dx = x - v.x;
        float dy = y - v.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    float getDotProductOf(const Vector2& v) const {
        return x * v.x + y * v.y;
    }

    float getCrossProductOf(const Vector2& v) const {
        return x * v.y - y * v.x;
    }

    float getMagnitude() const {
        return std::sqrt(x * x + y * y);
    }

    Vector2 operator*(float scalar) const {
        return { x * scalar, y * scalar };
    }

    Vector2 operator/(float scalar) const {
        return { x / scalar, y / scalar };
    }

    Vector2 operator+(const Vector2& v) const {
        return { x + v.x, y + v.y };
    }

    Vector2 operator-(const Vector2& v) const {
        return { x - v.x, y - v.y };
    }
};

// ==================== Point2 ==================== //

class Point2 {
public:
    float x, y;

    Point2() : x(0.0f), y(0.0f) {}
    Point2(float x, float y) : x(x), y(y) {}

    float getDistanceTo(const Point2& p) const {
        float dx = x - p.x;
        float dy = y - p.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    float getAngleTo(const Point2& p) const {
        float dx = p.x - x;
        float dy = p.y - y;
        return std::atan2(dy, dx);
    }

    Point2 getReflectedAcross(const Point2& center) const {
        return Point2(2.0f * center.x - x, 2.0f * center.y - y);
    }

    // Point + Vector -> Point
    Point2 operator+(const Vector2& v) const {
        return { x + v.x, y + v.y };
    }

    // Point - Vector -> Point
    Point2 operator-(const Vector2& v) const {
        return { x - v.x, y - v.y };
    }

    // Point - Point -> Vector
    Vector2 operator-(const Point2& p) const {
        return { x - p.x, y - p.y };
    }
};

// ==================== Line ==================== //

class Line {
public:
    // Parametric infinite line: P(t) = p + t * d
    Point2  p;   // point on the line
    Vector2 d;   // direction (non-zero)

    // Point + Direction
    Line(const Point2& point, const Vector2& direction)
        : p(point), d(direction) {}

    // Two points
    Line(const Point2& p1, const Point2& p2)
        : p(p1), d(p2 - p1) {}

    Point2 getPointAt(float t) const {
        return p + d * t;
    }

    Point2 getIntersectionWith(const Line& other) const {
        Vector2 r = other.p - p;
        float denom = d.getCrossProductOf(other.d);

        // if (std::fabs(denom) < 1e-6f) {
        //     throw std::runtime_error("Lines are parallel or coincident");
        // }

        float t = r.getCrossProductOf(other.d) / denom;
        return getPointAt(t);
    }

    Point2 getClosestPointTo(const Point2& q) const {
        float dd = std::pow(d.getMagnitude(), 2);
        float t = (q - p).getDotProductOf(d) / dd;
        return getPointAt(t);
    }

    Line withRotation(float theta, const Point2& pivot) const {
        float c = std::cos(theta);
        float s = std::sin(theta);

        // Rotate direction vector
        Vector2 dRot(
            d.x * c - d.y * s,
            d.x * s + d.y * c
        );

        // Rotate anchor point about pivot
        Vector2 fromPivot = p - pivot;   // Vector from pivot to p
        Vector2 fromPivotRot(
            fromPivot.x * c - fromPivot.y * s,
            fromPivot.x * s + fromPivot.y * c
        );
        Point2 pRot = pivot + fromPivotRot;

        return Line(pRot, dRot);
    }
};

// ==================== QuinticHermiteSpline ==================== //

class QuinticHermiteSpline {
public:
    // Endpoint positions
    Point2 p0, p1;

    // Tangent vectors (real vectors, not endpoints)
    Vector2 v0, v1;

    // v0Endpoint = P0 + v0, v1Endpoint = P1 + v1
    QuinticHermiteSpline(const Point2& p0, const Point2& v0Endpoint, const Point2& p1, const Point2& v1Endpoint) {
        this->p0 = p0;
        this->p1 = p1;
        this->v0 = v0Endpoint - p0; // Point - Point -> Vector
        this->v1 = v1Endpoint - p1; // Point - Point -> Vector
    }

    // Evaluate position on the spline at parameter t in [0, 1]
    Point2 getPointAt(float t) const {
        float t2 = t*t, t3 = t2*t, t4 = t3*t, t5 = t4*t;

        float h00 = -6*t5 + 15*t4 - 10*t3 + 1;
        float h01 =  6*t5 - 15*t4 + 10*t3;
        float h10 = -3*t5 +  8*t4 -  6*t3 + t;
        float h11 = -3*t5 +  7*t4 -  4*t3;

        float x = h00*p0.x + h01*p1.x + h10*v0.x + h11*v1.x;
        float y = h00*p0.y + h01*p1.y + h10*v0.y + h11*v1.y;

        return Point2(x, y);
    }

    // First derivative (velocity)
    Vector2 getFirstDerivativeAt(float t) const {
        float t2 = t*t, t3 = t2*t, t4 = t3*t;

        float h00d = -30*t4 + 60*t3 - 30*t2;
        float h01d =  30*t4 - 60*t3 + 30*t2;
        float h10d = -15*t4 + 32*t3 - 18*t2 + 1;
        float h11d = -15*t4 + 28*t3 - 12*t2;

        float x = h00d*p0.x + h01d*p1.x + h10d*v0.x + h11d*v1.x;
        float y = h00d*p0.y + h01d*p1.y + h10d*v0.y + h11d*v1.y;

        return Vector2(x, y);
    }

    // Second derivative (acceleration)
    Vector2 getSecondDerivativeAt(float t) const {
        float t2 = t*t, t3 = t2*t;

        float h00dd = -120*t3 + 180*t2 - 60*t;
        float h01dd =  120*t3 - 180*t2 + 60*t;
        float h10dd =  -60*t3 +  96*t2 - 36*t;
        float h11dd =  -60*t3 +  84*t2 - 24*t;

        float x = h00dd*p0.x + h01dd*p1.x + h10dd*v0.x + h11dd*v1.x;
        float y = h00dd*p0.y + h01dd*p1.y + h10dd*v0.y + h11dd*v1.y;

        return Vector2(x, y);
    }

    // Returns the parameter t in [0,1] of the closest point on the spline to q.
    float getClosestParameterTo(const Point2& q, int samples = 50, int newtonIters = 8) const
    {
        // --- 1) Coarse sampling ---
        float bestT = 0.0f;
        float bestDist2 = std::numeric_limits<float>::infinity();

        for (int i = 0; i <= samples; ++i) {
            float t = static_cast<float>(i) / samples;
            Point2 p = getPointAt(t);

            float dx = p.x - q.x;
            float dy = p.y - q.y;
            float dist2 = dx*dx + dy*dy;

            if (dist2 < bestDist2) {
                bestDist2 = dist2;
                bestT = t;
            }
        }

        // --- 2) Newton refinement on g(t) = ||C(t)-q||^2 ---
        float t = bestT;
        for (int iter = 0; iter < newtonIters; ++iter) {
            Point2  C   = getPointAt(t);
            Vector2 Cp  = getFirstDerivativeAt(t);
            Vector2 Cpp = getSecondDerivativeAt(t);

            Vector2 r(C.x - q.x, C.y - q.y); // (Point - Point) as Vector

            // g'(t) = 2 r·Cp  (drop factor 2)
            float g1 = r.getDotProductOf(Cp);

            // g''(t) = 2( Cp·Cp + r·Cpp ) (drop factor 2)
            float g2 = Cp.getDotProductOf(Cp) + r.getDotProductOf(Cpp);

            if (std::fabs(g2) < 1e-6f) {
                break;
            }

            float dt = g1 / g2;
            t -= dt;

            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;

            if (std::fabs(dt) < 1e-5f) {
                break;
            }
        }

        return t;
    }

    Line getTangentLineAt(float t) const {
        Point2  p = getPointAt(t);
        Vector2 d = getFirstDerivativeAt(t);

        // If you want to guard degenerate tangents:
        // if (d.getMagnitudeSquared() < 1e-12f) throw std::runtime_error("Tangent undefined at this t.");

        return Line(p, d); // point + direction
    }

    // Curvature at t (κ = 1/R)
    float getCurvatureAt(float t) const {
        Vector2 d1 = getFirstDerivativeAt(t);
        Vector2 d2 = getSecondDerivativeAt(t);

        float speed2 = d1.x*d1.x + d1.y*d1.y;
        if (speed2 < 1e-12f) {
            return std::numeric_limits<float>::infinity(); // cusp / stationary point
        }

        float numer = std::fabs(d1.x * d2.y - d1.y * d2.x);
        float denom = std::pow(speed2, 1.5f);
        return numer / denom;
    }
};