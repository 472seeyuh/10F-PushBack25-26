#pragma once

#include <cmath>
#include <stdexcept>
#include <vector>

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

    // scalar multiplication
    Vector2 operator*(float scalar) const {
        return { x * scalar, y * scalar };
    }

    // dot product
    float operator*(const Vector2& v) const {
        return x * v.x + y * v.y;
    }

    Vector2 operator+(const Vector2& v) const {
        return { x + v.x, y + v.y };
    }

    Vector2 operator-(const Vector2& v) const {
        return { x - v.x, y - v.y };
    }
};


// ==================== Line ==================== //

class Line {
public:
    // y = m x + b
    float m; // slope
    float b; // y-intercept

    Line(float m, float b) : m(m), b(b) {}

    Line(const Vector2& p1, const Vector2& p2) {
        float dx = p2.x - p1.x;
        float dy = p2.y - p1.y;
        if (std::fabs(dx) < 1e-6f) {
            // nearly vertical line -> approximate with huge slope
            m = (dy >= 0 ? 1e6f : -1e6f);
        } else {
            m = dy / dx;
        }
        b = p1.y - m * p1.x;
    }

    Vector2 getIntersectionWith(const Line& l) const {
        // Check for parallel / coincident
        if (std::fabs(m - l.m) < 1e-6f) {
            throw std::runtime_error("Lines are parallel or coincident");
        }
        float x = (l.b - b) / (m - l.m);
        float y = getValueAt(x);
        return { x, y };
    }

    float getValueAt(float xVal) const {
        return m * xVal + b;
    }
};


// ==================== QuinticHermiteSpline ==================== //

class QuinticHermiteSpline {
public:
    // Endpoint positions
    Vector2 p0, p1;
    // Tangent vectors (NOT endpoints) stored internally
    Vector2 v0, v1;

    // v0 and v1 are given as ENDPOINTS:
    //  P0, P1, T0 = P0 + V0, T1 = P1 + V1
    QuinticHermiteSpline(Vector2 p0, Vector2 p1, Vector2 v0Endpoint, Vector2 v1Endpoint) {
        this->p0 = p0;
        this->p1 = p1;
        // store actual tangent vectors
        this->v0 = v0Endpoint - p0;
        this->v1 = v1Endpoint - p1;
    }

    // Evaluate position on the spline at parameter t in [0, 1]
    Vector2 getPointAt(float t) const {
        float t2 = t * t;
        float t3 = t2 * t;
        float t4 = t3 * t;
        float t5 = t4 * t;

        // Quintic Hermite basis with A0 = A1 = 0
        float h00 = -6 * t5 + 15 * t4 - 10 * t3 + 1;
        float h01 =  6 * t5 - 15 * t4 + 10 * t3;
        float h10 = -3 * t5 +  8 * t4 -  6 * t3 + t;
        float h11 = -3 * t5 +  7 * t4 -  4 * t3;

        float x = h00 * p0.x + h01 * p1.x + h10 * v0.x + h11 * v1.x;
        float y = h00 * p0.y + h01 * p1.y + h10 * v0.y + h11 * v1.y;

        return Vector2(x, y);
    }

    // First derivative (velocity along the spline)
    Vector2 getFirstDerivativeAt(float t) const {
        float t2 = t * t;
        float t3 = t2 * t;
        float t4 = t3 * t;

        // Precomputed derivatives of basis functions (with A=0 terms removed)
        float h00d = -30.0f * t2 * (t - 1.0f) * (t - 1.0f);     // d/dt of h00
        float h01d =  30.0f * t2 * (t - 1.0f) * (t - 1.0f);     // d/dt of h01
        float h10d = -15.0f * t4 + 32.0f * t3 - 18.0f * t2 + 1; // d/dt of h10
        float h11d = t2 * (-15.0f * t2 + 28.0f * t - 12.0f);    // d/dt of h11

        float x = h00d * p0.x + h01d * p1.x + h10d * v0.x + h11d * v1.x;
        float y = h00d * p0.y + h01d * p1.y + h10d * v0.y + h11d * v1.y;

        return Vector2(x, y);
    }

