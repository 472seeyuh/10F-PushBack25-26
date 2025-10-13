#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "autos.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
// #include "helpers.cpp" // IWYU pragma: keep

void blue_right() {
	//hello
	int startTime=pros::millis();
    chassis.setPose(45.5, 8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);
	hood.set_value(true);
	chassis.moveToPose(8.5, 40, 355, 2500, {.lead=0.45, .maxSpeed=67});
	chassis.waitUntilDone(); // first turn  picks up 3 balls

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(14, 27, 700, {.forwards=false});
	chassis.waitUntilDone(); // intakes 2 more balls under the long goal and moves backward before turning to the match loading thing
	hood.set_value(false);
	intake_top.move(127);
	chassis.turnToPoint(43, 45, 400);
	chassis.moveToPose(50, 47, 90, 1800, {.lead=0.3, .maxSpeed=70});
	chassis.waitUntilDone();
	
	chassis.turnToPoint(67, 47, 300);
	chassis.waitUntilDone();
	chassis.moveToPoint(60, 46, 800, {.maxSpeed=127});
	chassis.waitUntilDone();

	pros::delay(500); //matchloading thingy

	chassis.moveToPoint(48, 47, 1000, {.forwards=false});// moving backwards
	chassis.waitUntilDone();
	scraper.set_value(false);
	chassis.turnToPoint(24, 47, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();


	chassis.moveToPoint(30, 48, 1000, {.maxSpeed=80});
	pros::delay(500);
	chassis.waitUntilDone();
	chassis.turnToHeading(270, 300);
	intake.move(-127);
	hood.set_value(true);
	intake.move(127); 
	// pros::delay(2000);
	// chassis.moveToPoint(25, 47, 500);
	// hood.set_value(false);
	// chassis.waitUntilDone();
	// chassis.moveToPoint(30, 47, 1000);
	// chassis.waitUntilDone();*/
}

void blue_left() {
	chassis.setPose(45.5, -8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);

	chassis.moveToPose(5, -39, 185, 2500, {.lead=0.45, .maxSpeed=67});
	chassis.waitUntilDone();

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(14, -27, 700, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(40, -48, 400);
	chassis.moveToPose(50, -49, 90, 1800, {.lead=0.3, .maxSpeed=70});
	chassis.waitUntilDone();

	chassis.turnToPoint(67, -49, 300);
	chassis.waitUntilDone();
	chassis.moveToPoint(57, -49, 800, {.maxSpeed=127});
	intake_top.move(127);
	chassis.waitUntilDone();

	pros::delay(550);

	chassis.moveToPoint(48, -48, 1000, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(24, -48, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();

	scraper.set_value(false);
	chassis.moveToPoint(30, -48, 1000, {.maxSpeed=80});
	pros::delay(500);
	intake_bottom.move(-127);
	chassis.waitUntilDone();
	chassis.turnToHeading(270, 300);
	hood.set_value(true);
	intake.move(127);
}

void red_right() {
	chassis.setPose(45.5, -8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);

	chassis.moveToPose(9.5, -38.5, 185, 2250, {.lead=0.45, .maxSpeed=90});
	chassis.waitUntilDone();

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(12, -27, 700, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(40, -48, 400);
	chassis.moveToPose(50, -48, 90, 1800, {.lead=0.2, .maxSpeed=67});
	chassis.waitUntilDone();

	chassis.turnToPoint(67, -48, 300);
	chassis.waitUntilDone();
	chassis.moveToPoint(57, -48, 800, {.maxSpeed=127});
	intake_top.move(127);
	chassis.waitUntilDone();

	pros::delay(500);

	chassis.moveToPoint(48, -48, 1000, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(24, -48, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();

	scraper.set_value(false);
	chassis.moveToPoint(30, -49, 1000, {.maxSpeed=80});
	pros::delay(500);
	intake_bottom.move(-127);
	chassis.waitUntilDone();
	hood.set_value(true);
	intake.move(127);
}

void red_left() {
	chassis.setPose(45.5, 8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);

	chassis.moveToPose(9.5, 38.5, 355, 2250, {.lead=0.45, .maxSpeed=90});
	chassis.waitUntilDone();

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(12, 27, 700, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(40, 48, 400);
	chassis.moveToPose(50, 48, 90, 1800, {.lead=0.2, .maxSpeed=67});
	chassis.waitUntilDone();

	chassis.turnToPoint(67, 48, 300);
	chassis.waitUntilDone();
	chassis.moveToPoint(57, 48, 800, {.maxSpeed=127});
	intake_top.move(127);
	chassis.waitUntilDone();
	// here is an example comment

	pros::delay(500);

	chassis.moveToPoint(48, 48, 1000, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToPoint(24, 48, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();

	scraper.set_value(false);
	chassis.moveToPoint(30, 49, 1000, {.maxSpeed=80});
	pros::delay(500);
	intake_bottom.move(-127);
	chassis.waitUntilDone();
	hood.set_value(true);
	intake.move(127);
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
