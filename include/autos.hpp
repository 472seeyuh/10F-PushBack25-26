#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "testing/Primitives.hpp"
#include "ports.h"
#include "pros/rtos.hpp"
#include <atomic>
#include <memory>
// #include "testing/CubicBezier.hpp"
// #include "testing/Pose.hpp"

// extern lemlib::PID lateralPID;
// extern lemlib::PID angularPID;
// extern void follow(CubicBezier curve, bool forwards, float timeout);

// Global debug values for the carrot point
extern volatile double g_carrotX;
extern volatile double g_carrotY;
extern volatile double g_carrotT;
extern volatile bool   g_carrotValid;


extern void follow(const QuinticHermiteSpline& spline, int timeout, Params params = {});

// // motion state
// static std::atomic<bool> followRunning{false};
// static std::atomic<bool> followCancel{false};

// static pros::Task* followTask = nullptr;

// struct FollowJob {
//     QuinticHermiteSpline spline;
//     int timeout;
//     Params params;
// };

// static std::unique_ptr<FollowJob> followJob;


void right_elims();
void solo_awp_push();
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