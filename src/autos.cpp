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
	chassis.moveToPose(8.5, 41, 355, 2500, {.lead=0.4, .maxSpeed=67});
	chassis.waitUntilDone(); // first turn picks up 3 balls & intakes 2 more balls under the long goal and moves backward before turning to the match loading thing

	scraper.set_value(true);
	pros::delay(500);
	chassis.moveToPoint(12, 27, 700, {.forwards=false});
	chassis.waitUntilDone(); 
	hood.set_value(false);
	intake_bottom.move(127);
	chassis.turnToPoint(43, 45, 400);
	chassis.moveToPose(50, 47, 90, 1800, {.lead=0.3, .maxSpeed=70});
	//intake.move(-127);
	pros::delay(200);
	//intake.move(127);
	chassis.waitUntilDone();
	
	chassis.turnToPoint(67, 47, 300);
	chassis.waitUntilDone();
	intake_bottom.move(127);
	chassis.moveToPoint(60, 46, 1800, {.maxSpeed=100});
	chassis.waitUntilDone();

	// pros::delay(800); //matchloading thingy

	chassis.moveToPoint(61, 47, 200);
	chassis.waitUntilDone();
	chassis.moveToPoint(48, 47, 1000, {.forwards=false});// moving backwards

	scraper.set_value(false);
	chassis.waitUntilDone();
	chassis.turnToPoint(24, 47, 1250, {.maxSpeed=67});
	intake.move(0);
	chassis.waitUntilDone();

	chassis.moveToPose(33.4, 48, 270, 1000, {.maxSpeed=127});
	pros::delay(500);
	chassis.waitUntilDone();
//	chassis.turnToHeading(270, 300);
	pros::delay(500);
	intake.move(-127);
	hood.set_value(true);
	intake.move(127); 
	pros::delay(2000);
	/*chassis.moveToPoint(40, 48, 250, {.forwards=false, .minSpeed=110});
	chassis.waitUntilDone();
	chassis.moveToPoint(30, 48, 1000, {.minSpeed=110});
	chassis.waitUntilDone();*/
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

	chassis.moveToPose(34, -48, 270, 1000, {.maxSpeed=80});
	pros::delay(700);
	intake.move(-127);
	chassis.waitUntilDone();
	hood.set_value(true);
	intake.move(127);
	pros::delay(2500);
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
	// starting pos at at 46.5, 9
	chassis.setPose(46.5, 9, 0);

	hood.set_value(false);
	scraper.set_value(false);

	chassis.moveToPoint(46, 35, 575, {.maxSpeed=100});
	chassis.waitUntilDone();
	chassis.moveToPoint(46, 44, 625, {.maxSpeed=67});
	chassis.waitUntilDone();
	scraper.set_value(true);
	intake_bottom.move(127);
	chassis.turnToPoint(55, 45, 650, {.maxSpeed=80});
	chassis.waitUntilDone();
	
	chassis.moveToPoint(62, 45, 1800, {.maxSpeed=127});
	chassis.waitUntilDone(); // till the matchloading thing

	// pros::delay(500);

	chassis.moveToPoint(60, 47, 150);
	chassis.waitUntilDone();
	chassis.moveToPoint(47.5, 46.25, 600, {.forwards=false,.maxSpeed=100}); // backs out
	scraper.set_value(false);
	chassis.waitUntilDone();
	intake_top.move(50);
	chassis.setPose(47.5, 47.5, imu.get_heading());

	chassis.turnToPoint(30, 47.5, 1000, {.maxSpeed=80});
	chassis.waitUntilDone();

	chassis.moveToPoint(31, 49.5, 800);
	scraper.set_value(false);
	pros::delay(600);
	hood.set_value(true);
	intake.move(127);
	chassis.waitUntilDone();
	chassis.setPose(31.5, 47.5, imu.get_heading());

	pros::delay(900);
	intake.move(0);
	// chassis.setPose(30, 48.75, -90);
	// starts to move backwards to get to the second goal
	chassis.moveToPoint(45, 47.5, 500, {.forwards=false, .maxSpeed=127});
	chassis.waitUntilDone();
	intake_bottom.move(127);
	chassis.turnToHeading(225, 250);
	chassis.waitUntilDone();
	chassis.moveToPose(16.5, 22.5, 225, 1700, {.lead=0.6, .maxSpeed=80}); // to the second goal
	pros::delay(850);
	scraper.set_value(true);
	pros::delay(600);
	scraper.set_value(false);
	chassis.waitUntilDone();

	chassis.moveToPoint(9.5, 15.5, 800, {.maxSpeed=50});
	scraper.set_value(false);
	chassis.waitUntilDone();

	intake.move(-127);
	pros::delay(1000);
	intake.move(0);



	// // go Point A
	// chassis.moveToPoint(25, 13, 300, {.forwards=false, .maxSpeed=127});
	// chassis.waitUntilDone();
	// intake.move(0);
	
	// // point b
	
	// chassis.moveToPose(39, -39, -20, 1400, {.forwards=false, .lead=0.65, .maxSpeed=127});
	// chassis.waitUntilDone();
	
	// // chassis.setPose(43,-43,-20);
	// intake_bottom.move(127);

	
	// // chassis.moveToPose(25, -39.2, -47, 1800, {.maxSpeed=80});
	// // chassis.waitUntilDone();
	// // chassis.turnToHeading(130,800);

	// intake_bottom.move(127);
	// chassis.moveToPose(10, -15, 315, 2000, {.maxSpeed=90});
	// // chassis.moveToPoint(11, -13, 2000,{.forwards=true,.maxSpeed=80});
	// pros::delay(1250);
	// intake_top.move(90);
	// chassis.waitUntilDone();
}

