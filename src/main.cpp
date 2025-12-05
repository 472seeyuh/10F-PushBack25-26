#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/motors.h"
#include "autos.hpp"

void initialize() {
	pros::lcd::initialize();
	chassis.calibrate();
	chassis.setPose(0, 0, 0);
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
	// blue_left();
	// solo_awp();
	// new_solo_awp();
}

void opcontrol() {
	pros::Controller controller(pros::E_CONTROLLER_MASTER);

	left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	double deadzone = 7.5; // deadzone for joystick input
	bool r1_pressed = false;
	bool r2_pressed = false;

	while (true) {
		double fwd = controller.get_analog(ANALOG_LEFT_Y);
        // double turn = pow(controller.get_analog(ANALOG_RIGHT_X), 3) / 10000;
		double turn = controller.get_analog(ANALOG_RIGHT_X);
        if (fabs(fwd) > deadzone || fabs(turn) > deadzone) {
			left_motors.move(fwd + turn);
			right_motors.move(fwd - turn);
        } else {
            left_motors.brake();
			right_motors.brake();
        }

		// other motor actions soon
		if (controller.get_digital_new_press(DIGITAL_R1)) {
			r1_pressed = true;
		} 
		if (controller.get_digital_new_press(DIGITAL_R2)) {
			r2_pressed = true;
		}

		if (r1_pressed) {
			intake_top.move(127);
			intake_middle.move(127);
			intake_bottom.move(127);
		} else if (r2_pressed) {
			intake_top.move(-127);
			intake_middle.move(-127);
			intake_bottom.move(-127);
		}
		if (r1_pressed && r2_pressed) {
			intake_top.move(-127);
			// intake_middle.move(-127);
			// pros::delay(200);
			intake_middle.move(127);
			intake_bottom.move(127);
		}

		if (controller.get_digital_new_release(DIGITAL_R1)) {
			r1_pressed = false;
		}
		if (controller.get_digital_new_release(DIGITAL_R2)) {
			r2_pressed = false;
		}
		if (!r1_pressed && !r2_pressed) {
			intake_top.brake();
			intake_middle.brake();
			intake_bottom.brake();
		}

		if (controller.get_digital_new_press(DIGITAL_L1)) {
			scraper.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_L2)) {
			hood.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_LEFT)) {
			descore.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_UP)) {
			middle_descore.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_RIGHT)) {
			odom_lift.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_DOWN)) {
			double_park.toggle();
		}
		// static bool is_scraper_down = false;
		// if(controller.get_digital_new_press(DIGITAL_L1)) {
		// 	is_scraper_down = !is_scraper_down;
		// 	scraper.set_value(is_scraper_down);
		// }
		// static bool is_hood_down=false;
		// if(controller.get_digital_new_press(DIGITAL_A)) {
		// 	is_hood_down = !is_hood_down;
		// 	hood.set_value(is_hood_down);
		// }
		// static bool is_descore_right_closed=false;
		// if(controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
		// 	is_descore_right_closed = !is_descore_right_closed;
		// 	descoreRight.set_value(is_descore_right_closed);
		// }
		// static bool is_descore_left_closed=false;
		// if(controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
		// 	is_descore_left_closed = !is_descore_left_closed;
		// 	descoreLeft.set_value(is_descore_left_closed);
		// }
		pros::delay(10);
	}
}