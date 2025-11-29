#pragma once
#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>
#include "Primitives.hpp"
#include "SplineSegment.hpp"

class SplinePath {
public:
    std::vector<Knot> knots;
    std::vector<SplineSegment> segments;
    double length;

    SplinePath() {}

    SplinePath(std::initializer_list<Knot> knots) : knots(knots) {
        for (int i = 0; i < this->knots.size() - 1; ++i) {
            segments.emplace_back(this->knots[i], this->knots[i + 1]);
            length += segments[i].getLengthBetween(0, 1);
        }
    }

    // SplinePath(std::initializer_list<Knot> knots) : knots(knots) {
    //     size_t n = this->knots.size();
    //     std::vector<double> d2x(n, 0.0), d2y(n, 0.0);
        
    //     if (n > 2) {
    //         std::vector<double> a(n, 0.0), b(n, 2.0), c(n, 0.0), rhsX(n, 0.0), rhsY(n, 0.0);
            
    //         for (size_t i = 1; i < n - 1; ++i) {
    //             a[i] = 1.0;
    //             c[i] = 1.0;
    //             b[i] = 4.0;
    //             rhsX[i] = 3 * (this->knots[i + 1].pose.x - 2 * this->knots[i].pose.x + this->knots[i - 1].pose.x);
    //             rhsY[i] = 3 * (this->knots[i + 1].pose.y - 2 * this->knots[i].pose.y + this->knots[i - 1].pose.y);
    //         }
            
    //         // Solve tridiagonal system using Thomas algorithm
    //         for (size_t i = 1; i < n - 1; ++i) {
    //             double factor = a[i] / b[i - 1];
    //             b[i] -= factor * c[i - 1];
    //             rhsX[i] -= factor * rhsX[i - 1];
    //             rhsY[i] -= factor * rhsY[i - 1];
    //         }
            
    //         d2x[n - 2] = rhsX[n - 2] / b[n - 2];
    //         d2y[n - 2] = rhsY[n - 2] / b[n - 2];
            
    //         for (size_t i = n - 3; i > 0; --i) {
    //             d2x[i] = (rhsX[i] - c[i] * d2x[i + 1]) / b[i];
    //             d2y[i] = (rhsY[i] - c[i] * d2y[i + 1]) / b[i];
    //         }
    //     }

    //     for (size_t i = 0; i < n - 1; ++i) {
    //         segments.emplace_back(
    //             this->knots[i], this->knots[i + 1],
    //             d2x[i], d2y[i], d2x[i + 1], d2y[i + 1]
    //         );
    //         length += segments[i].getLengthBetween(0, 1);
    //     }
    // }


    std::tuple<size_t, const SplineSegment&, double> getSegmentAt(double t) const {
        size_t index = static_cast<size_t>(t * segments.size());
        double localT = t * segments.size() - index;
        if (index == segments.size()) {
            index = segments.size() - 1;
            localT = 1.0;
        }
        return {index, segments[index], localT};
    }

    Point getPositionAt(double t) const {
        auto [index, segment, localT] = getSegmentAt(t);
        return segment.getPositionAt(localT);
    }

    Point getFirstDerivativeAt(double t) const {
        auto [index, segment, localT] = getSegmentAt(t);
        return segment.getFirstDerivativeAt(localT);
    }

    Point getSecondDerivativeAt(double t) const {
        auto [index, segment, localT] = getSegmentAt(t);
        return segment.getSecondDerivativeAt(localT);
    }

    double getCurvatureAt(double t) const {
        auto [index, segment, localT] = getSegmentAt(t);
        return segment.getCurvatureAt(localT);
    }

    double getThetaAt(double t) const {
        auto [index, segment, localT] = getSegmentAt(t);
        return segment.getThetaAt(localT);
    }

    double getLengthBetween(double t0, double t1) const {
        auto [index0, segment0, localT0] = getSegmentAt(t0);
        auto [index1, segment1, localT1] = getSegmentAt(t1);
        
        if (index0 == index1) return segment0.getLengthBetween(localT0, localT1);

        double length = segment0.getLengthBetween(localT0, 1.0) + segment1.getLengthBetween(0.0, localT1);

        for (int i = index0 + 1; i < index1; ++i) {
            length += segments[i].getLengthBetween(0, 1);
        }

        return length;
    }

    std::vector<double> getUniformTValues(int numSegments) const {
        std::vector<double> tValues;
        double segmentLength = length / numSegments;

        tValues.push_back(0.0); // Start at t = 0

        double accumulatedLength = 0.0;
        double t = 0.0;

        for (int i = 1; i < numSegments; ++i) {
            double targetLength = i * segmentLength;
            
            // Binary search to find t_i such that getLengthBetween(0, t_i) ~= targetLength
            double low = t, high = 1.0;
            while (high - low > 1e-5) { // Precision threshold
                double mid = (low + high) / 2;
                double midLength = getLengthBetween(0, mid);

                if (midLength < targetLength)
                    low = mid;
                else
                    high = mid;
            }

            t = (low + high) / 2;
            tValues.push_back(t);
        }

        tValues.push_back(1.0); // End at t = 1
        return tValues;
    }
};