    // Second derivative (acceleration along the spline – not the endpoint acceleration)
    Vector2 getSecondDerivativeAt(float t) const {
        float t2 = t * t;
        float t3 = t2 * t;

        // d^2/dt^2 of basis functions (A terms omitted)
        float h00dd = 60.0f * t * (-2.0f * t2 + 3.0f * t - 1.0f);
        float h01dd = 60.0f * t * ( 2.0f * t2 - 3.0f * t + 1.0f);
        float h10dd = 12.0f * t * (-5.0f * t2 + 8.0f * t - 3.0f);
        float h11dd = 12.0f * t * (-5.0f * t2 + 7.0f * t - 2.0f);

        float x = h00dd * p0.x + h01dd * p1.x + h10dd * v0.x + h11dd * v1.x;
        float y = h00dd * p0.y + h01dd * p1.y + h10dd * v0.y + h11dd * v1.y;

        return Vector2(x, y);
    }

    // Curvature at t (κ = 1/R)
    float getCurvatureAt(float t) const {
        Vector2 d1 = getFirstDerivativeAt(t);
        Vector2 d2 = getSecondDerivativeAt(t);

        float num   = std::fabs(d1.x * d2.y - d1.y * d2.x); // x'y'' - y'x''
        float denom = std::pow(d1.x * d1.x + d1.y * d1.y, 1.5f);
        if (denom < 1e-6f) return 0.0f;
        return num / denom;
    }

    // Distance derivative d/dt (|B(t) - Q|^2)
    float getFirstDistanceDerivativeAt(float t, const Vector2& Q) const {
        Vector2 Bt      = getPointAt(t);
        Vector2 BtPrime = getFirstDerivativeAt(t);
        Vector2 diff    = Bt - Q;
        // derivative of squared distance: 2 (Bt - Q) · Bt'
        return 2.0f * (diff * BtPrime); // uses Vector2::operator*(Vector2) as dot
    }

    // Second derivative of squared distance
    float getDistanceSecondDerivativeAt(float t, const Vector2& Q) const {
        Vector2 Bt       = getPointAt(t);
        Vector2 BtPrime  = getFirstDerivativeAt(t);
        Vector2 BtSecond = getSecondDerivativeAt(t);
        Vector2 diff     = Bt - Q;

        // d^2/dt^2 |B(t) - Q|^2 = 2( |B'(t)|^2 + (B(t) - Q) · B''(t) )
        return 2.0f * (BtPrime * BtPrime + diff * BtSecond);
    }

    // Newton-Raphson search for closest point t to Q in [0, 1]
    float getClosestPointTo(
        const Vector2& Q,
        float initialGuess,
        int   maxIterations = 5,
        float tolerance     = 1e-6f
    ) const {
        float t = initialGuess;

        for (int i = 0; i < maxIterations; ++i) {
            float f   = getFirstDistanceDerivativeAt(t, Q);
            float fp  = getDistanceSecondDerivativeAt(t, Q);

            if (std::fabs(fp) < 1e-6f) {
                break;
            }

            float tNew = t - f / fp;

            // Clamp to [0, 1]
            if (tNew < 0.0f) tNew = 0.0f;
            if (tNew > 1.0f) tNew = 1.0f;

            if (std::fabs(tNew - t) < tolerance) {
                return tNew;
            }
            t = tNew;
        }

        return t;
    }

    // Tangent line at parameter t (not used in carrot, but kept for completeness)
    Line getTangentLineAt(float t) const {
        Vector2 tangent      = getFirstDerivativeAt(t);
        Vector2 pointOnCurve = getPointAt(t);

        float slope = tangent.y / tangent.x;
        float yIntercept = pointOnCurve.y - slope * pointOnCurve.x;
        return Line(slope, yIntercept);
    }
};


// ==================== QuinticHermitePath ==================== //

class QuinticHermitePath {
public:
    std::vector<QuinticHermiteSpline> segments;

    QuinticHermitePath() = default;

    void addSegment(const QuinticHermiteSpline& s) {
        segments.push_back(s);
    }

    std::size_t getSegmentCount() const {
        return segments.size();
    }

    const QuinticHermiteSpline& getSegment(std::size_t i) const {
        return segments[i];
    }

    QuinticHermiteSpline& getSegment(std::size_t i) {
        return segments[i];
    }

