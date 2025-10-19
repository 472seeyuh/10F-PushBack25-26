#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "autos.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
// #include "helpers.cpp" // IWYU pragma: keep

void blue_right() {
	int startTime=pros::millis();
    chassis.setPose(45.5, 8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);
	hood.set_value(true);
	chassis.moveToPose(8.5, 40, 355, 2500, {.lead=0.45, .maxSpeed=67});
	chassis.waitUntilDone(); // first turn picks up 3 balls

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
}

void blue_left() {
	int startTime=pros::millis();
    chassis.setPose(49, -8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);
	hood.set_value(true);
	chassis.moveToPose(8, -40, 185, 2500, {.lead=0.45, .maxSpeed=67});
	chassis.waitUntilDone(); // first turn picks up 3 balls

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(18, -21, 1000, {.forwards=false});
	chassis.waitUntilDone(); // intakes 2 more balls under the long goal and moves backward before turning to the match loading thing
	hood.set_value(false);
	intake_top.move(127);
	chassis.turnToPoint(43, -45, 400);
	chassis.moveToPose(49, -48, 90, 1800, {.lead=0.3, .maxSpeed=70});
	chassis.waitUntilDone();
	
	chassis.turnToPoint(67, -50, 300);
	chassis.waitUntilDone();
	chassis.moveToPoint(59, -50, 800, {.maxSpeed=127});
	chassis.waitUntilDone();

	pros::delay(475); //matchloading thingy

	chassis.moveToPoint(48, -47, 1000, {.forwards=false});// moving backwards
	chassis.waitUntilDone();
	scraper.set_value(false);
	chassis.turnToPoint(24, -47, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();

	chassis.moveToPoint(34, -48.5, 1000, {.maxSpeed=80});
	pros::delay(700);
	intake.move(-127);
	chassis.waitUntilDone();
	hood.set_value(true);
	intake.move(127); 
}

void red_right() {
	int startTime=pros::millis();
    chassis.setPose(49, -8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);
	hood.set_value(true);
	chassis.moveToPose(8, -40, 185, 2500, {.lead=0.45, .maxSpeed=67});
	chassis.waitUntilDone(); // first turn picks up 3 balls

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(18, -21, 1000, {.forwards=false});
	chassis.waitUntilDone(); // intakes 2 more balls under the long goal and moves backward before turning to the match loading thing
	hood.set_value(false);
	intake_top.move(127);
	chassis.turnToPoint(43, -45, 400);
	chassis.moveToPose(49, -48, 90, 1800, {.lead=0.3, .maxSpeed=70});
	chassis.waitUntilDone();
	
	chassis.turnToPoint(67, -50, 300);
	chassis.waitUntilDone();
	chassis.moveToPoint(59, -50, 800, {.maxSpeed=127});
	chassis.waitUntilDone();

	pros::delay(475); //matchloading thingy

	chassis.moveToPoint(48, -47, 1000, {.forwards=false});// moving backwards
	chassis.waitUntilDone();
	scraper.set_value(false);
	chassis.turnToPoint(24, -47, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();

	chassis.moveToPoint(34, -48.5, 1000, {.maxSpeed=80});
	pros::delay(700);
	intake.move(-127);
	chassis.waitUntilDone();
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
	int startTime=pros::millis();
    chassis.setPose(45.5, 8, 270);

	hood.set_value(false);
	scraper.set_value(false);

	intake_bottom.move(127);
	hood.set_value(true);
	chassis.moveToPose(8.5, 40, 355, 2500, {.lead=0.45, .maxSpeed=67});
	chassis.waitUntilDone(); // first turn picks up 3 balls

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
}

void blue_solo_awp() {
}

void red_solo_awp() {

}
