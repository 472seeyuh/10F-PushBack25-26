#pragma once
#define _USE_MATH_DEFINES
#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>
#include "Primitives.hpp"
#include "SplinePath.hpp"

class Trajectory {
public:
    std::vector<State> states;
    SplinePath path;
    Constraints constraints;
    double duration;

    Trajectory(const SplinePath& path, const Constraints& constraints, double resolution = 10) : path(path), constraints(constraints) {
        std::vector<double> tValues = path.getArcLengthSamples(std::round(resolution * path.length));
        double ds = path.length / (tValues.size() - 1);

        std::vector<IntermediateState> forwardPass;
        forwardPass.reserve(tValues.size());
        forwardPass.emplace_back(0, 0, 0, path.getCurvatureAt(0));
        
        double velocity = 0;
        double lastAngularVelocity = 0;

        for (int i = 1; i < tValues.size(); ++i) {
            double distance = ds * i;
            double t = tValues[i];
            double curvature = path.getCurvatureAt(t);
            double angularVelocity = velocity * curvature;
            double angularAcceleration = (angularVelocity - lastAngularVelocity) * (velocity / ds);
            lastAngularVelocity = angularVelocity;
            double maxAcceleration = constraints.maxAcceleration - std::abs(angularAcceleration * constraints.trackWidth / 2);
            velocity = std::min(constraints.maxVelocity / (1 + (constraints.trackWidth / 2.0) * std::abs(curvature)), std::sqrt(velocity * velocity + 2 * maxAcceleration * ds));
            if (std::abs(curvature) > 1e-6) {
                // velocity = std::min(std::min(std::sqrt(constraints.frictionCoefficient * 9.80665 / std::abs(curvature)), std::sqrt(constraints.maxCentripetalAcceleration / std::abs(curvature))), velocity);
                double radius = std::fabs(1.0 / curvature);
                velocity = std::min(std::sqrt(radius * constraints.frictionCoefficient * 386.0888), velocity);
            }
            forwardPass.emplace_back(velocity, distance, t, curvature);
        }

        velocity = 0;
        lastAngularVelocity = 0;
        IntermediateState lastState = forwardPass.back();
        states.emplace_back(Pose(path.getPositionAt(lastState.t), path.getThetaAt(lastState.t) * 180 / std::numbers::pi), 0, 0, lastState.distance, NAN, lastState.t);
        for (int i = tValues.size() - 2; i >= 0; --i) {
            IntermediateState state = forwardPass[i];
            double angularVelocity = velocity * state.curvature;
            double angularAcceleration = (angularVelocity - lastAngularVelocity) * (velocity / ds);
            lastAngularVelocity = angularVelocity;
            double maxAcceleration = constraints.maxDeceleration - std::abs(angularAcceleration * constraints.trackWidth / 2);
            
            velocity = std::min(constraints.maxVelocity / (1 + (constraints.trackWidth / 2.0) * std::abs(state.curvature)), std::sqrt(velocity * velocity + 2 * maxAcceleration * ds));
            if (std::abs(state.curvature) > 1e-6) {
                // velocity = std::min(std::min(std::sqrt(constraints.frictionCoefficient * 9.80665 / std::abs(state.curvature)), std::sqrt(constraints.maxCentripetalAcceleration / std::abs(state.curvature))), velocity);
                double radius = std::fabs(1.0 / state.curvature);
                velocity = std::min(std::sqrt(radius * constraints.frictionCoefficient * 386.0888), velocity);
            }
           
            double minVelocity = std::min(velocity, state.velocity);
            states.emplace_back(Pose(path.getPositionAt(state.t), path.getThetaAt(state.t) * 180 / std::numbers::pi), minVelocity, minVelocity * state.curvature, state.distance, NAN, state.t);
        }

        std::reverse(states.begin(), states.end());

        double time = 0;
        for (size_t i = 0; i < states.size(); i++) {
            if (i > 0) {
                double v_avg = (states[i].velocity + states[i - 1].velocity) / 2.0;
                if (v_avg != 0) {
                    time += ds / v_avg;
                }
            }
            states[i].time = time;
        }
        
        duration = states.back().time;
    }

    // binary search version of get state at
    State getStateAt(double queryTime) const {
        if (queryTime <= states.front().time) return states.front();
        if (queryTime >= states.back().time)  return states.back();

        size_t low = 0;
        size_t high = states.size() - 1;

        while (low + 1 < high) {  
            size_t mid = (low + high) / 2;
            if (states[mid].time <= queryTime)
                low = mid;
            else
                high = mid;
        }

        const State& s1 = states[low];
        const State& s2 = states[high];
        double span = s2.time - s1.time;

        if (span <= 1e-9) return s1;

        double alpha = (queryTime - s1.time) / span;
        double interpolatedT = s1.t + alpha * (s2.t - s1.t);
        
        Pose pose(path.getPositionAt(interpolatedT),
                path.getThetaAt(interpolatedT) * 180.0 / std::numbers::pi);
        double vel = s1.velocity + alpha * (s2.velocity - s1.velocity);
        double curvature = path.getCurvatureAt(interpolatedT);
        double angularVelocity = curvature * vel;
        double avgVel = (s1.velocity + vel) * 0.5;
        double dt = queryTime - s1.time;
        double dist = s1.distance + avgVel * dt;

        return State(pose, vel, angularVelocity, dist, queryTime, interpolatedT);
    }


    // State getStateAt(double queryTime) const {
    //     if (queryTime <= states.front().time) return states.front();
    //     if (queryTime >= states.back().time) return states.back();

    //     for (size_t i = 0; i < states.size() - 1; ++i) {
    //         const State& s1 = states[i];
    //         const State& s2 = states[i + 1];

    //         if (s1.time <= queryTime && queryTime <= s2.time) {
    //             double alpha = (queryTime - s1.time) / (s2.time - s1.time);
    //             double interpolatedT = s1.t * (1 - alpha) + s2.t * alpha;
    //             double interpolatedVelocity = s1.velocity * (1 - alpha) + s2.velocity * alpha;
    //             Pose interpolatedPose(path.getPositionAt(interpolatedT), path.getThetaAt(interpolatedT) * 180 / std::numbers::pi);
    //             double curvature = path.getCurvatureAt(interpolatedT);
    //             double angularVelocity = curvature * interpolatedVelocity;
    //             double deltaTime = queryTime - s1.time;
    //             double avgVelocity = (s1.velocity + interpolatedVelocity) / 2.0;
    //             double interpolatedDistance = s1.distance + avgVelocity * deltaTime;
    //             return State(interpolatedPose, interpolatedVelocity, angularVelocity, interpolatedDistance, queryTime, interpolatedT);
    //         }
    //     }
    //     return State(Pose(0, 0, 0), 0, 0, 0, 0, 0);
    // }
};