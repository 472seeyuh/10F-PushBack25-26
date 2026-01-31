#pragma once

#include <cmath>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <limits>
#include <cmath>

struct Params {
    bool forwards = true;
    int maxPower = 127;
    // float minPower = 0;
    float closeDistance = 2.5f;
    float switchDistance = 3.0f;     // actually switch to next segment
    float switchT = 0.85f;           // only allow switch if you’re late in the segment

    float curvatureGain = 20.0f;
    float curvatureLookaheadGain = 0.05f;

    float exitDistance = 1.0f; //in inches
    float crossTrackGain = 0.25f; // in rad, 0 so turn off for now
    float kEpsilon = 1e-6; // slope, unitless
    // float lookaheadDistance = 20.0f; // in inches
    float linearGain = 4.25; // in inches
    float angularGain = 2.8f; // in deg
    // float endTangentThreshold = 0.85f;
    float smallExitRange = 0.25f;     // inches
    int smallExitTimeout = 100;      // ms inside small zone to exit
    float largeExitRange = 3.0f;       // inches (Y > X)
    int largeExitTimeout = 500;        // ms inside big zone (but not small) to exit
    float velocityExitRange = 5.0f;      // RPM considered "stopped"
    int velocityExitTimeout = 800;      // ms stopped to exit
    float angleExitRange = 3.0f;         // degrees
    int angleExitTimeout = 200;      // ms within angle to exit
};
// struct Params {
//     bool forwards = true;
//     int maxPower = 127;
//     float crossTrackGain = 2.0f; // in rad, 0 so turn off for now
//     // float curvatureGain = 20.0f;
//     float exitDistance = 1.0f; //in inches
//     float closeDistance = 5.0f;
//     float linearGain = 3.0f; // in inches
//     float angularGain = 0.5f; // in deg
//     float kEpsilon = 1e-3; // slope, unitless
//     float smallExitRange = 0.25f;     // inches
//     int smallExitTimeout = 100;      // ms inside small zone to exit
//     float largeExitRange = 3.0f;       // inches (Y > X)
//     int largeExitTimeout = 500;        // ms inside big zone (but not small) to exit
//     float velocityExitRange = 5.0f;      // RPM considered "stopped"
//     int velocityExitTimeout = 800;      // ms stopped to exit
//     float angleExitRange = 3.0f;         // degrees
//     int angleExitTimeout = 200;      // ms within angle to exit
// };
// struct Params {
//     bool forwards = true;
//     // float minPower = 0;
//     int maxPower = 127;
//     // float lookaheadDistance = 13.0f; // in inches
//     float crossTrackGain = 1.0f; // in rad, 0 so turn off for now
//     float curvatureGain = 30.0f;
//     float exitDistance = 3.0f; //in inches
//     float closeDistance = 7.5f;
//     // float maxVelocity = 24.375 * M_PI; // inches / second
//     float linearGain = 1.0f; // in inches
//     float angularGain = 0.2f; // in deg
//     float kEpsilon = 1e-6; // slope, unitless
//     // float trackWidth = 10.625;
//     // float endTangentThreshold = 0.85f;
//     float smallExitRange = 0.25f;     // inches
//     int smallExitTimeout = 100;      // ms inside small zone to exit
//     float largeExitRange = 3.0f;       // inches (Y > X)
//     int largeExitTimeout = 500;        // ms inside big zone (but not small) to exit
//     float velocityExitRange = 5.0f;      // RPM considered "stopped"
//     int velocityExitTimeout = 800;      // ms stopped to exit
//     float angleExitRange = 3.0f;         // degrees
//     int angleExitTimeout = 200;      // ms within angle to exit
// };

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

    Vector2 getUnitVector() const {
        float m = getMagnitude();
        // if (m < 1e-9f) return Vector2(0.0f, 0.0f);
        return (*this) / m;
    }

    Vector2 getRotatedBy(float theta) const {
        float c = std::cos(theta);
        float s = std::sin(theta);
        return Vector2(
            x * c - y * s,
            x * s + y * c
        );
    }

    float getAngle() const {
        return std::atan2(y, x);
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

    Point2 operator+(const Vector2& v) const {
        return { x + v.x, y + v.y };
    }

    Point2 operator-(const Vector2& v) const {
        return { x - v.x, y - v.y };
    }

    Vector2 operator-(const Point2& p) const {
        return { x - p.x, y - p.y };
    }
};

class Line {
public:
    Point2  p;
    Vector2 d; 

    Line(const Point2& point, const Vector2& direction)
        : p(point), d(direction) {}

    Line(const Point2& p1, const Point2& p2)
        : p(p1), d(p2 - p1) {}

    Point2 getPointAt(float t) const {
        return p + d * t;
    }

    Point2 getIntersectionWith(const Line& other) const {
        Vector2 r = other.p - p;
        float denom = d.getCrossProductOf(other.d);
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

        Vector2 dRot(
            d.x * c - d.y * s,
            d.x * s + d.y * c
        );

        Vector2 fromPivot = p - pivot; 
        Vector2 fromPivotRot(
            fromPivot.x * c - fromPivot.y * s,
            fromPivot.x * s + fromPivot.y * c
        );
        Point2 pRot = pivot + fromPivotRot;

        return Line(pRot, dRot);
    }
};

