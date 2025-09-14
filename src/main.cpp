#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "helpers.cpp" // IWYU pragma: keep


void initialize() {
	pros::lcd::initialize();
	chassis.calibrate();
    pros::Task screen_task([&]() {
        while (true) {
            // print robot location to the brain screen
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // delay to save resources
            pros::delay(20);
        }
    });
}


void disabled() {}


void competition_initialize() {}

void autonomous() {
	chassis.setPose(0, 0, 0);
	chassis.turnToHeading(90, 100000);
	chassis.waitUntilDone();
}

void opcontrol() {
	pros::Controller controller(pros::E_CONTROLLER_MASTER);
	left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
/* 
	print_tracking_wheels(); */

	double deadzone = 7.5; // deadzone for joystick input

	while (true) {
		double fwd = controller.get_analog(ANALOG_LEFT_Y);
        double turn = pow(controller.get_analog(ANALOG_RIGHT_X), 3) / 10000;
        if (fabs(fwd) > deadzone || fabs(turn) > deadzone) {
			left_motors.move(fwd + turn);
			right_motors.move(fwd - turn);
        } else {
            left_motors.brake();
			right_motors.brake();
        }

		// other motor actions soon
		if(controller.get_digital_new_press(DIGITAL_R2)){
			if(controller.get_digital_new_press(DIGITAL_R1)) {
				intake_top.move(-127);
				intake_bottom.move(127);
			} else {
				intake_top.move(-127);
				intake_bottom.move(-127);
			}
		}
		if (controller.get_digital_new_press(DIGITAL_R1)) {
			if (controller.get_digital_new_press(DIGITAL_R2)) {
				intake_top.move(-127);
				intake_bottom.move(127);
			} else {
				intake_top.move(127);
				intake_bottom.move(127);
			}
		} else if (controller.get_digital_new_release(DIGITAL_R1) || controller.get_digital_new_release(DIGITAL_R2)) {
			intake_top.brake();
			intake_bottom.brake();
		}

		pros::delay(20);
	}
}