void red_solo_awp() {
chassis.setPose(-46.5, -7, 180);

	hood.set_value(false);
	scraper.set_value(false);

	chassis.moveToPoint(-46, -44.5, 1100, {.maxSpeed=100});
	chassis.waitUntilDone();
	hood.set_value(true);
	scraper.set_value(true);
	intake_bottom.move(127);
	chassis.turnToPoint(-55, -45.75, 650, {.maxSpeed=80});
	chassis.waitUntilDone();
	
	

	chassis.moveToPose(-57, -45.75, 270,1500, {.maxSpeed=50});

	
	chassis.waitUntilDone(); // till the matchloading thing

	//pros::delay(2000);

	chassis.moveToPoint(-47.5, -46.25, 600, {.forwards=false,.maxSpeed=100}); // backs out
	chassis.waitUntilDone();
	scraper.set_value(false);
	intake_top.move(0);
	chassis.turnToPoint(-25, -46.75, 1100, {.maxSpeed=75});
	chassis.waitUntilDone();
	//intake_top.move(127);
	chassis.moveToPose(-30, -48.75,90,750);
	chassis.waitUntilDone();
	intake.move(127);
	pros::delay(1050);
	intake.move(0);
	chassis.setPose(-30,-48.75,90);
	// starts to move backwards to get to the second goal
	chassis.moveToPoint(-45, -47.5, 500, {.forwards=false, .maxSpeed=67});
	chassis.waitUntilDone();
	intake_bottom.move(127);
	chassis.moveToPose(-9, -15, 49, 1600, {.lead=0.6, .maxSpeed=60});// to the second goal
	chassis.waitUntilDone();
	intake_bottom.move(-127);
	pros::delay(1000);
// go Point A
	chassis.moveToPoint(-25, -13, 300, {.forwards=false, .maxSpeed=67});
	chassis.waitUntilDone();
	intake.move(0);
	
	// point b
	
	chassis.moveToPose(-43, 43, 160, 1800, {.forwards=false, .lead=0.65, .maxSpeed=70});
	chassis.waitUntilDone();
	
	chassis.setPose(-43,43,160);
	intake_bottom.move(127);

	
	chassis.moveToPose(-25,39.2,133,1800, {.maxSpeed=115});
	chassis.waitUntilDone();
	chassis.turnToHeading(310,800);
	
	chassis.moveToPoint(-14,30.2,1800,{.forwards=false,.maxSpeed=75});
	chassis.waitUntilDone();
	intake_bottom.move(127);
	intake_top.move(-127);
	

 	/*
	intake_top.move(0);
	chassis.turnToPoint(25, 46.75, 1100, {.maxSpeed=67});
	chassis.waitUntilDone();

	chassis.moveToPose(30, 48.75,-90,750);
	chassis.waitUntilDone();
	// intake.move(0);
	// chassis.turnToHeading(275, 300);
	// intake.move(-127);
	// chassis.waitUntilDone();
	
	intake.move(127);

	pros::delay(1000);
	intake.move(0);
	// starts to move backwards to get to the second goal
	chassis.moveToPoint(45, 47.5, 500, {.forwards=false});
	chassis.waitUntilDone();
	intake_bottom.move(127);
	chassis.moveToPose(13, 13, -136, 1600, {.lead=0.6, .maxSpeed=67});// to the second goal
	chassis.waitUntilDone();
	/*2ND GOAL
	intake_bottom.move(-127);
	pros::delay(1000);

	chassis.moveToPoint(25, 13, 300, {.forwards=false});
	chassis.waitUntilDone();
	intake.move(0);
	chassis.moveToPose(43, -43, 340, 1800, {.forwards=false, .lead=0.65, .maxSpeed=127});
	chassis.waitUntilDone();
	//chassis.turnToPoint(0, 0, 400);
	chassis.waitUntilDone();
	//chassis.turnToHeading(132,400);
	hood.set_value(false);
	intake.move(127);
	chassis.moveToPoint(16, -18.6, 1500, { .maxSpeed=100});
	chassis.waitUntilDone();
	//chassis.turnToHeading(133,400);
	//chassis.waitUntilDone();
	chassis.moveToPose(12.4,-8.8,133,1800, {.forwards=false});
	intake_top.move(-127);
	intake_bottom.move(127);
	/*chassis.waitUntilDone();
	chassis.turnToHeading(136,400);
	chassis.waitUntilDone();
	chassis.moveToPoint(4.0,-6.8,1800
	intake_bottom.move(127);*/
}