    // Build from nodes P0,T0,P1,T1,...,Pn,Tn
    // positions.size() == tangentEndpoints.size() >= 2
    static QuinticHermitePath fromNodes(
        const std::vector<Vector2>& positions,
        const std::vector<Vector2>& tangentEndpoints
    ) {
        QuinticHermitePath path;
        if (positions.size() < 2 || positions.size() != tangentEndpoints.size()) {
            return path;
        }

        for (std::size_t i = 0; i + 1 < positions.size(); ++i) {
            const Vector2& P0 = positions[i];
            const Vector2& P1 = positions[i + 1];
            const Vector2& T0 = tangentEndpoints[i];
            const Vector2& T1 = tangentEndpoints[i + 1];
            path.addSegment(QuinticHermiteSpline(P0, P1, T0, T1));
        }
        return path;
    }
};


// ==================== Carrot helper math (no robot code yet) ==================== //

inline float signOf(float v) {
    return (v > 0.0f) - (v < 0.0f);
}

// Parametric intersection of two infinite lines:
// L1: P + s*d, L2: Q + t*e
inline bool getIntersectionPointOf(
    const Vector2& P, const Vector2& d,
    const Vector2& Q, const Vector2& e,
    Vector2& out
) {
    float denom = d.getCrossProductOf(e);
    if (std::fabs(denom) < 1e-6f) return false;
    Vector2 r = Q - P;
    float s = r.getCrossProductOf(e) / denom;
    out = P + d * s;
    return true;
}

// Settings for carrot-point generation on a single spline
struct CarrotSettings {
    float crossTrackGain        = 0.4f;                // k in k * Ec * κ
    float maxCorrectionAngleRad = 3.14159265f / 3.0f;  // clamp to ±60°
    float tEndThreshold         = 0.985f;              // when to hop to next segment
};

// Compute carrot point on ONE spline given robot position.
// prevClosestT is updated so you can reuse as next initial guess.
// Returns:
//  - carrot point
//  - closest t
//  - flag: true if this segment is effectively finished (t >= tEndThreshold)
inline void getCarrotPointAt(
    const QuinticHermiteSpline& spline,
    const Vector2& robotPos,
    float& prevClosestT,
    const CarrotSettings& settings,
    Vector2& outCarrot,
    float& outT,
    bool& outSegmentFinished
) {
    // 1) Closest point t
    float t = spline.getClosestPointTo(robotPos, prevClosestT);
    prevClosestT = t;

    outSegmentFinished = (t >= settings.tEndThreshold);

    Vector2 curvePoint = spline.getPointAt(t);
    Vector2 tangent    = spline.getFirstDerivativeAt(t);
    Vector2 second     = spline.getSecondDerivativeAt(t);

    // 2) signed cross track error
    Vector2 distVec = robotPos - curvePoint;
    float xteMag = distVec.getDistanceTo(Vector2(0, 0));
    float cross  = tangent.getCrossProductOf(distVec);
    float sgn    = signOf(cross);
    float xte    = xteMag * sgn; // signed cross-track error

    // 3) curvature and correction angle
    float kappa = spline.getCurvatureAt(t); // 1/R
    float corr  = settings.crossTrackGain * xte * kappa;

    if (corr >  settings.maxCorrectionAngleRad) corr =  settings.maxCorrectionAngleRad;
    if (corr < -settings.maxCorrectionAngleRad) corr = -settings.maxCorrectionAngleRad;

    float tanHeading     = std::atan2(tangent.y, tangent.x);
    float rotatedHeading = tanHeading + corr;
    Vector2 rotatedDir(std::cos(rotatedHeading), std::sin(rotatedHeading));

    // 4) End-point tangent line
    Vector2 endPoint = spline.getPointAt(1.0f);
    Vector2 endTan   = spline.getFirstDerivativeAt(1.0f);
    float endLen     = std::sqrt(endTan.x * endTan.x + endTan.y * endTan.y);
    Vector2 endDir   = (endLen < 1e-6f)
        ? Vector2(std::cos(tanHeading), std::sin(tanHeading))
        : endTan * (1.0f / endLen);

    // 5) Intersect the two lines to get carrot
    Vector2 carrot;
    bool ok = getIntersectionPointOf(curvePoint, rotatedDir, endPoint, endDir, carrot);
    if (!ok) {
        // fallback to endpoint if lines are parallel
        carrot = endPoint;
    }

    // 6) Edge case: carrot behind robot along tangent
    Vector2 toCarrot = carrot - robotPos;
    float dotTC      = toCarrot * tangent;
    if (dotTC < 0.0f) {
        // reflect carrot across closest point
        carrot = curvePoint + (curvePoint - carrot);
    }

    outCarrot = carrot;
    outT      = t;
}


