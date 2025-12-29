#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lemlib/chassis/chassis.hpp"
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/motors.h"
#include "autos.hpp"

void initialize() {
	odom_lift.toggle();

	pros::lcd::initialize();
	chassis.calibrate();
	chassis.setPose(0, 0, 0);
	// color_sort.set_led_pwm(100);
    pros::Task screen_task([&]() {
        while (true) {
            // print robot location to the brain screen
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 1, "X: %f", chassis.getPose().x);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 2, "Y: %f", chassis.getPose().y);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 3, "Theta: %f", chassis.getPose().theta);
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 4, "Park distance: %d", park.get());
			pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 5, "Hue: %f", color_sort.get_hue());
            // delay to save resources
            pros::delay(20);
        }
    });
}

bool parking = false;
const int COLOR_HOLD_TIME_MS = 15;
enum Color {
	RED,
	BLUE
};
volatile bool park_cancel = false;
pros::Task* parkTask = nullptr;

// volatile bool g_redSeen = false;
// volatile bool g_blueSeen = false;

void disabled() {}


void competition_initialize() {}

void autonomous() { 
	// chassis.setPose(0, 0, 0);
	// chassis.moveToPoint(0, 30, 100000000);
	// chassis.setPose(0, 0, 0);
	// chassis.turnToHeading(30, 5000);
	// chassis.turnToHeading(0, 4000, {.direction=lemlib::AngularDirection::CW_CLOCKWISE});
	// pros::delay(10000000);
	// solo_awp();
	// pros::delay(100000000000);
	// scraper.extend();
	// intake_bottom.move(-127);
	// pros::delay(50);
	// intake_middle.move(-127);
	// pros::delay(50);
	// intake_top.move(-127);
	// pros::delay(250);
	// // intake_bottom.move(127);
	// // intake_middle.move(127);
	// // // intake_top.move(-127);
	// // pros::delay(250);
	// intake_top.move_velocity(-65);
	// intake_middle.move_velocity(75);
	// intake_bottom.move_velocity(600);
	// pros::delay(3750); //make 4 seconds	
	// intake_top.move(0);
	// pros::delay(100000000000000000);
	skills();
	// left_elims();
	// testing();
	// pros::delay(10000000000000000000);
	//skills();
	// blue_left();
	// right_elims();
	// chassis.setPose(-48.72, -4.56, 90);
    //chassis.turnToHeading(90, 100000);
	//chassis.waitUntilDone();
	// pros::delay(5000);
	// chassis.turnToHeading(0, 100000);
	// chassis.waitUntilDone();
	// blue_right();
	// chassis.setPose(0, 0, 0);
	// chassis.moveToPoint(0, 24, 100000);
	// pros::delay(10000);
	// chassis.turnToHeading(90, 2000);
	// pros::delay(2000000000);
	// testing();
	// blue_left();
	// skills();
	// solo_awp();
	// move_forward();
	// solo_awp2();
}

// void color_sort_task() {
//     uint32_t lastSeenRed = 0;
//     uint32_t lastSeenBlue = 0;

//     while (true) {
//         double hue = color_sort.get_hue();
//         uint32_t now = pros::millis();

//         if (hue < 30) {
//             lastSeenRed = now;
//         }
//         if (hue < 270 && hue > 180) {
//             lastSeenBlue = now;
//         }

//         g_redSeen  = (now - lastSeenRed)  < COLOR_HOLD_TIME_MS;
//         g_blueSeen = (now - lastSeenBlue) < COLOR_HOLD_TIME_MS;

//         pros::delay(5);
//     }
// }

// bool redColorSort() {
//     return g_redSeen;
// }

// bool blueColorSort() {
//     return g_blueSeen;
// }

// bool redColorSort() {
//     static int lastSeenRed = 0;
//     double hue = color_sort.get_hue();

//     if (hue < 30) {
//         lastSeenRed = pros::millis();
//         return true;
//     }

//     return (pros::millis() - lastSeenRed) < COLOR_HOLD_TIME_MS;
// }

// bool blueColorSort() {
//     static int lastSeenBlue = 0;
//     double hue = color_sort.get_hue();

