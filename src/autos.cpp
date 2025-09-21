#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "autos.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "helpers.cpp" // IWYU pragma: keep

void blue_right() {
    chassis.setPose(60, 24, 270);

	stopper.set_value(true);
	matchloader.set_value(true);

	intake.move(127);
	chassis.moveToPoint(24, 24, 2000, {.maxSpeed=100});
	chassis.waitUntilDone();

	chassis.turnToPoint(8, 47, 500);

	chassis.moveToPoint(8, 47, 2000, {.maxSpeed=70});
	chassis.waitUntilDone();

	intake.move(0);
	chassis.moveToPoint(18, 32, 800, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(54, 45, 500);
	chassis.waitUntilDone();
	
	chassis.moveToPose(53, 48, 90, 2000, {.lead=0.7, .maxSpeed=80});
	chassis.waitUntilDone();

	intake.move(127);
	matchloader.set_value(false);
	chassis.moveToPoint(59, 48, 1000);
	chassis.waitUntilDone();

	pros::delay(500);

	intake.move(0);
	chassis.moveToPoint(48, 48, 800, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(24, 48, 1000);
	chassis.waitUntilDone();

	stopper.set_value(false);
	chassis.moveToPoint(26, 48, 1000);
	pros::delay(500);
	intake.move(127);
	chassis.waitUntilDone();
}

void blue_left() {

}

void red_right() {

}

void red_left() {

}

void blue_solo_awp() {

}

void red_solo_awp() {

}
