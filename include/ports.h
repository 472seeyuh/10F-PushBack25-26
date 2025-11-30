#pragma once
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep

extern lemlib::Chassis chassis;
extern pros::Controller controller;

extern pros::Motor intake_top; // motors not wired yet
extern pros::Motor intake_middle; // remember to reverse properly
extern pros::Motor intake_bottom;

extern pros::adi::Pneumatics scraper;
extern pros::adi::Pneumatics hood;
extern pros::adi::Pneumatics descoreRight;
extern pros::adi::Pneumatics descoreLeft;
extern pros::adi::Pneumatics piston5;
extern pros::adi::Pneumatics piston6;