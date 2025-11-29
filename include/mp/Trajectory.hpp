#pragma once
#define _USE_MATH_DEFINES
#include <algorithm>
#include <cmath>
#include <vector>
#include "Primitives.hpp"
#include "SplinePath.hpp"

class Trajectory {
public:
    std::vector<State> states;
    SplinePath path;
    Constraints constraints;
    double resolution, duration;

    Trajectory(const SplinePath& path, const Constraints& constraints, double resolution = 10) : path(path), constraints(constraints), resolution(resolution) {
        std::vector<double> tValues = path.getUniformTValues(static_cast<int>(resolution * path.length));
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
                double radius = 1.0 / curvature;
                velocity = std::min(std::sqrt(radius * constraints.frictionCoefficient * 386.0888), velocity);
            }
            forwardPass.emplace_back(velocity, distance, t, curvature);
        }

        velocity = 0;
        lastAngularVelocity = 0;
        IntermediateState lastState = forwardPass.back();
        states.emplace_back(Pose(path.getPositionAt(lastState.t), path.getThetaAt(lastState.t) * 180 / M_PI), 0, 0, lastState.distance, NAN, lastState.t);
        for (int i = tValues.size() - 2; i >= 0; --i) {
            IntermediateState state = forwardPass[i];
            double angularVelocity = velocity * state.curvature;
            double angularAcceleration = (angularVelocity - lastAngularVelocity) * (velocity / ds);
            lastAngularVelocity = angularVelocity;
            double maxAcceleration = constraints.maxDeceleration - std::abs(angularAcceleration * constraints.trackWidth / 2);
            
            velocity = std::min(constraints.maxVelocity / (1 + (constraints.trackWidth / 2.0) * std::abs(state.curvature)), std::sqrt(velocity * velocity + 2 * maxAcceleration * ds));
            if (std::abs(state.curvature) > 1e-6) {
                // velocity = std::min(std::min(std::sqrt(constraints.frictionCoefficient * 9.80665 / std::abs(state.curvature)), std::sqrt(constraints.maxCentripetalAcceleration / std::abs(state.curvature))), velocity);
                double radius = 1.0 / state.curvature;
                velocity = std::min(std::sqrt(radius * constraints.frictionCoefficient * 386.0888), velocity);
            }
           
            double minVelocity = std::min(velocity, state.velocity);
            states.emplace_back(Pose(path.getPositionAt(state.t), path.getThetaAt(state.t) * 180 / M_PI), minVelocity, minVelocity * state.curvature, state.distance, NAN, state.t);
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

    State getStateAt(double queryTime) const {
        if (queryTime <= states.front().time) return states.front();
        if (queryTime >= states.back().time) return states.back();

        for (size_t i = 0; i < states.size() - 1; ++i) {
            const State& s1 = states[i];
            const State& s2 = states[i + 1];

            if (s1.time <= queryTime && queryTime <= s2.time) {
                double alpha = (queryTime - s1.time) / (s2.time - s1.time);
                double interpolatedT = s1.t * (1 - alpha) + s2.t * alpha;
                double interpolatedVelocity = s1.velocity * (1 - alpha) + s2.velocity * alpha;
                Pose interpolatedPose(path.getPositionAt(interpolatedT), path.getThetaAt(interpolatedT) * 180 / M_PI);
                double curvature = path.getCurvatureAt(interpolatedT);
                double angularVelocity = curvature * interpolatedVelocity;
                double deltaTime = queryTime - s1.time;
                double avgVelocity = (s1.velocity + interpolatedVelocity) / 2.0;
                double interpolatedDistance = s1.distance + avgVelocity * deltaTime;
                return State(interpolatedPose, interpolatedVelocity, angularVelocity, interpolatedDistance, queryTime, interpolatedT);
            }
        }
        // warning since we don't always return state but if nothing is returned the code is fcked anyways
        // assert/throw error does nothing so maybe just return empty state
        return State(Pose(0, 0, 0), 0, 0, 0, 0, 0);
    }
};

/* // old code
State getAtTime(double time) {
        if (time <= 0) return states[0];
        if (time >= states[states.size() - 1].time) return states[states.size() - 1];

        int low = 0;
        int high = states.size() - 1;
        int mid = 0;

        while (low < high) {
            mid = static_cast<int>((low + high) / 2.0);
            double timeAtMid = states[mid].time;
            
            if (timeAtMid < time) {
                low = mid + 1;
            } else if (timeAtMid > time) {
                high = mid;
            } else {
                return states[mid + 1];
            }
        }

        if (states[mid].time > time) {
            mid--;
        }

        return states[mid + 1];
    }*/