void skills_auto() {
    chassis.setPose(45.5, 7.5, 270);

	intake.move(127);
	chassis.moveToPose(25, 24, 0, 2000, {.maxSpeed=67});
	pros::delay(1450);
	scraper.set_value(true);
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 200);
	chassis.waitUntilDone();
	chassis.moveToPose(50, 46, 90, 1500, {.lead=0.3, .maxSpeed=80});
	chassis.waitUntilDone();
	intake_top.move(0);
	intake_bottom.move(127);
	chassis.moveToPoint(60, 46, 750, {.maxSpeed=127});
	chassis.waitUntilDone(); // till the matchloading thing

	pros::delay(1000);

	chassis.moveToPoint(60, 46, 500);
	chassis.waitUntilDone();
	chassis.moveToPoint(60, 46, 150);
	chassis.waitUntilDone();
	scraper.set_value(false);
	chassis.moveToPoint(45, 47.5, 800, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToPoint(30, 47.5, 1000, {.maxSpeed=80});
	chassis.waitUntilDone();
	chassis.moveToPoint(30, 47.5, 800);
	chassis.waitUntilDone();
	hood.set_value(true);
	intake.move(127);
	pros::delay(2000);
	intake.move(0);
	// chassis.setPose(31.5, 47.5, imu.get_heading());
	chassis.moveToPoint(45, 47.5, 900, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToHeading(135, 800);
	chassis.waitUntilDone();
	intake.move(127);
	chassis.moveToPose(63, -1, 180, 2000, {.minSpeed=110});
	chassis.waitUntilDone();
	pros::delay(3000);
	intake.move(0);

	// chassis.waitUntilDone();
	// chassis.moveToPose(24, -24, 180, 2500);
	// chassis.waitUntilDone();
	// chassis.moveToPose(59, -47.5, 90, 2000);
	// chassis.waitUntilDone();

	// chassis.moveToPoint(45, -47.5, 800, {.forwards=false});
	// chassis.waitUntilDone();
	// chassis.turnToPoint(30, -47.5, 1000, {.maxSpeed=80});
	// chassis.waitUntilDone();
	// chassis.moveToPoint(30, -47.5, 800);
	// chassis.waitUntilDone();
	// chassis.moveToPoint(45, -47.5, 800, {.forwards=false});
	// chassis.waitUntilDone();
	// chassis.turnToHeading(0, 500);
	// chassis.waitUntilDone();

	// chassis.moveToPose(-59, -47.5, 270, 3000, {.lead=0.4});
	// chassis.waitUntilDone();

}

void new_solo_awp() {
	chassis.setPose(46.5, -5, 90);

	hood.set_value(false);
	scraper.set_value(false);

	chassis.moveToPoint(18, -5, 900, {.forwards=false});
	chassis.waitUntilDone();
	intake_top.move(-127);
	intake_bottom.move(127);
	pros::delay(200);
	
	chassis.moveToPoint(23.75, -5, 700);
	chassis.waitUntilDone();
	chassis.turnToPoint(31.5, 23.75, 700);
	chassis.waitUntilDone();
	
 	intake_bottom.move(127);
	intake_top.move(50);
	hood.set_value(false);
	chassis.moveToPoint(31.5, 23.75, 1250);
	pros::delay(600);
	scraper.set_value(true);
	chassis.waitUntilDone();
	chassis.setPose(23.75, 23.75, chassis.getPose().theta);

	chassis.turnToHeading(45, 500, {.maxSpeed=100});
	chassis.waitUntilDone();

	chassis.moveToPoint(13, 15, 650, {.forwards=false});
	chassis.waitUntilDone();
	intake_bottom.move(100);
	intake_top.move(-100);
	pros::delay(800);


	intake.move(0);
	chassis.moveToPose(47.5, 47.5, 90, 2000, {.lead=0.35, .maxSpeed=100});
	chassis.waitUntilDone();
	
	chassis.moveToPoint(63, 47.5, 1800, {.maxSpeed=85});
	intake.move(127);
	chassis.waitUntilDone();
	chassis.moveToPoint(66, 47.5, 150);
	chassis.waitUntilDone();
	chassis.moveToPoint(47.5, 47.5, 900, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(270, 1000, {.maxSpeed=100});
	scraper.set_value(false);
	chassis.waitUntilDone();

	chassis.moveToPoint(32, 47.5, 800, {.maxSpeed=110});
	pros::delay(600);
	hood.set_value(true);
	chassis.waitUntilDone();
}

void tester() {
	chassis.setPose(0, 0, 0);

	// left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	// right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	chassis.turnToHeading(90,2000);
	chassis.waitUntilDone();
}

void anti_jam() {
	bool can_move = true;
	while (true) {
		double velocity = abs(intake.get_actual_velocity());
		if (can_move && velocity <= 20) {
			intake.move(-127);
			pros::delay(150);
			intake.move(127);
			can_move = false;
		}
		if (velocity > 80) can_move = true;
		pros::delay(20);
	}
}

void color_sort_red() {
	
}

void color_sort_blue() {

}

void double_park_macro() {
	
}
