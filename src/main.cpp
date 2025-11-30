#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "mp/Includes.hpp"

void initialize() {
	pros::lcd::initialize();
	chassis.calibrate();
	chassis.setPose(0, 0, imu.get_heading());
    pros::Task screen_task([&]() {
        while (true) {
            // print robot location to the brain screen
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 1, "X: %f", chassis.getPose().x);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 2, "Y: %f", chassis.getPose().y);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 3, "Theta: %f", chassis.getPose().theta);
            // delay to save resources
            pros::delay(20);
        }
    });
}


void disabled() {}


void competition_initialize() {}

void autonomous() {
	blue_left();
	// chassis.setPose(0, 0, imu.get_heading());
	// chassis.turnToHeading(90, 100000);
	// chassis.waitUntilDone();
	
}

void opcontrol() {
	left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	double deadzone = 7.5; // deadzone for joystick input
	bool r1_pressed = false;
	bool r2_pressed = false;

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

		if (controller.get_digital_new_press(DIGITAL_R1)) {
			r1_pressed = true;
		} 
		// if (controller.get_digital_new_press(DIGITAL_R2)) {
		// 	r2_pressed = true;
		// }

		if (r1_pressed) {
			// intake_top.move(127);
			// intake_middle.move(127);
			intake_bottom.move(127);
		} else if (r2_pressed) {
			intake_top.move(-127);
			intake_middle.move(-127);
			intake_bottom.move(-127);
		}
		if (r1_pressed && r2_pressed) {
			intake_top.move(-127);
			intake_middle.move(-127);
			intake_bottom.move(127);
		}

		if (controller.get_digital_new_release(DIGITAL_R1)) {
			r1_pressed = false;
		}
		// if (controller.get_digital_new_release(DIGITAL_R2)) {
		// 	r2_pressed = false;
		// }
		if (!r1_pressed && !r2_pressed) {
			intake_top.brake();
			intake_middle.brake();
			intake_bottom.brake();
		}

		// if (controller.get_digital_new_press(DIGITAL_LEFT)) {
		// 	scraper.toggle();
		// }
		// if (controller.get_digital_new_press(DIGITAL_UP)) {
		// 	hood.toggle();
		// }
		// if (controller.get_digital_new_press(DIGITAL_RIGHT)) {
		// 	descoreRight.toggle();
		// }
		// if (controller.get_digital_new_press(DIGITAL_DOWN)) {
		// 	descoreLeft.toggle();
		// }
		// if (controller.get_digital_new_press(DIGITAL_X)) {
		// 	piston5.toggle();
		// }
		// if (controller.get_digital_new_press(DIGITAL_Y)) {
		// 	piston6.toggle();
		// }

		pros::delay(10);
	}
}