/*
std::vector<double> tValues = path.getUniformTValues(static_cast<int>(resolution * path.length));
        std::vector<ConstrainedState> states;
        states.reserve

        for (size_t i = 0; i < tValues.size(); ++i) {
            double t = tValues[i];
            states.emplace_back(t, 0, 0, 0, 0);

            double ds = 0;           
            if (t == 0) {
                states[i].maxVelocity = v0;
            } else {
                ds = path.getLengthBetween(states[i - 1].t, t);
                states[i].distance = states[i-1].distance + ds;
            }

            while (true) {
                states[i].maxDeceleration = constraints.maxDeceleration;
                states[i].maxAcceleration = constraints.maxAcceleration;

                // if (ds < kEpsilon) break;

                double curvature = path.getCurvatureAt(t);
                double velocity = std::sqrt(states[i - 1].maxVelocity * states[i -1].maxVelocity + states[i-1].maxAcceleration * 2 * ds);
                states[i].maxVelocity = std::min(constraints.maxVelocity / (1 + (constraints.trackWidth / 2.0) * std::abs(curvature)), velocity);
                
                if (std::abs(curvature) > kEpsilon) {
                    states[i].maxVelocity = std::min(std::min(std::sqrt(constraints.frictionCoefficient * 9.80665 / std::abs(curvature)), std::sqrt(constraints.maxCentripetalAcceleration / std::abs(curvature))), states[i].maxVelocity);
                }
                
                double acceleration = ((states[i].maxVelocity * states[i].maxVelocity) - (states[i - 1].maxVelocity * states[i - 1].maxVelocity)) / (2 * ds);
                
                if (states[i].maxAcceleration < acceleration - kEpsilon) {
                    states[i - 1].maxAcceleration = states[i].maxAcceleration;
                } else {
                    if (acceleration > states[i - 1].maxDeceleration) {
                        states[i - 1].maxAcceleration = acceleration;
                    }
                    break;
                }
            }
        }

        for (size_t i = tValues.size(); i > 0; --i) {
            size_t j = i - 1;
            
            double ds = 0;
            if (i == tValues.size()) {
                states[j].maxVelocity = vf;
            } else {
                ds = states[j].distance - states[j + 1].distance;
            }

            while (true) {
                if (ds > -kEpsilon) break;
                
                double velocity = std::sqrt(states[j + 1].maxVelocity * states[j + 1].maxVelocity + states[j + 1].maxDeceleration * 2 * ds);
                if (velocity >= states[j].maxVelocity) break;     
                states[j].maxVelocity = velocity;
                
                double acceleration = ((states[j].maxVelocity * states[j].maxVelocity) - (states[j + 1].maxVelocity * states[j + 1].maxVelocity)) / (2 * ds);
                if (states[j].maxDeceleration > acceleration + kEpsilon) {
                    states[j + 1].maxDeceleration = states[j].maxDeceleration;
                } else {
                    states[j + 1].maxDeceleration = acceleration;
                    break;
                }
            }
        }

        double time = 0;
        double distance = 0;
        double velocity = 0;

        for (size_t i = 0; i < states.size(); i++) {
            double ds = states[i].distance - ds;
            double acceleration = 0;
            double dt = 0;

            if (i > 0) {
                acceleration = ((states[i].maxVelocity * states[i].maxVelocity) - (velocity * velocity)) / (2 * ds);
                trajectory[i - 1].acceleration = acceleration;

                if (std::abs(acceleration) > kEpsilon) {
                    dt = (states[i].maxVelocity - velocity) / acceleration;
                } else if (std::abs(velocity) > kEpsilon) {
                    dt = ds / velocity;
                }
            }

            velocity = states[i].maxVelocity;
            distance = states[i].distance;
            time += dt;

            Vector2D position = path.getPositionAt(states[i].t);
            if (position.x < kEpsilon) position.x = 0;
            if (position.y < kEpsilon) position.y = 0;
            trajectory.emplace_back(State(states[i].t, time, distance, Pose(position.x, position.y, path.getThetaAt(states[i].t)), velocity, acceleration, path.getCurvatureAt(states[i].t)));

        }
        duration = trajectory.back().time;
    }

    static double lerp(double start_value, double end_value, double t) {
        return start_value + (end_value - start_value) * t;
    }

    State interpolate(const State& prev_state, const State& end_state, double i) {
        double new_t = lerp(prev_state.t, end_state.t, i);
        double new_time = lerp(prev_state.time, end_state.time, i);
        double delta_t = new_time - prev_state.time;

        if (delta_t < 0) {
            return interpolate(end_state, prev_state, 1 - i);
        }

        double new_v = prev_state.velocity + (prev_state.acceleration * delta_t);
        double new_s = prev_state.velocity * delta_t + 0.5 * prev_state.acceleration * delta_t * delta_t;

        double interpolation_frac = new_s / std::sqrt(std::pow(prev_state.pose.x - end_state.pose.x, 2) + std::pow(prev_state.pose.y - end_state.pose.y, 2));
        auto new_pos = Pose::lerp(prev_state.pose, end_state.pose, interpolation_frac);
        Pose new_pose(new_pos.x, new_pos.y, path.getThetaAt(new_t));
        double new_curvature = lerp(prev_state.curvature, end_state.curvature, interpolation_frac);

        return State(new_t, new_time, prev_state.distance + new_s, new_pose, new_v, prev_state.acceleration, new_curvature);
    }

    State sample(double time) {
        if (time <= trajectory[0].time) {
            return trajectory[0];
        }

        if (time >= duration) {
            return trajectory.back();
        }

        size_t low = 1;
        size_t high = trajectory.size() - 1;

        while (low != high) {
            size_t mid = (low + high) / 2;
            if (trajectory[mid].time < time) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        State sample = trajectory[low];
        State prev_sample = trajectory[low - 1];

        if (std::abs(sample.time - prev_sample.time) < 1e-9) {
            return sample;
        }

        return interpolate(prev_sample, sample, (time - prev_sample.time) / (sample.time - prev_sample.time));
    }
*/

