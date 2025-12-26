#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "testing/Primitives.hpp"
#include "ports.h"
// #include "helpers.cpp" // IWYU pragma: keep

extern lemlib::PID lateralPID;
extern lemlib::PID angularPID;

#pragma once
#include "main.h"
#include <atomic>

extern std::atomic<uint32_t> g_lastMotionMs;
extern std::atomic<uint32_t> g_lastMotionStartMs;
extern std::atomic<bool>     g_motionRunning;
extern char g_lastMotionName[32];

void setLastMotionName(const char* name);

template <typename Fn>
uint32_t timedMotion(const char* name, Fn&& fn) {
    setLastMotionName(name);

    const uint32_t start = pros::millis();
    g_lastMotionStartMs.store(start);
    g_motionRunning.store(true);

    fn();
    chassis.waitUntilDone();

    const uint32_t elapsed = pros::millis() - start;
    g_lastMotionMs.store(elapsed);
    g_motionRunning.store(false);
    return elapsed;
}

inline uint32_t moveToPointTimed(float x, float y, uint32_t timeout, lemlib::MoveToPointParams p = {}) {
    return timedMotion("moveToPoint", [&] { chassis.moveToPoint(x, y, timeout, p); });
}

inline uint32_t moveToPoseTimed(float x, float y, float theta, uint32_t timeout, lemlib::MoveToPoseParams p = {}) {
    return timedMotion("moveToPose", [&] { chassis.moveToPose(x, y, theta, timeout, p); });
}

inline uint32_t turnToHeadingTimed(float heading, uint32_t timeout, lemlib::TurnToHeadingParams p = {}) {
    return timedMotion("turnToHeading", [&] { chassis.turnToHeading(heading, timeout, p); });
}

inline uint32_t turnToPointTimed(float x, float y, uint32_t timeout, lemlib::TurnToPointParams p = {}) {
    return timedMotion("turnToPoint", [&] { chassis.turnToPoint(x, y, timeout, p); });
}


extern void follow(const QuinticHermiteSpline& spline, int timeout, Params params = {});

void right_elims();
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