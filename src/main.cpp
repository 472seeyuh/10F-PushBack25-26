#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "api.h"
#include "ports.h"
#include "autos.hpp"

void initialize() {
	odomLift.toggle();
	pros::lcd::initialize();
	lever_rotation.reset_position();
	chassis.calibrate();
	intakeLift.toggle();
    pros::Task screen_task([&]() {
		while (true) {
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 1, "X: %f", chassis.getPose().x);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 2, "Y: %f", chassis.getPose().y);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 3, "Theta: %f", chassis.getPose().theta);
			pros::delay(50);
		}
	});
}

void disabled() {}

void competition_initialize() {}

#include "lemlib/timer.hpp" // move to top later
void autonomous() { 
	// i actually hate this t
}

	void opcontrol() {
		chassis.setPose(0, 0, 270);
		intake.brake();
		double deadzone = 7.5; // deadzone for joystick input
		chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
		pros::Task lever_task(lever_task_fn);
		while (true) {
			double fwd = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
			double turn = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
			if (fabs(fwd) > deadzone || fabs(turn) > deadzone) {
				left_motors.move(fwd + turn);
				right_motors.move(fwd - turn);
			} else {
				left_motors.brake();
				right_motors.brake();
			}
			
			if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) lever_target = LEVER_TOP;
			else lever_target = LEVER_BOTTOM;
			
			if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) wing.toggle();
			if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) lift.toggle();
			if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) odomLift.toggle();
			if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)) scraper.toggle();
			if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) intakeLift.toggle();
			
			pros::delay(10);
		}
	}