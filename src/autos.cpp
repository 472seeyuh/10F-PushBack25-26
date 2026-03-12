#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "api.h"
#include "autos.hpp"
#include <functional>

void solo_awp_counter() {
    pros::Task lever_task(lever_task_fn);

    chassis.setPose(-47, -7.5, 0);

    intake.move(127);
    chassis.moveToPoint(-47, 5, 500);
    chassis.waitUntilDone();
    chassis.moveToPoint(-47, -45.4, 1350, {.forwards=false});
    pros::delay(500);
    scraper.extend();
    chassis.waitUntilDone();
    chassis.turnToHeading(270, 450);
    chassis.waitUntilDone();
    chassis.moveToPoint(-60, -46.45, 1200, {.maxSpeed=80});
    chassis.waitUntilDone();
    // pros::delay(300);
    chassis.moveToPoint(-28, -47.15, 1800, {.forwards=false, .maxSpeed=80});
    chassis.waitUntil(20);
	hood.extend();
	scraper.retract();
	chassis.waitUntilDone();
    lever_target = LEVER_TOP;
	pros::delay(400);
    lever_target = LEVER_BOTTOM;
    pros::delay(300);
    lever_target = LEVER_TOP;
    pros::delay(300);
    // hood.extend();
    // move_intake(127);
    // scraper.retract();
    // chassis.waitUntilDone();
    // pros::delay(500);
	// intake.move(0);
    chassis.turnToPoint(-23.75, -22, 650);
    chassis.waitUntilDone();
	hood.retract();
    lever_target = LEVER_BOTTOM;
    chassis.moveToPoint(-23.75, -22, 700);
    pros::delay(350);
    scraper.extend();
    chassis.waitUntilDone();
    // pros::delay(300);


	// chassis.moveToPose(-11, -11.5, 315, 700);
    // chassis.moveToPoint(-10, -10, 700);
    // chassis.waitUntilDone();
    // move_intake(-110);
    // pros::delay(400);
	// move_intake(0);

    // chassis.moveToPoint(-24, -24, 700, {.forwards=false});
    // chassis.waitUntilDone();
    
    chassis.turnToPoint(-20, 24, 300);
    chassis.waitUntilDone();
    // move_intake(127);
    // hood.retract();
    scraper.retract();
    chassis.moveToPoint(-20, 25, 1300, {.maxSpeed=100});
    pros::delay(690);
    scraper.extend();
    chassis.waitUntilDone();
    // pros::delay(300);
    chassis.turnToHeading(315, 350);
    chassis.waitUntilDone();

    // chassis.moveToPoint(-8.5, 11.5, 800, {.forwards=false});
    // pros::delay(600);
    // move_intake(-127);
    // chassis.waitUntilDone();
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    // move_intake(-127, 127, 0);
	// pros::delay(500);

	// move_intake(-80, -80, 127);
	// chassis.moveToPoint(-46, 47.95, 1350, {.maxSpeed=100});
	// intake_top.move(127);
	// intake_middle.move(-127);
	// intake_bottom.move(127);
	// chassis.waitUntilDone();
	// left_motors.brake();
	// right_motors.brake();
	// move_intake(127);
	// float theta = (90 - chassis.getPose().theta) * M_PI / 180;
	// float y = 71 - ((right_distance.get_distance() - (1 * std::tan(theta))) * std::cos(theta - M_PI) / 25.4) - (3.75 * std::cos(theta - M_PI)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));
	// chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta); //first reset
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	// // chassis.turnToPoint(-58, 47.5, 500);
	// chassis.turnToHeading(270, 400);
	// chassis.waitUntilDone();
	// // pros::delay(10000000000000000000);
	// chassis.moveToPoint(-57, 47.7, 1100, {.maxSpeed=80});
	// chassis.waitUntilDone();
	// chassis.moveToPoint(-25, 47.85, 2000, {.forwards=false});
	// chassis.waitUntil(20);
	// hood.extend();
}