//================================================



// #pragma once
// #include <cmath>
// #include <vector>
// #include "Pose.hpp"
// #include "Vector2D.hpp"
// #include "Constraints.hpp"
// #include "QuinticHermiteSplinePath.hpp"

// class Trajectory {
// public:
//     static constexpr double kEpsilon = 1e-6;
//     std::vector<State> trajectory;
//     double duration;
//     QuinticHermiteSplinePath splinePath;

//     Trajectory(QuinticHermiteSplinePath& splinePath, Constraints& constraints, double initialVelocity, double finalVelocity, double resolution = 10) : splinePath(splinePath) {
//         std::vector<double> evenlySpacedTs = splinePath.getEvenlySpacedT(static_cast<int>(resolution * splinePath.totalLength));
//         std::vector<ConstrainedState> states;

//         for (size_t i = 0; i < evenlySpacedTs.size(); ++i) {
//             double t = evenlySpacedTs[i];
//             states.emplace_back(t, 0, 0, 0, 0);

//             double deltaDistance = 0;           
//             if (t > 0) {
//                 deltaDistance = splinePath.getLengthBetween(states[i - 1].t, t);
//                 states[i].distance = states[i-1].distance + deltaDistance;
//             } else {
//                 states[i].maxVelocity = initialVelocity;
//                 states[i].maxDeceleration = constraints.maxDeceleration;
//                 states[i].maxAcceleration = constraints.maxAcceleration;
//                 continue;
//             }

//             while (true) {
//                 states[i].maxDeceleration = constraints.maxDeceleration;
//                 states[i].maxAcceleration = constraints.maxAcceleration;
               
//                 double curvature = splinePath.getCurvatureAt(t);
//                 double velocity = std::sqrt(states[i - 1].maxVelocity * states[i -1].maxVelocity + states[i-1].maxAcceleration * 2 * deltaDistance);
//                 states[i].maxVelocity = std::min(constraints.maxVelocity / (1 + constraints.trackWidth / 2.0 * std::abs(curvature)), velocity);
                
//                 if (std::abs(curvature) > kEpsilon) {
//                     states[i].maxVelocity = std::min(std::sqrt(constraints.maxCentripetalAcceleration / std::abs(curvature)), states[i].maxVelocity);
//                 }
                
//                 double acceleration = ((states[i].maxVelocity * states[i].maxVelocity) - (states[i - 1].maxVelocity * states[i - 1].maxVelocity)) / (2 * deltaDistance);
                
//                 if (states[i].maxAcceleration < acceleration - kEpsilon) {

//                     states[i - 1].maxAcceleration = states[i].maxAcceleration;
//                 } else {
//                     if (acceleration > states[i - 1].maxDeceleration) {
//                         states[i - 1].maxAcceleration = acceleration;
//                     }
//                     break;
//                 }
//             }
//         }