struct Knot2 {
    Point2 position;
    Point2 velocityEndpoint;
    Knot2(const Point2& position, const Point2& velocityEndpoint) {
        this->position = position;
        this->velocityEndpoint = velocityEndpoint;
    }
};

class QuinticHermiteSpline {
public:
    Point2 p0, p1;
    Vector2 v0, v1;

    QuinticHermiteSpline(const Point2& p0, const Point2& v0Endpoint, const Point2& p1, const Point2& v1Endpoint) {
        this->p0 = p0;
        this->p1 = p1;
        this->v0 = v0Endpoint - p0;
        this->v1 = v1Endpoint - p1; 
    }

    QuinticHermiteSpline(const Knot2& k0, const Knot2& k1) : 
        QuinticHermiteSpline(k0.position, k0.velocityEndpoint, k1.position, k1.velocityEndpoint) {}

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

    float getClosestParameterTo(const Point2& q, float initialT, int localSamples = 15, float window = 0.18f, int newtonIters  = 6) const {
        auto clamp01 = [](float v) {
            return std::max(0.0f, std::min(1.0f, v));
        };

        if (!(initialT >= 0.0f && initialT <= 1.0f)) {
            float bestT = 0.0f;
            float bestD2 = std::numeric_limits<float>::infinity();

            constexpr int coarse = 30;
            for (int i = 0; i <= coarse; ++i) {
                float t = (float)i / (float)coarse;
                Point2 p = getPointAt(t);
                float dx = p.x - q.x, dy = p.y - q.y;
                float d2 = dx*dx + dy*dy;
                if (d2 < bestD2) { bestD2 = d2; bestT = t; }
            }
            initialT = bestT;
        }

        float a = clamp01(initialT - window);
        float b = clamp01(initialT + window);

        float bestT = initialT;
        float bestD2 = std::numeric_limits<float>::infinity();

        for (int i = 0; i <= localSamples; ++i) {
            float u = (localSamples == 0) ? 0.0f : (float)i / (float)localSamples;
            float t = a + (b - a) * u;

            Point2 p = getPointAt(t);
            float dx = p.x - q.x, dy = p.y - q.y;
            float d2 = dx*dx + dy*dy;

            if (d2 < bestD2) { bestD2 = d2; bestT = t; }
        }

        float t = bestT;
        for (int iter = 0; iter < newtonIters; ++iter) {
            Point2  C   = getPointAt(t);
            Vector2 Cp  = getFirstDerivativeAt(t);
            Vector2 Cpp = getSecondDerivativeAt(t);

            Vector2 r(C.x - q.x, C.y - q.y);

            float g1 = r.getDotProductOf(Cp);
            float g2 = Cp.getDotProductOf(Cp) + r.getDotProductOf(Cpp);

            if (std::fabs(g2) < 1e-6f) break;

            float dt = g1 / g2;
            t = clamp01(t - dt);

            if (std::fabs(dt) < 1e-4f) break;
        }

        return t;
    }

    Line getTangentLineAt(float t) const {
        Point2  p = getPointAt(t);
        Vector2 d = getFirstDerivativeAt(t);
        return Line(p, d); 
    }

    float getCurvatureAt(float t) const {
        Vector2 d1 = getFirstDerivativeAt(t);
        Vector2 d2 = getSecondDerivativeAt(t);

        float speed2 = d1.x*d1.x + d1.y*d1.y;
        if (speed2 < 1e-12f) {
            return std::numeric_limits<float>::infinity();
        }

        float numer = std::fabs(d1.x * d2.y - d1.y * d2.x);
        float denom = std::pow(speed2, 1.5f);
        return numer / denom;
    }

    float getArcLengthBetween(float t0, float t1) const {
        t0 = std::clamp(t0, 0.0f, 1.0f);
        t1 = std::clamp(t1, 0.0f, 1.0f);
        if (t1 < t0) std::swap(t0, t1);

        // 8-point Gauss-Legendre on [-1, 1]
        static constexpr float x[8] = {
            -0.9602898564975363f, -0.7966664774136267f, -0.5255324099163290f, -0.1834346424956498f,
            0.1834346424956498f,  0.5255324099163290f,  0.7966664774136267f,  0.9602898564975363f
        };
        static constexpr float w[8] = {
            0.1012285362903763f,  0.2223810344533745f,  0.3137066458778873f,  0.3626837833783620f,
            0.3626837833783620f,  0.3137066458778873f,  0.2223810344533745f,  0.1012285362903763f
        };

        const float half = 0.5f * (t1 - t0);
        const float mid  = 0.5f * (t1 + t0);

        float sum = 0.0f;
        for (int i = 0; i < 8; ++i) {
            float ti = mid + half * x[i];
            Vector2 d = getFirstDerivativeAt(ti);
            float speed = d.getMagnitude();          // ||r'(t)||
            sum += w[i] * speed;
        }

        return half * sum; // scale from [-1,1] to [t0,t1]
    }

    float getArcLength() const {
        return getArcLengthBetween(0.0f, 1.0f);
    }
};