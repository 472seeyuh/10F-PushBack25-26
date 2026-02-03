#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lemlib/chassis/chassis.hpp"
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/motors.h"
#include "autos.hpp"
// #include "testing/Primitives.hpp"


void initialize() {
	odom_lift.toggle();

	pros::lcd::initialize();
	chassis.calibrate();
	chassis.setPose(0, 0, 0);
	color_sort.set_led_pwm(100);
    pros::Task screen_task([&]() {
    while (true) {
        pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 1, "X: %f", chassis.getPose().x);
        pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 2, "Y: %f", chassis.getPose().y);
        pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 3, "Theta: %f", chassis.getPose().theta);
        // pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 4, "Park distance: %d", park.get());
        // pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 5, "Hue: %d", color_sort.get_proximity());

        // if (g_carrotValid) {
        //     pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 4, "Carrot X: %.2f", g_carrotX);
        //     pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 5, "Carrot Y: %.2f", g_carrotY);
        //     // or show t too if you want:
        //     pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 6, "t: %.2f", g_carrotT);
        // } else {
        //     pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 4, "Carrot: (inactive)");
        //     pros::screen::print(pros::E_TEXT_MEDIUM_CENTER, 5, " ");
        // }

        pros::delay(50);
    }
});

}


bool parking = false;
const int COLOR_HOLD_TIME_MS = 250;
enum Color {
	RED,
	BLUE
};
volatile bool park_cancel = false;
pros::Task* parkTask = nullptr;

volatile bool g_redSeen = false;
volatile bool g_blueSeen = false;
bool color_sort_on = false;

void disabled() {}


void competition_initialize() {}

void autonomous() { 
	// intake_top.move_velocity(-70);
	// intake_middle.move_velocity(60);
	// intake_bottom.move_velocity(600);
	// pros::delay(3200);
	// intake_top.move_velocity(0);
	// intake_middle.move_velocity(0);
	// intake_bottom.move_velocity(0);
	// move_forward();
	// right_auto();
	// chassis.setPose(0, 0, 0);
	// int scraperTime = 2000;
	// int time = pros::millis();
	// for (int i = 0; i <= 4; ++i) {
	// 	chassis.turnToHeading(275, 100);
	// 	chassis.waitUntilDone();
	// 	chassis.turnToHeading(265, 100);
	// 	chassis.waitUntilDone();
	// }
	// // chassis.cancelAllMotions();
	// descore.extend();
	// chassis.turnToHeading(20, 10000000000000000);
	// chassis.turnToHeading(45, 100000000000000000);
	// chassis.turnToHeading(90, 10000000000000000);
	// chassis.turnToHeading(135, 10000000000000000);

	// chassis.moveToPoint(0, 40, 10000000000000000);
	solo_awp_push();
	// eight_right();
	// skills();
	// testing();
	// four_right();
	// left_auto();
	// testing();
	// right_auto();
	// solo_awp();
	// skills();
	// solo_awp_push();
	// testing();
	// move_forward();
	// solo_awp2();
	// eight_left();
	// eight_left();
	// five_three_left();
}

void color_sort_task() {
    uint32_t lastSeenRed = 0;
    uint32_t lastSeenBlue = 0;

    while (true) {
        double hue = color_sort.get_hue();
        uint32_t now = pros::millis();

        if (hue < 30) {
            lastSeenRed = now;
        }
        if (hue < 270 && hue > 180) {
            lastSeenBlue = now;
        }

        g_redSeen  = (now - lastSeenRed)  <= COLOR_HOLD_TIME_MS;
        g_blueSeen = (now - lastSeenBlue) <= COLOR_HOLD_TIME_MS;

        pros::delay(5);
    }
}

// bool redColorSort() {
//     return g_redSeen;
// }

// bool blueColorSort() {
//     return g_blueSeen;
// }

bool redColorSort() {
    static int lastSeenRed = 0;
    double hue = color_sort.get_hue();

    if (hue < 30 && color_sort.get_proximity() >= 220) {
        lastSeenRed = pros::millis();
        return true;
    }

    return (pros::millis() - lastSeenRed) < COLOR_HOLD_TIME_MS;
}

bool blueColorSort() {
    static int lastSeenBlue = 0;
    double hue = color_sort.get_hue();

    if (hue < 270 && hue > 180 && color_sort.get_proximity() >= 220) {
        lastSeenBlue = pros::millis();
        return true;
    }

    return (pros::millis() - lastSeenBlue) < COLOR_HOLD_TIME_MS;
}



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
	intake_top.move(0);
	intake_middle.move(0);
	intake_bottom.move(0);
	// left_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
	// right_motors.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);

	double deadzone = 7.5; // deadzone for joystick input
	bool r1_pressed = false;
	bool r2_pressed = false;
	enum Color color = BLUE;
	const int R1_PRIME_MS = 250;
	bool r1_priming = false;
	uint32_t r1_prime_start = 0;

	bool x=false;
	// chassis.setPose(-40, 0, 90);
	// follow({
	// 	{-40, 0}, // P0
	// 	{23, 0},  // T0
	// 	{-5, 27}, // P1
	// 	{60, 27}  // T1
	// }, 5000, {.maxPower=80});
	// pros::delay(1000000000000000);
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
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
			if (hood.is_extended() && color_sort_on) {
				r1_priming = true;
				r1_prime_start = pros::millis();
			}
		}

		if (controller.get_digital_new_press(DIGITAL_R2)) {
			r2_pressed = true;
		}

		if (controller.get_digital_new_press(DIGITAL_RIGHT)) {
			color_sort_on = !color_sort_on;
			if (color_sort_on) controller.rumble("-");
			else controller.rumble("--");
		}
		
		if (r1_pressed) {
			if (r1_priming) {
				if ((pros::millis() - r1_prime_start) < R1_PRIME_MS) {
					intake_top.move_velocity(-600);
					intake_middle.move_velocity(-600);
					intake_bottom.move_velocity(-600);
				} else {
					r1_priming = false;
				}
			}
			if (!r1_priming) {
				intake_bottom.move_velocity(600);
				if (color == BLUE) {
					if (color_sort_on && redColorSort() && hood.is_extended()) {
						intake_top.move_velocity(-600);
						intake_middle.brake();
						controller.rumble(".");
					} else {
						intake_top.move_velocity(600);
						intake_middle.move_velocity(600);
					}
				} else if (color == RED) {
					if (color_sort_on && blueColorSort() && hood.is_extended()) {
						intake_top.move_velocity(-600);
						intake_middle.brake();
						controller.rumble(".");
					} else {
						intake_top.move_velocity(600);
						intake_middle.move_velocity(600);
					}
				}
			}
	        // intake_top.move_velocity(600);
            // intake_middle.move_velocity(600);
            // intake_bottom.move_velocity(600);
        } else if (r2_pressed) {
			intake_top.move_velocity(-600);
			intake_middle.move_velocity(-600);
			intake_bottom.move_velocity(-600);
		}
		if (r1_pressed && r2_pressed) {
			if (r2_pressed) r1_priming = false;

			intake_top.move_velocity(-600);
			// intake_top.move_velocity(-50);
			// intake_middle.move(-127);
			// pros::delay(200);
			intake_middle.move_velocity(600);
			intake_bottom.move_velocity(600);
		}

		if (controller.get_digital_new_release(DIGITAL_R1)) {
			r1_pressed = false;
			r1_priming = false;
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