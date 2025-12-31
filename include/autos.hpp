#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "testing/Primitives.hpp"
#include "ports.h"
// #include "helpers.cpp" // IWYU pragma: keep

extern lemlib::PID lateralPID;
extern lemlib::PID angularPID;

extern void follow(const QuinticHermiteSpline& spline, int timeout, Params params = {});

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