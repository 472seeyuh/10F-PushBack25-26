#pragma once
#define _USE_MATH_DEFINES
#include <cmath>

struct Point {
    double x, y;

    Point(double x, double y) : x(x), y(y) {}

    double magnitude() const {
        return std::sqrt(x * x + y * y);
    }

    double angle() const {
        return std::atan2(y, x);
    }
};

struct Pose {
    double x, y, theta;

    Pose(double x, double y, double theta) : x(x), y(y), theta(theta * M_PI / 180.0) {}
    Pose(Point point, double theta) : x(point.x), y(point.y), theta(theta * M_PI / 180.0) {}

    double distanceTo(const Pose& other) const {
        return std::sqrt((x - other.x) * (x - other.x) + (y - other.y) * (y - other.y));
    }

    static Point lerp(const Pose& pose0, const Pose& pose1, double t) {
        double times_x = (pose1.x - pose0.x) * t;
        double times_y = (pose1.y - pose0.y) * t;
        return {pose0.x + times_x, pose0.y + times_y};
    }
};

struct Knot {
    Pose pose;
    double magnitude;

    Knot(Pose pose, double magnitude) : pose(pose), magnitude(magnitude) {}
};

struct State {
    Pose pose;
    double velocity;
    double angularVelocity;
    double distance;
    double time;
    double t;

    State(Pose pose, double velocity, double angularVelocity, double distance, double time, double t)
        : pose(pose), velocity(velocity), angularVelocity(angularVelocity), distance(distance), time(time), t(t) {}
};

struct IntermediateState {
    double velocity;
    double distance;
    double t;
    double curvature;

    IntermediateState(double velocity, double distance, double t, double curvature)
        : velocity(velocity), distance(distance), t(t), curvature(curvature) {}
};

struct Constraints {
    double maxVelocity;
    double maxAcceleration;
    double maxDeceleration;
    double frictionCoefficient;
    double trackWidth;

    // technically none of these can be overriden as 0 but like when would you ever want them to be 0
    Constraints override(const Constraints& overrides) const {
        return {
            overrides.maxVelocity ? overrides.maxVelocity : maxVelocity,
            overrides.maxAcceleration ? overrides.maxAcceleration : maxAcceleration,
            overrides.maxDeceleration ? overrides.maxDeceleration : maxDeceleration,
            overrides.frictionCoefficient ? overrides.frictionCoefficient : frictionCoefficient,
            overrides.trackWidth ? overrides.trackWidth : trackWidth
        };
    }
};