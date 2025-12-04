#pragma once
#define _USE_MATH_DEFINES
#include <cmath>
#include <vector>
#include <tuple>
#include "Primitives.hpp"
#include "SplineSegment.hpp"

class SplinePath {
public:
    std::vector<Knot> knots;
    std::vector<SplineSegment> segments;
    double length;

    SplinePath() {}

    SplinePath(std::initializer_list<Knot> knots) : knots(knots), length(0.0) {
        for (int i = 0; i < this->knots.size() - 1; ++i) {
            segments.emplace_back(this->knots[i], this->knots[i + 1]);
            length += segments[i].getLengthBetween(0, 1);
        }
    }

    std::tuple<size_t, double> getSegmentAt(double t) const {
        size_t index = static_cast<size_t>(t * segments.size());
        double localT = t * segments.size() - index;
        if (index == segments.size()) {
            index = segments.size() - 1;
            localT = 1.0;
        }
        return std::make_tuple(index, localT);
    }

    Point getPositionAt(double t) const {
        auto params = getSegmentAt(t);
        return segments[std::get<0>(params)].getPositionAt(std::get<1>(params));
    }

    Point getFirstDerivativeAt(double t) const {
        auto params = getSegmentAt(t);
        return segments[std::get<0>(params)].getFirstDerivativeAt(std::get<1>(params));
    }

    Point getSecondDerivativeAt(double t) const {
        auto params = getSegmentAt(t);
        return segments[std::get<0>(params)].getSecondDerivativeAt(std::get<1>(params));
    }

    double getCurvatureAt(double t) const {
        auto params = getSegmentAt(t);
        return segments[std::get<0>(params)].getCurvatureAt(std::get<1>(params));
    }

    double getThetaAt(double t) const {
        auto params = getSegmentAt(t);
        return segments[std::get<0>(params)].getThetaAt(std::get<1>(params));
    }

    double getLengthBetween(double t0, double t1) const {
        auto params0 = getSegmentAt(t0);
        size_t index0 = std::get<0>(params0);
        double localT0 = std::get<1>(params0);

        auto params1 = getSegmentAt(t1);
        size_t index1 = std::get<0>(params1);
        double localT1 = std::get<1>(params1);
        
        if (index0 == index1) return segments[index0].getLengthBetween(localT0, localT1);

        double length = segments[index0].getLengthBetween(localT0, 1.0) + segments[index1].getLengthBetween(0.0, localT1);

        for (int i = index0 + 1; i < index1; ++i) {
            length += segments[i].getLengthBetween(0, 1);
        }

        return length;
    }

    std::vector<double> getArcLengthSamples(int numSegments) const {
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