// #pragma once

// #include <cmath>
// #include <stdexcept>
// #include <vector>

// // ==================== Vector2 ==================== //

// class Vector2 {
// public:
//     float x, y;

//     Vector2() : x(0.0f), y(0.0f) {}

//     Vector2(float x, float y) : x(x), y(y) {}

//     float getDistanceTo(const Vector2& v) const {
//         float dx = x - v.x;
//         float dy = y - v.y;
//         return std::sqrt(dx * dx + dy * dy);
//     }

//     float getDotProductOf(const Vector2& v) const {
//         return x * v.x + y * v.y;
//     }

//     float getCrossProductOf(const Vector2& v) const {
//         return x * v.y - y * v.x;
//     }

//     // scalar multiplication
//     Vector2 operator*(float scalar) const {
//         return { x * scalar, y * scalar };
//     }

//     // dot product
//     float operator*(const Vector2& v) const {
//         return x * v.x + y * v.y;
//     }

//     Vector2 operator+(const Vector2& v) const {
//         return { x + v.x, y + v.y };
//     }

//     Vector2 operator-(const Vector2& v) const {
//         return { x - v.x, y - v.y };
//     }
// };


// // ==================== Line ==================== //

// class Line {
// public:
//     // y = m x + b
//     float m; // slope
//     float b; // y-intercept

//     Line(float m, float b) : m(m), b(b) {}

//     Line(const Vector2& p1, const Vector2& p2) {
//         float dx = p2.x - p1.x;
//         float dy = p2.y - p1.y;
//         if (std::fabs(dx) < 1e-6f) {
//             // nearly vertical line -> approximate with huge slope
//             m = (dy >= 0 ? 1e6f : -1e6f);
//         } else {
//             m = dy / dx;
//         }
//         b = p1.y - m * p1.x;
//     }

//     Vector2 getIntersectionWith(const Line& l) const {
//         // Check for parallel / coincident
//         if (std::fabs(m - l.m) < 1e-6f) {
//             throw std::runtime_error("Lines are parallel or coincident");
//         }
//         float x = (l.b - b) / (m - l.m);
//         float y = getValueAt(x);
//         return { x, y };
//     }

//     float getValueAt(float xVal) const {
//         return m * xVal + b;
//     }
// };


// // ==================== QuinticHermiteSpline ==================== //

// class QuinticHermiteSpline {
// public:
//     // Endpoint positions
//     Vector2 p0, p1;
//     // Tangent vectors (NOT endpoints) stored internally
//     Vector2 v0, v1;

//     // v0 and v1 are given as ENDPOINTS:
//     //  P0, P1, T0 = P0 + V0, T1 = P1 + V1
//     QuinticHermiteSpline(Vector2 p0, Vector2 p1, Vector2 v0Endpoint, Vector2 v1Endpoint) {
//         this->p0 = p0;
//         this->p1 = p1;
//         // store actual tangent vectors
//         this->v0 = v0Endpoint - p0;
//         this->v1 = v1Endpoint - p1;
//     }

//     // Evaluate position on the spline at parameter t in [0, 1]
//     Vector2 getPointAt(float t) const {
//         float t2 = t * t;
//         float t3 = t2 * t;
//         float t4 = t3 * t;
//         float t5 = t4 * t;

//         // Quintic Hermite basis with A0 = A1 = 0
//         float h00 = -6 * t5 + 15 * t4 - 10 * t3 + 1;
//         float h01 =  6 * t5 - 15 * t4 + 10 * t3;
//         float h10 = -3 * t5 +  8 * t4 -  6 * t3 + t;
//         float h11 = -3 * t5 +  7 * t4 -  4 * t3;

//         float x = h00 * p0.x + h01 * p1.x + h10 * v0.x + h11 * v1.x;
//         float y = h00 * p0.y + h01 * p1.y + h10 * v0.y + h11 * v1.y;

//         return Vector2(x, y);
//     }

//     // First derivative (velocity along the spline)
//     Vector2 getFirstDerivativeAt(float t) const {
//         float t2 = t * t;
//         float t3 = t2 * t;
//         float t4 = t3 * t;

