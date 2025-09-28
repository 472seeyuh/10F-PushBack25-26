#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "autos.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
// #include "helpers.cpp" // IWYU pragma: keep

void blue_right() {
    chassis.setPose(66, 24, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake.move(127);
	chassis.moveToPoint(37, 24, 600);
	chassis.waitUntilDone();
	chassis.moveToPoint(22, 24, 850, {.maxSpeed=40});
	chassis.waitUntilDone();

	chassis.turnToPoint(10, 42, 500);

	chassis.moveToPoint(9, 35, 600);
	chassis.waitUntilDone();
	chassis.moveToPoint(10, 42, 2000, {.maxSpeed=40});
	chassis.waitUntilDone();

	// intake.move(0);
	// chassis.moveToPoint(18, 32, 800, {.forwards=false});
	// chassis.waitUntilDone();

	// chassis.turnToPoint(54, 45, 500);
	// chassis.waitUntilDone();
	
	// chassis.moveToPose(53, 48, 90, 2000, {.lead=0.7, .maxSpeed=80});
	// chassis.waitUntilDone();

	// intake.move(127);
	// scraper.set_value(false);
	// chassis.moveToPoint(59, 48, 1000);
	// chassis.waitUntilDone();

	// pros::delay(500);

	// intake.move(0);
	// chassis.moveToPoint(48, 48, 800, {.forwards=false});
	// chassis.waitUntilDone();

	// chassis.turnToPoint(24, 48, 1000);
	// chassis.waitUntilDone();

	// hood.set_value(false);
	// chassis.moveToPoint(26, 48, 1000);
	// pros::delay(500);
	// intake.move(127);
	// chassis.waitUntilDone();
}

void blue_left() {

}

void red_right() {

}

void red_left() {

}

void blue_solo_awp() {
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

void red_solo_awp() {

}
