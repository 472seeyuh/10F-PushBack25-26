#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "autonomous.h"
#include "autos.hpp"
#include "pros/motors.h"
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
	chassis.setPose(46.5, 7, 0);

	hood.set_value(false);
	scraper.set_value(false);

	chassis.moveToPoint(47.5, 45, 1100);
	chassis.waitUntilDone();
	hood.set_value(true);
	scraper.set_value(true);
	chassis.turnToPoint(67, 46, 650);
	chassis.waitUntilDone();
	
	intake_bottom.move(127);

	chassis.moveToPoint(61, 46, 800);
	chassis.waitUntilDone(); // till the matchloading thing

	pros::delay(240);

	//intake_top.move(127);
	chassis.moveToPoint(47.5, 47.5, 600, {.forwards=false}); // backs out
	chassis.waitUntilDone();
	scraper.set_value(false);
	//hood.set_value(true);
	intake_top.move(0);
	chassis.turnToPoint(25, 47, 1250, {.maxSpeed=67});
	chassis.waitUntilDone();

	chassis.moveToPoint(31, 46.9, 750);
	chassis.waitUntilDone();
	intake.move(0);
	chassis.turnToHeading(275, 300);
	//intake.move(-127);
	chassis.waitUntilDone();
	
	intake.move(127);

	pros::delay(1000);
	// starts to move backwards to get to the second goal
	chassis.moveToPoint(45, 47.5, 500, {.forwards=false});
	chassis.waitUntilDone();
	intake.move(0);
	intake_bottom.move(127);
	chassis.moveToPose(7.7, 11.6, 223, 2500, {.lead=0.6, .maxSpeed=67});
	/*intake.move(0);
	//chassis.turnToHeading(220, 400);
	chassis.waitUntilDone();
	intake_bottom.move(127);
	
	chassis.turnToPoint(9.9, 15.6, 1800, {.maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(220, 400);
	chassis.waitUntilDone();
	intake_bottom.move(-127);
	pros::delay(1100);
	intake.move(0);
/*	chassis.moveToPose(42, -42, 0, 1500, {.forwards=false, .maxSpeed=127});
	chassis.waitUntilDone();
	chassis.turnToPoint(0, 0, 400);
	chassis.waitUntilDone();
	intake.move(127);
	chassis.moveToPoint(14, -12.5, 1500, {.maxSpeed=100});
	chassis.waitUntilDone();*/
}

void red_solo_awp() {

}

void tester() {
	chassis.setPose(0, 0, 0);

	// left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	// right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	chassis.moveToPoint(0, 24, 10000);
	chassis.waitUntilDone();
}