//         for (size_t i = evenlySpacedTs.size(); i > 0; --i) {
//             size_t j = i - 1;
            
//             double deltaDistance = 0;
//             if (i < evenlySpacedTs.size()) {
//                 deltaDistance = states[j].distance - states[j + 1].distance;
//             } else {
//                 states[j].maxVelocity = finalVelocity;
//                 continue;
//             }

//             while (true) {
//                 double velocity = std::sqrt(states[j + 1].maxVelocity * states[j + 1].maxVelocity + states[j + 1].maxDeceleration * 2 * deltaDistance);
//                 if (velocity >= states[j].maxVelocity) break;     
//                 states[j].maxVelocity = velocity;
                
//                 double acceleration = ((states[j].maxVelocity * states[j].maxVelocity) - (states[j + 1].maxVelocity * states[j + 1].maxVelocity)) / (2 * deltaDistance);
//                 if (states[j].maxDeceleration > acceleration + kEpsilon) {
//                     states[j + 1].maxDeceleration = states[j].maxDeceleration;
//                 } else {
//                     states[j + 1].maxDeceleration = acceleration;
//                     break;
//                 }
//             }
//         }

//         double time = 0;
//         double distance = 0;
//         double velocity = 0;

//         for (size_t i = 0; i < states.size(); i++) {
//             double deltaDistance = states[i].distance - deltaDistance;
//             double acceleration = 0;
//             double deltaTime = 0;

//             if (i > 0) {
//                 acceleration = ((states[i].maxVelocity * states[i].maxVelocity) - (velocity * velocity)) / (2 * deltaDistance);
//                 trajectory[i - 1].acceleration = acceleration;

//                 if (std::abs(acceleration) > kEpsilon) {
//                     deltaTime = (states[i].maxVelocity - velocity) / acceleration;
//                 } else if (std::abs(velocity) > kEpsilon) {
//                     deltaTime = deltaDistance / velocity;
//                 }
//             }

//             velocity = states[i].maxVelocity;
//             distance = states[i].distance;
//             time += deltaTime;

//             Vector2D position = splinePath.getPositionAt(states[i].t);
//             trajectory.emplace_back(State(states[i].t, time, distance, Pose(position.x, position.y, splinePath.getThetaAt(states[i].t) * 180.0 / M_PI), velocity, acceleration, splinePath.getCurvatureAt(states[i].t)));

//         }
//         duration = trajectory.back().time;
//     }

//     static double lerp(double start_value, double end_value, double t) {
//         return start_value + (end_value - start_value) * t;
//     }

//     State interpolate(const State& prev_state, const State& end_state, double i) {
//         double new_t = lerp(prev_state.t, end_state.t, i);
//         double new_time = lerp(prev_state.time, end_state.time, i);
//         double delta_t = new_time - prev_state.time;

//         if (delta_t < 0) {
//             return interpolate(end_state, prev_state, 1 - i);
//         }

//         double new_v = prev_state.velocity + (prev_state.acceleration * delta_t);
//         double new_s = prev_state.velocity * delta_t + 0.5 * prev_state.acceleration * delta_t * delta_t;

//         double interpolation_frac = new_s / std::sqrt(std::pow(prev_state.pose.x - end_state.pose.x, 2) + std::pow(prev_state.pose.y - end_state.pose.y, 2));
//         auto new_pos = Pose::lerp(prev_state.pose, end_state.pose, interpolation_frac);
//         Pose new_pose(new_pos.x, new_pos.y, splinePath.getThetaAt(new_t) * 180 / M_PI);
//         double new_curvature = lerp(prev_state.curvature, end_state.curvature, interpolation_frac);

//         return State(new_t, new_time, prev_state.distance + new_s, new_pose, new_v, prev_state.acceleration, new_curvature);
//     }

//     State sample(double time) {
//         if (time <= trajectory[0].time) {
//             return trajectory[0];
//         }

//         if (time >= duration) {
//             return trajectory.back();
//         }

//         size_t low = 1;
//         size_t high = trajectory.size() - 1;

//         while (low != high) {
//             size_t mid = (low + high) / 2;
//             if (trajectory[mid].time < time) {
//                 low = mid + 1;
//             } else {
//                 high = mid;
//             }
//         }

//         State sample = trajectory[low];
//         State prev_sample = trajectory[low - 1];

//         if (std::abs(sample.time - prev_sample.time) < 1e-9) {
//             return sample;
//         }

//         return interpolate(prev_sample, sample, (time - prev_sample.time) / (sample.time - prev_sample.time));
//     }
// };