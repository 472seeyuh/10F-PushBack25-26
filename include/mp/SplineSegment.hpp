#pragma once
#include <array>
#include "Primitives.hpp"

class SplineSegment {
public:
    std::array<double, 6> controlVectorX, controlVectorY;

    SplineSegment(const Knot& knot0, const Knot& knot1) {
        // double distance = knot0.pose.distanceTo(knot1.pose);
        // controlVectorX = {knot0.pose.x, std::cos(knot0.pose.theta) * knot0.magnitude * distance, 0, 
        //                   knot1.pose.x, std::cos(knot1.pose.theta) * knot1.magnitude * distance, 0};
        // controlVectorY = {knot0.pose.y, std::sin(knot0.pose.theta) * knot0.magnitude * distance, 0, 
        //                   knot1.pose.y, std::sin(knot1.pose.theta) * knot1.magnitude * distance, 0};
        controlVectorX = {knot0.pose.x, std::cos(knot0.pose.theta) * knot0.magnitude, 0, 
                          knot1.pose.x, std::cos(knot1.pose.theta) * knot1.magnitude, 0};
        controlVectorY = {knot0.pose.y, std::sin(knot0.pose.theta) * knot0.magnitude, 0, 
                          knot1.pose.y, std::sin(knot1.pose.theta) * knot1.magnitude, 0};
    }

    // SplineSegment(const Knot& knot0, const Knot& knot1, double d2x0, double d2y0, double d2x1, double d2y1) {
    //     controlVectorX = {knot0.pose.x, std::cos(knot0.pose.theta) * knot0.magnitude, d2x0,
    //                       knot1.pose.x, std::cos(knot1.pose.theta) * knot1.magnitude, d2x1};
    //     controlVectorY = {knot0.pose.y, std::sin(knot0.pose.theta) * knot0.magnitude, d2y0,
    //                       knot1.pose.y, std::sin(knot1.pose.theta) * knot1.magnitude, d2y1};
    // }

    Point getPositionAt(double t) const {
        double t2 = t * t, t3 = t2 * t, t4 = t3 * t, t5 = t4 * t;
        double h[6] = {
            -6*t5 + 15*t4 - 10*t3 + 1,
            -3*t5 + 8*t4 - 6*t3 + t,
            -0.5*t5 + 1.5*t4 - 1.5*t3 + 0.5*t2,
            6*t5 - 15*t4 + 10*t3,
            -3*t5 + 7*t4 - 4*t3,
            0.5*t5 - t4 + 0.5*t3
        };

        double x = h[0]*controlVectorX[0] + h[1]*controlVectorX[1] + h[2]*controlVectorX[2] +
                   h[3]*controlVectorX[3] + h[4]*controlVectorX[4] + h[5]*controlVectorX[5];

        double y = h[0]*controlVectorY[0] + h[1]*controlVectorY[1] + h[2]*controlVectorY[2] +
                   h[3]*controlVectorY[3] + h[4]*controlVectorY[4] + h[5]*controlVectorY[5];

        return Point(x, y);
    }

    Point getFirstDerivativeAt(double t) const {
        double t2 = t * t, t3 = t2 * t, t4 = t3 * t;

        double hd[6] = {
            -30*t4 + 60*t3 - 30*t2,
            -15*t4 + 32*t3 - 18*t2 + 1,
            -2.5*t4 + 6*t3 - 4.5*t2 + t,
            30*t4 - 60*t3 + 30*t2,
            -15*t4 + 28*t3 - 12*t2,
            2.5*t4 - 4*t3 + 1.5*t2
        };

        double x = hd[0]*controlVectorX[0] + hd[1]*controlVectorX[1] + hd[2]*controlVectorX[2] +
                   hd[3]*controlVectorX[3] + hd[4]*controlVectorX[4] + hd[5]*controlVectorX[5];

        double y = hd[0]*controlVectorY[0] + hd[1]*controlVectorY[1] + hd[2]*controlVectorY[2] +
                   hd[3]*controlVectorY[3] + hd[4]*controlVectorY[4] + hd[5]*controlVectorY[5];

        return Point(x, y);
    }

    Point getSecondDerivativeAt(double t) const {
        double t2 = t * t, t3 = t2 * t;

        double hdd[6] = {
            -120*t3 + 180*t2 - 60*t,
            -60*t3 + 96*t2 - 36*t,
            -10*t3 + 18*t2 - 9*t + 1,
            120*t3 - 180*t2 + 60*t,
            -60*t3 + 84*t2 - 24*t,
            10*t3 - 12*t2 + 3*t
        };

        double x = hdd[0]*controlVectorX[0] + hdd[1]*controlVectorX[1] + hdd[2]*controlVectorX[2] +
                   hdd[3]*controlVectorX[3] + hdd[4]*controlVectorX[4] + hdd[5]*controlVectorX[5];

        double y = hdd[0]*controlVectorY[0] + hdd[1]*controlVectorY[1] + hdd[2]*controlVectorY[2] +
                   hdd[3]*controlVectorY[3] + hdd[4]*controlVectorY[4] + hdd[5]*controlVectorY[5];

        return Point(x, y);
    }

    double getCurvatureAt(double t) const {
        Point d = getFirstDerivativeAt(t);
        Point dd = getSecondDerivativeAt(t);
        return ((d.x * dd.y) - (dd.x * d.y)) / (std::pow(d.x * d.x + d.y * d.y, 1.5));
    }

    double getThetaAt(double t) const {
        return getFirstDerivativeAt(t).getAngle();
    }

    double getLengthBetween(double t0, double t1, int samples = 5) const {
        static const std::array<double, 5> weights = {0.23693, 0.47863, 0.56889, 0.47863, 0.23693};
        static const std::array<double, 5> points = {-0.90618, -0.53846, 0.0, 0.53846, 0.90618};

        double mid = 0.5 * (t0 + t1);
        double halfRange = 0.5 * (t1 - t0);

        double length = 0.0;
        for (int i = 0; i < samples; ++i) {
            double t = mid + halfRange * points[i];
            Point d= getFirstDerivativeAt(t);
            double speed = std::sqrt(d.x * d.x + d.y * d.y);
            length += weights[i] * speed;
        }

        return length * halfRange;
    }
};