//         // Precomputed derivatives of basis functions (with A=0 terms removed)
//         float h00d = -30.0f * t2 * (t - 1.0f) * (t - 1.0f);     // d/dt of h00
//         float h01d =  30.0f * t2 * (t - 1.0f) * (t - 1.0f);     // d/dt of h01
//         float h10d = -15.0f * t4 + 32.0f * t3 - 18.0f * t2 + 1; // d/dt of h10
//         float h11d = t2 * (-15.0f * t2 + 28.0f * t - 12.0f);    // d/dt of h11

//         float x = h00d * p0.x + h01d * p1.x + h10d * v0.x + h11d * v1.x;
//         float y = h00d * p0.y + h01d * p1.y + h10d * v0.y + h11d * v1.y;

//         return Vector2(x, y);
//     }

//     // Second derivative (acceleration along the spline – not the endpoint acceleration)
//     Vector2 getSecondDerivativeAt(float t) const {
//         float t2 = t * t;
//         float t3 = t2 * t;

//         // d^2/dt^2 of basis functions (A terms omitted)
//         float h00dd = 60.0f * t * (-2.0f * t2 + 3.0f * t - 1.0f);
//         float h01dd = 60.0f * t * ( 2.0f * t2 - 3.0f * t + 1.0f);
//         float h10dd = 12.0f * t * (-5.0f * t2 + 8.0f * t - 3.0f);
//         float h11dd = 12.0f * t * (-5.0f * t2 + 7.0f * t - 2.0f);

//         float x = h00dd * p0.x + h01dd * p1.x + h10dd * v0.x + h11dd * v1.x;
//         float y = h00dd * p0.y + h01dd * p1.y + h10dd * v0.y + h11dd * v1.y;

//         return Vector2(x, y);
//     }

//     // Distance derivative d/dt (|B(t) - Q|^2)
//     float getFirstDistanceDerivativeAt(float t, const Vector2& Q) const {
//         Vector2 Bt      = getPointAt(t);
//         Vector2 BtPrime = getFirstDerivativeAt(t);
//         Vector2 diff    = Bt - Q;
//         // derivative of squared distance: 2 (Bt - Q) · Bt'
//         return 2.0f * (diff * BtPrime); // uses Vector2::operator*(Vector2) as dot
//     }

//     // Second derivative of squared distance
//     float getDistanceSecondDerivativeAt(float t, const Vector2& Q) const {
//         Vector2 Bt       = getPointAt(t);
//         Vector2 BtPrime  = getFirstDerivativeAt(t);
//         Vector2 BtSecond = getSecondDerivativeAt(t);
//         Vector2 diff     = Bt - Q;

//         // d^2/dt^2 |B(t) - Q|^2 = 2( |B'(t)|^2 + (B(t) - Q) · B''(t) )
//         return 2.0f * (BtPrime * BtPrime + diff * BtSecond);
//     }

//     // Newton-Raphson search for closest point t to Q in [0, 1]
//     float getClosestPointTo(
//         const Vector2& Q,
//         float initialGuess,
//         int   maxIterations = 5,
//         float tolerance     = 1e-6f
//     ) const {
//         float t = initialGuess;

//         for (int i = 0; i < maxIterations; ++i) {
//             float f   = getFirstDistanceDerivativeAt(t, Q);
//             float fp  = getDistanceSecondDerivativeAt(t, Q);

//             if (std::fabs(fp) < 1e-6f) {
//                 break;
//             }

//             float tNew = t - f / fp;

//             // Clamp to [0, 1]
//             if (tNew < 0.0f) tNew = 0.0f;
//             if (tNew > 1.0f) tNew = 1.0f;

//             if (std::fabs(tNew - t) < tolerance) {
//                 return tNew;
//             }
//             t = tNew;
//         }

//         return t;
//     }

//     // Tangent line at parameter t
//     Line getTangentLineAt(float t) const {
//         Vector2 tangent     = getFirstDerivativeAt(t);
//         Vector2 pointOnCurve = getPointAt(t);

//         // Same idea as your original code: slope = dy/dx
//         float slope = tangent.y / tangent.x;
//         float yIntercept = pointOnCurve.y - slope * pointOnCurve.x;
//         return Line(slope, yIntercept);
//     }
// };
