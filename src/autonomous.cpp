#include "autonomous.h"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"

// ===== MATCH AUTON =====

ASSET(path1_txt)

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
    // first three
    // raise top piston
    //intake_bottom.move(127);        
    // intake_top.move(127);
    // chassis.moveToPose(-20, -28, 140, 2000, {.minSpeed=72, .earlyExitRange=8});
    // // second three
    //chassis.moveToPose(-11, -37, 145, 2000);
    //chassis.waitUntilDone();
    //chassis.turnToHeading(168, 1000);
    // chassis.waitUntilDone();
    //chassis.moveToPose(-18, -50, 180, 2000);
    //chassis.waitUntilDone();
    //intake_top.move(127);
    // pros::delay(10000000);
    // lower bottom piston

    // pros::delay(1000);
    // pros::delay(10000000000);

    // back out
    //chassis.moveToPoint(-20, -35.5, 4000, {.forwards=false});
    //chassis.waitUntilDone();
    //chassis.turnToHeading(270, 1000);
    //chassis.waitUntilDone();
    // chassis.follow(path1_txt, 13, 4000);
    // corner
    // chassis.moveToPose(-54, -36.5, 228, 1500, {.minSpeed=80, .earlyExitRange=12});
    // chassis.waitUntilDone();
    //chassis.moveToPose(-75, -50.25, 270, 3000, {.lead=0.38});
    //chassis.waitUntilDone();
    //pros::delay(1000);
    //chassis.moveToPoint(-85, -46.45, 3000, {.minSpeed=80});
    //chassis.waitUntilDone();

   /*  
    pros::delay(1000);

    chassis.moveToPose(-65, -45, 270, 1000, {.forwards=false});
    chassis.waitUntilDone();
    pros::delay(2000);
    chassis.turnToPoint(-20, -45, 1000);
    chassis.waitUntilDone();
    chassis.moveToPose(-20, -45, 90, 2000);
     */
    // lift hood
}


