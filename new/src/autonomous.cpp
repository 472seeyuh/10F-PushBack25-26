#include "autonomous.h"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"

// ===== MATCH AUTON =====

void right_awp() {
    lemlib::Pose start(-45, -8, 90);
    chassis.setPose(start);

    // first three
    intake_bottom.move(127);        
    intake_top.move(127);
    // chassis.moveToPose(-20, -28, 140, 2000, {.minSpeed=72, .earlyExitRange=8});
    // // second three
    chassis.moveToPose(-5, -45, 130, 4000);
    pros::delay(1000);
    pros::delay(10000000000);


    // back out
    chassis.moveToPose(-38, -29, 45, 2000, {.forwards=false});

    // corner
    chassis.moveToPose(-58, -47, 270, 2000);

    // score
    chassis.moveToPose(-29, -47, 90, 2000);
    chassis.waitUntilDone();
    
    // lift hood
}