//     if (hue < 270 && hue > 180) {
//         lastSeenBlue = pros::millis();
//         return true;
//     }

//     return (pros::millis() - lastSeenBlue) < COLOR_HOLD_TIME_MS;
// }



// void park_macro() {
// 	parking = true;
// 	while (park.get() > 30) {
// 		intake_bottom.move_velocity(-600);
// 		intake_middle.move_velocity(-200);
// 		intake_top.move_velocity(-200);
// 		pros::delay(10);
// 	}
// 	pros::delay(202); //162, 30
// 	intake_bottom.brake();
// 	intake_middle.brake();
// 	intake_top.brake();
// 	double_park.extend();
// 	parking = false;
// }

void park_macro() {
    parking = true;
    park_cancel = false;
    while (park.get() > 20 && !park_cancel) {
        intake_bottom.move_velocity(-200);
        intake_middle.move_velocity(-200);
        intake_top.move_velocity(-600);
        pros::delay(10);
    }
    if (park_cancel) {
        intake_bottom.brake();
        intake_middle.brake();
        intake_top.brake();
        parking = false;
        parkTask = nullptr;
        return;
    }
    pros::delay(750);
    intake_bottom.brake();
    intake_middle.brake();
    intake_top.brake();
    double_park.extend();

    parking = false;
    parkTask = nullptr;
}

pros::Controller controller(pros::E_CONTROLLER_MASTER);

void opcontrol() {
	// pros::Task colorTask(color_sort_task);

	left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	double deadzone = 7.5; // deadzone for joystick input
	bool r1_pressed = false;
	bool r2_pressed = false;
	enum Color color = RED;
	
	bool x=false;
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
            // if (color == BLUE) {
            //     if (redColorSort()) {
            //         intake_top.move_velocity(-600);
            //     } else {
            //         intake_top.move_velocity(600);
            //     }
            // } else if (color == RED) {
            //     if (blueColorSort()) {
            //         intake_top.move_velocity(-600);
            //     } else {
            //         intake_top.move_velocity(600);
            //     }
            // }
	        intake_top.move_velocity(600);
            intake_middle.move_velocity(600);
            intake_bottom.move_velocity(600);
        } else if (r2_pressed) {
			intake_top.move_velocity(-600);
			intake_middle.move_velocity(-600);
			intake_bottom.move_velocity(-600);
		}
		if (r1_pressed && r2_pressed) {
			intake_top.move_velocity(-600);
			// intake_top.move_velocity(-50);
			// intake_middle.move(-127);
			// pros::delay(200);
			intake_middle.move_velocity(600);
			intake_bottom.move_velocity(600);
		}

		if (controller.get_digital_new_release(DIGITAL_R1)) {
			r1_pressed = false;
		}
		if (controller.get_digital_new_release(DIGITAL_R2)) {
			r2_pressed = false;
		}
		if (!r1_pressed && !r2_pressed && !parking) {
			intake_top.brake();
			intake_middle.brake();
			intake_bottom.brake();
		}

		if (controller.get_digital_new_press(DIGITAL_L1)) {
			scraper.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_L2)) {
			descore.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_A)) {
			hood.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_UP)) {
			middle_descore.toggle();
		}
		if (controller.get_digital_new_press(DIGITAL_B)) {
			odom_lift.toggle();
		}
		// if (controller.get_digital_new_press(DIGITAL_DOWN)) {
		// 	pros::Task park(park_macro);
		// 	// double_park.toggle();
		// }
		if (controller.get_digital_new_press(DIGITAL_DOWN)) {
			if (!parking) {
				park_cancel = false;
				parkTask = new pros::Task(park_macro);
			} else {
				park_cancel = true;
			}
		}
		if (controller.get_digital_new_press(DIGITAL_X)) {
            x = true;
        }
        if (x) {

            intake_top.move_velocity(-50);

            intake_middle.move_velocity(50);
            intake_bottom.move_velocity(600);
        }
		if (controller.get_digital_new_release(DIGITAL_X) ){
			x = false;
        }

		// if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
		// 	autonomous();
		// 	break;
		// }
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