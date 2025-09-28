#include "autonomous.h"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"

// ===== MATCH AUTON =====


void right_awp() {
    chassis.setPose(0, 0, 90);
    lemlib::Pose start(-45, -8, 90);
    chassis.setPose(start);
    intake_bottom.move(127);
    chassis.moveToPose(-23.99, -19.739, 135, 1000);
    chassis.waitUntilDone();
    chassis.moveToPose(-10.035, -35.204, 180, 1000, {.lead=0.38});
    chassis.waitUntilDone();
    hood.set_value(true);
    chassis.moveToPoint(-10.035, -36.321, 500);
    chassis.waitUntilDone(); 
    scraper.set_value(true);
    pros::delay(250);
    chassis.moveToPose(-15.892, -18.94, 138, 2000, {.forwards=false});
    chassis.waitUntilDone();
    chassis.turnToHeading(270, 500);
    chassis.waitUntilDone();
    chassis.moveToPose(-45.86, -46.501, 270, 2000, {.lead=0.17});
    chassis.waitUntilDone();
    chassis.turnToPoint(-54.246, -46.501, 250);
    chassis.waitUntilDone();
    chassis.moveToPose(-54.246, -46.501, 270, 1000);
    chassis.waitUntilDone();
}


