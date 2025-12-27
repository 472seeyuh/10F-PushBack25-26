#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "autos.hpp"
#include "pros/motors.h"
#include "testing/Follower.hpp"
#include "testing/Primitives.hpp"

void waitUntilRed(uint32_t timeout_ms = 5000) {
    uint32_t start = pros::millis();

    while (pros::millis() - start < timeout_ms) {
        double hue = color_sort.get_hue();

        if (hue < 30) { // red threshold
            break;
        }

        pros::delay(10);
    }
}

void waitUntilBlue(uint32_t timeout_ms = 5000) {
    uint32_t start = pros::millis();

    while (pros::millis() - start < timeout_ms) {
        double hue = color_sort.get_hue();

        if (hue > 180 && hue < 270) { // blue threshold
			break;
		}

        pros::delay(10);
    }
}

void blue_left() {
	chassis.setPose(45.419, -14.324, 270);
	// chassis.moveToPose(6.75, -39, 200, 2000, {.lead=0.38, .minSpeed=50});
	// 5.1, -38.3, 220
			// pros::delay(100000000000000000);

	chassis.moveToPoint(14, -24.5, 1000, {.maxSpeed=80, .earlyExitRange=20});

	intake_bottom.move(127);
	intake_middle.move(127);
	intake_top.move(127);
	chassis.waitUntilDone();
	scraper.extend();
	chassis.turnToPoint(3, -47, 500);
	chassis.waitUntilDone();
	scraper.retract();
	pros::delay(1000);
	chassis.moveToPoint(3, -47, 1000);
	// chassis.waitUntil(7);
	// scraper.retract();
	// chassis.moveToPose(7, -40, 219, 1500);
	chassis.waitUntilDone();
	pros::delay(250);
	scraper.extend();

	// pros::delay(100000000000000);
	// while (chassis.isInMotion() && chassis.getPose().y > -16) {
    //     pros::delay(10);
    // }
	// scraper.extend();
	// while (chassis.isInMotion() && chassis.getPose().y > -27) {
    //     pros::delay(10);
    // }
	// scraper.retract();
	// chassis.cancelMotion();
	// chassis.moveToPose(7.3, -39.3, 220, 3000);
	// pros::delay(250);
	// scraper.retract();
	// while (chassis.isInMotion() && chassis.getPose().y > -36) {
    //     pros::delay(10);
    // }
	// chassis.waitUntilDone();
	// pros::delay(250);
	// scraper.extend();
	// pros::delay(250);
	
	// pros::delay(10000000000000000);
	// 27, -17.5
	// 7.3, -39.3, 220
	// chassis.moveToPose(5, -41.757, 180, 4000, {.lead=0.30, .minSpeed=40});
	// odom_lift.extend();
    // chassis.setPose(44.5, -8, 270);
	// chassis.moveToPose(14, 29.5, 315, 2000);
	// chassis.moveToPose(16, 16, 45, 2000, {.forwards=false});
	
	// chassis.waitUntilDone();
	// pros::delay(250);
	// scraper.extend();
	// pros::delay(250);
	// intake_top.move(127);
    // chassis.moveToPose(5.75, -44.5, 180, 2000, {.lead=0.6, .maxSpeed=80});
	// pros::delay(1000000000000000);
	chassis.moveToPoint(16, -22, 1000, {.forwards=false});
	chassis.turnToHeading(135, 500);
	chassis.moveToPoint(8, -10, 900, {.forwards=false});
	chassis.waitUntilDone();
	intake_top.move(-80);
	pros::delay(1000);
	intake_top.move(127);
	chassis.moveToPoint(42, -46.25, 1100);
	chassis.turnToHeading(90, 750);
	chassis.moveToPoint(64, -49, 1250, {.maxSpeed=80});
	chassis.moveToPoint(28, -49, 2000, {.forwards=false, .maxSpeed=80});
	chassis.waitUntil(20);
	hood.extend();
	// chassis.turnToHeading(270, 1000, {.direction=lemlib::AngularDirection::CCW_COUNTERCLOCKWISE, .maxSpeed=80});
		// pros::delay(100000000000000000);

	chassis.moveToPoint(40, -49, 750);
	pros::delay(250);
	hood.retract();
	chassis.moveToPoint(20, -49, 1000, {.forwards=false});
	// chassis.swingToHeading(300, lemlib::DriveSide::LEFT, 1000);

	// chassis.moveToPoint(36, -37, 800);
	// chassis.turnToPoint(16.6, -41.1, 500, {.forwards=false});
	// // chassis.moveToPose(28, -39, 85, 1000, {.forwards=false});
	// chassis.moveToPose(16.6, -41.1, 83, 1750, {.forwards=false});
	chassis.waitUntilDone();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	// pros::delay(1000000000000000000);
	// scraper.extend();
	// intake_bottom.move(0);
	// intake_middle.move(0);
	// pros::delay(250);
	// pros::delay(10000000000);
	// chassis.moveToPose(9.2, -11.7, 135, 3000, {.forwards=false});
	// chassis.waitUntilDone();
	// hood.extend();
	// intake_top.move(-127);
	// intake_middle.move(127);

	// pros::delay(1000);
	// intake_top.move(127);
	// hood.retract();
	// chassis.moveToPose(20.6, 24.4, 225, 800, {.forwards=false});
	// chassis.turnToHeading(45, 900);
	// chassis.waitUntilDone();
	// intake_bottom.move(127);
	// scraper.extend();
    // chassis.moveToPose(54, -49, 90, 1900, {.lead=0.3});
	// chassis.moveToPose(70, -49, 90, 1100);
    // chassis.moveToPose(29, -49, 90, 1500, {.forwards = false, .maxSpeed=100});
	// chassis.waitUntilDone();
	// hood.extend();
	// chassis.moveToPose(35, -49, 90, 500);
	// chassis.moveToPose(28, -49, 90, 500, {.forwards = false, .minSpeed=80});
	// intake_bottom.move(127);
	// intake_middle.move(127);
	// intake_top.move(127);
	// odom_lift.toggle();
}

void right_elims() {
	chassis.setPose(45.419, 7.324, 270);
	chassis.moveToPose(6.34, 41.757, 0, 4000, {.lead=0.4, .maxSpeed=90});

}

QuinticHermitePath makeExamplePath() {
    // Vector2 P0(-4.80f,  -42.00f);
    // Vector2 T0(-4.56f,  -23.28f);

    // Vector2 P1(-34.56f, -37.92f);
    // Vector2 T1(-44.16f, -41.52f);

    // Vector2 P2(-29.76f, -47.04f);
    // Vector2 T2(-2.40f,  -47.52f);


	Vector2 P0(-48.72f,  -4.56f);
    Vector2 T0(-32.64f,  -4.56f);

    Vector2 P1(-6.48f, -39.60f);
    Vector2 T1(-6.48f, -55.44f);

    // Vector2 P2(-29.76f, -47.04f);
    // Vector2 T2(-2.40f,  -47.52f);

    std::vector<Vector2> positions = { P0, P1 };//, P2 };
    std::vector<Vector2> tangents  = { T0, T1 }; //, T2 };

    return QuinticHermitePath::fromNodes(positions, tangents);
}

void testing() {
    chassis.setPose(-4.8, -42.0, 0.0); // or whatever your starting pose is

    QuinticHermitePath path = makeExamplePath();

    FollowerSettings settings;
    settings.forwards                 = true;
    settings.loopDtMs                 = 10;
    settings.perMoveExtraMs           = 30;
    settings.maxTotalTimeMs           = 5000;
    // settings.endDistanceThreshold     = 1.0f;

    // tweak these:
    settings.carrotSettings.crossTrackGain        = 5.0f;
    settings.carrotSettings.maxCorrectionAngleRad = 100;//3.14159265f / 3.0f;

    // settings.moveParams.maxSpeed = 127;
    // settings.moveParams.minSpeed = 0;

    followQuinticHermitePath(path, chassis, settings);
}

Constraints constraints {
	.maxVelocity = 24.375 * M_PI,
	.maxAcceleration = 60,
	.maxDeceleration = 60,
	.frictionCoefficient = 0.3,
	.trackWidth = 10.75
};

// robot config stuff
double wheelDiameter = 3.25;
double gearRatio = 0.75;
double RPM = 60.0 / (wheelDiameter * M_PI * gearRatio);
double beta = 2.0;
double zeta = 0.7;

void follow(const Trajectory& trajectory, bool forwards = true) {
	double deltaTime = 0;
	double startTime = pros::millis() / 1000.0; // in seconds
	double currentTime = startTime;
	while (currentTime - startTime <= trajectory.duration) {      
		State state = trajectory.getStateAt(deltaTime);
		double leftVelocity = state.velocity - (state.angularVelocity * constraints.trackWidth * 0.5);
		double rightVelocity = state.velocity + (state.angularVelocity * constraints.trackWidth * 0.5);
		leftVelocity *= RPM;
		rightVelocity *= RPM;
		if (forwards) {
			left_motors.move_velocity(leftVelocity);
			right_motors.move_velocity(rightVelocity);
		} else {
			left_motors.move_velocity(-rightVelocity);
			right_motors.move_velocity(-leftVelocity);
		}
		pros::delay(10);
		currentTime = pros::millis() / 1000.0;
		deltaTime = currentTime - startTime;
	}
	left_motors.brake();
	right_motors.brake();
}

void followScraper(const Trajectory& trajectory, bool forwards = true) {
	double deltaTime = 0;
	double startTime = pros::millis() / 1000.0; // in seconds
	double currentTime = startTime;
	bool extended = false;
	while (currentTime - startTime <= trajectory.duration) {   
		if (!extended && currentTime - startTime >= 0.5) {
			scraper.extend();
		}
		State state = trajectory.getStateAt(deltaTime);
		double leftVelocity = state.velocity - (state.angularVelocity * constraints.trackWidth * 0.5);
		double rightVelocity = state.velocity + (state.angularVelocity * constraints.trackWidth * 0.5);
		leftVelocity *= RPM;
		rightVelocity *= RPM;
		if (forwards) {
			left_motors.move_velocity(leftVelocity);
			right_motors.move_velocity(rightVelocity);
		} else {
			left_motors.move_velocity(-rightVelocity);
			right_motors.move_velocity(-leftVelocity);
		}
		pros::delay(10);
		currentTime = pros::millis() / 1000.0;
		deltaTime = currentTime - startTime;
	}
	left_motors.brake();
	right_motors.brake();
}

// use 2-term taylor series centered at 0 to approximate when x is small since sin(x)/x at 0 is undefined
// we know from l'hopital or whatever tf it's spelled that limit as x approaches 0 of sinc(x) = 1
double sinc(double x) { 
	if (std::fabs(x) < 1e-9) {
		return 1.0 - 1.0 / 6.0 * x * x;
	} else {
		return std::sin(x) / x;
	}
}

double normalize(double angle) {
	angle = std::fmod(angle, 2 * M_PI);
	if (angle < -M_PI) {
		angle += 2 * M_PI;
	} else if (angle >= M_PI) {
		angle -= 2 * M_PI;
	}
	return angle;
}

void ramsete(const Trajectory& trajectory, bool forwards = true) {
	double deltaTime = 0;
	double startTime = pros::millis() / 1000.0; // in seconds
	double currentTime = startTime;
	while (currentTime - startTime <= trajectory.duration) {      
		State state = trajectory.getStateAt(deltaTime);
		lemlib::Pose pose = chassis.getPose();
		double x = pose.x / 39.3701; // meters
		double y = pose.y / 39.3701;
		double t = std::fmod(pose.theta, 360.0);
		if (!forwards) t = std::fmod(t + 180.0, 360.0);
		t = std::fmod(90.0 - t + 360.0, 360.0) * M_PI / 180.0;
		// double t = pose.theta;//std::fmod(90.0 - pose.theta + 360.0, 360.0) * M_PI / 180.0;
		double xd = state.pose.x / 39.3701;
		double yd = state.pose.y / 39.3701;
		double td = state.pose.theta;
		// if (fabs(td - t) > angular_threshold || (xd - x) > linear_threshold || (yd - y) > linear_threshold) {
		double vel = state.velocity / 39.3701; // meters per second
		double angVel = state.angularVelocity; // units cancel
		double ex = std::cos(t) * (xd - x) + std::sin(t) * (yd - y);
		double ey = -1 * std::sin(t) * (xd - x) + std::cos(t) * (yd - y);
		double et = normalize(td - t);

		double k = 2 * zeta * std::sqrt(angVel * angVel + ::beta * vel * vel);
		double rvel = vel * std::cos(et) + k * ex;
		double rAngVel = angVel + k * et + ::beta * vel * sinc(et) * ey;

		rvel *= 39.37; // convert to inches
		double leftVelocity = rvel - (constraints.trackWidth * rAngVel * 0.5);
		double rightVelocity = rvel + (constraints.trackWidth * rAngVel * 0.5);
		leftVelocity *= RPM;
		rightVelocity *= RPM;
		if (forwards) {
			left_motors.move_velocity(leftVelocity);
			right_motors.move_velocity(rightVelocity);
		} else {
			left_motors.move_velocity(-rightVelocity);
			right_motors.move_velocity(-leftVelocity);
		}
		pros::delay(10);		
		currentTime = pros::millis() / 1000.0;
		deltaTime = currentTime - startTime;
	}
	left_motors.brake();
	right_motors.brake(); 
}

// void solo_awp() {
//     chassis.setPose(44.5, 8, 0);
//     //lower scraper
// 	// scraper.extend();
//     intake_bottom.move(127);
// 	intake_middle.move(127);
// 	// intake_top.move(127);
//     followScraper(Trajectory({
//         {Pose(44.5, 8, 90), 30},
//         {Pose(58, 42, 355), 40}
//     }, constraints), true);
// 	// intake_bottom.move(127);
//     // chassis.moveToPose(44.5, 48, 0, 1000);
//     // chassis.turnToHeading(90, 1000);
//     chassis.moveToPose(70, chassis.getPose().y, 90, 1000);
//     chassis.moveToPose(30, 48, 90, 1100, {.forwards=false});
//     //raise hood
// 	// intake_bottom.move(127);

//     chassis.waitUntilDone();
// 	intake_top.move(127);
// 	hood.extend();
//     // intake_middle.move(127);
//     pros::delay(1000);
//     // intake_middle.move(0);
//     // intake_top.move(0);
//     //close hood
// 	intake_top.move(0);
// 	scraper.retract();
// 	intake_top.move(0);
// 	// chassis.moveToPoint(41, 41, 500);
// 	// chassis.waitUntilDone();
// 	// chassis.swingToHeading(180, lemlib::DriveSide::RIGHT, 900);
// 	// chassis.turnToHeading(220, 500);
// 	// ramsete(Trajectory({
//     //     {Pose(47, 39, 215), 90},
//     //     {Pose(20, -30, 270), 40}
//     // }, constraints), true);
// 	// pros::delay(1000000000000000);
//     chassis.swingToHeading(230, lemlib::DriveSide::RIGHT, 800);

//     // chassis.moveToPoint(40, 48, 1000);
//     // chassis.turnToHeading(230, 1000);
//     // chassis.moveToPose(20, 18, 225, 2000, {.lead=0.9});
// 	// 47, 39, 220

//     // chassis.moveToPose(34, 34, 225, 2000, {.lead=0.8});

//     chassis.moveToPose(23, -38, 180, 2200, {.lead=0.85, .minSpeed=60});
// 	chassis.waitUntilDone();
//     //lower scraper
// 	scraper.extend();
// 	pros::delay(100);
//     chassis.moveToPose(10.5, -10.5, 135, 1500, {.forwards=false});   
//     chassis.waitUntilDone();
//     // intake_middle.move(127);
// 	// intake_bottom.move(-127);
// 	// pros::delay(50);
// 	// intake_middle.move(-127);
// 	// pros::delay(50);
// 	// intake_top.move(-90);
// 	// pros::delay(50);
// 	intake_middle.move(127);
// 	intake_bottom.move(127);
// 	intake_top.move(-100);
// 	pros::delay(700);
// 	intake_middle.move(-127);
//     // intake_middle.move(0);
// 	// intake_middle.move(0);
// 	// intake_bottom.move(0);
// 	// pros::delay(50);
// 	// intake_top.move(-127);
// 	// intake_middle.move(-127);
// 	// intake_bottom.move(127);
// 	// chassis.moveToPose(56, -47, 90, 3000, {.lead=0.4, .minSpeed=80});
//     ramsete(Trajectory({
//         {Pose(9.5, -9.5, 315), 30},
//         {Pose(56, -38.5, 350), 65}
//     }, constraints), true); 
// 	hood.retract();
// 	intake_top.move(127);
// 	intake_middle.move(127);
// 	intake_bottom.move(127);
//     chassis.moveToPose(70, chassis.getPose().y, 90, 750);
//     // chassis.waitUntilDone();
//     // pros::delay(700);
//     // chassis.moveToPose(62, -46, 90, 1000);
//     chassis.moveToPose(30, -47.25, 90, 1000, {.forwards=false});
//     chassis.waitUntilDone();
// 	intake_bottom.move(0);
// 	intake_middle.move(0);
// 	hood.extend();
// 	pros::delay(100);
// 	intake_bottom.move(127);
// 	intake_middle.move(127);
//     // intake_middle.move(127);
//     // intake_top.move(127);
//     //lift odom
// 	odom_lift.toggle();
// }

void solo_awp2() {
    chassis.setPose(44.5, 8, 0);
    //lower scraper
	// scraper.extend();
    intake_bottom.move(127);
	intake_middle.move(127);
	// intake_top.move(127);
    followScraper(Trajectory({
        {Pose(44.5, 8, 90), 30},
        {Pose(58, 42, 355), 40}
    }, constraints), true);
	// intake_bottom.move(127);
    // chassis.moveToPose(44.5, 48, 0, 1000);
    // chassis.turnToHeading(90, 1000);
    chassis.moveToPose(70, chassis.getPose().y, 90, 1200);
    chassis.moveToPose(30, 48.5, 90, 1500, {.forwards=false});
    //raise hood
	// intake_bottom.move(127);

    chassis.waitUntilDone();
	intake_top.move(127);
	hood.extend();
    // intake_middle.move(127);
    pros::delay(1250);
    // intake_middle.move(0);
    // intake_top.move(0);
    //close hood
	intake_top.move(0);
	scraper.retract();
	// chassis.moveToPoint(41, 41, 500);
	// chassis.waitUntilDone();
	// chassis.swingToHeading(180, lemlib::DriveSide::RIGHT, 900);
	// chassis.turnToHeading(220, 500);
	// ramsete(Trajectory({
    //     {Pose(47, 39, 215), 90},
    //     {Pose(20, -30, 270), 40}
    // }, constraints), true);
	// pros::delay(1000000000000000);
    chassis.swingToHeading(230, lemlib::DriveSide::RIGHT, 800);
	chassis.waitUntilDone();
	intake_top.move(0);
	intake_bottom.move(127);
	intake_middle.move(0);
	chassis.moveToPose(12, 12, 225, 1500, {.maxSpeed=90});
	chassis.waitUntilDone();
	intake_bottom.move(-100);
	intake_middle.move(-127);
	pros::delay(1000);
	intake_bottom.move(127);
	intake_middle.move(127);
	chassis.moveToPoint(22, 21, 1000, {.forwards=false});
	chassis.turnToHeading(180, 800);
	chassis.moveToPose(22, -30, 180, 1000);
	chassis.waitUntilDone();
	scraper.extend();
	pros::delay(250);
	intake_bottom.move(127);
	intake_middle.move(127);
	intake_top.move(0);
	pros::delay(1000);
    chassis.moveToPose(10.8, -11, 135, 1750, {.forwards=false, .minSpeed=50});   
    chassis.waitUntilDone();
    // intake_middle.move(127);
	// intake_bottom.move(-127);
	// pros::delay(50);
	// intake_middle.move(-127);
	// pros::delay(50);
	// intake_top.move(-90);
	// pros::delay(50);
	intake_middle.move(127);
	intake_bottom.move(127);
	intake_top.move(-100);
	// pros::delay(700);
	// intake_middle.move(-127);
    // // intake_middle.move(0);
	// // intake_middle.move(0);
	// // intake_bottom.move(0);
	// // pros::delay(50);
	// // intake_top.move(-127);
	// // intake_middle.move(-127);
	// // intake_bottom.move(127);
	// // chassis.moveToPose(56, -47, 90, 3000, {.lead=0.4, .minSpeed=80});
    // chassis.moveToPoint(15.5, -15.5, 1000);
	// odom_lift.toggle();
}

void blue_right() {
	// odom_lift.extend();
    chassis.setPose(44.5, 8, 270);
	// chassis.moveToPose(14, 29.5, 315, 2000);
	// chassis.moveToPose(16, 16, 45, 2000, {.forwards=false});
	intake_bottom.move(127);
	// intake_middle.move(127);
	// intake_top.move(127);
    chassis.moveToPose(5.6, 44, 0, 2000, {.lead=0.4});
	chassis.waitUntilDone();
	scraper.extend();
	// intake_bottom.move(0);
	// intake_middle.move(0);
	pros::delay(250);
	chassis.moveToPose(35, 30, 270, 1500, {.forwards=false, .minSpeed=70});
	chassis.waitUntilDone();
	scraper.retract();
	chassis.moveToPose(11.3, 16, 225, 1750);
	chassis.waitUntilDone();
	// intake_bottom.move(-127);
	// intake_middle.move(-127);
	intake_bottom.move(-127);
	pros::delay(1000);
	intake_middle.move(127);
	intake_bottom.move(127);
	intake_top.move(127);
	chassis.moveToPose(20.6, 24.4, 225, 800, {.forwards=false});
	chassis.turnToHeading(45, 900);
	chassis.waitUntilDone();
	// intake_bottom.move(127);
	scraper.extend();
    chassis.moveToPose(54, 49.4, 90, 1900, {.lead=0.4});
	chassis.moveToPose(70, 49.4, 90, 900);
    chassis.moveToPose(29, 49.4, 90, 1500, {.forwards = false, .maxSpeed=100});
	chassis.waitUntilDone();
	hood.extend();
	// intake_bottom.move(127);
	// intake_middle.move(127);
	// intake_top.move(127);
	odom_lift.toggle();
}

void skills() {
	chassis.setPose(44.5, 8, 0);
    //lower scraper
	// scraper.extend();
    intake_bottom.move(127);
	intake_middle.move(127);
	// intake_top.move(127);
    followScraper(Trajectory({
        {Pose(44.5, 8, 90), 30},
        {Pose(58, 42, 355), 40}
    }, constraints), true);
	// intake_bottom.move(127);
    // chassis.moveToPose(44.5, 48, 0, 1000);
    // chassis.turnToHeading(90, 1000);
    chassis.moveToPose(70, chassis.getPose().y, 90, 1200);
    chassis.moveToPose(30, 48.5, 90, 3000, {.forwards=false});
    //raise hood
	// intake_bottom.move(127);

    chassis.waitUntilDone();
	hood.extend();
	intake_top.move(127);
    // intake_middle.move(127);
    pros::delay(3000);
    // intake_middle.move(0);
    // intake_top.move(0);
    //close hood
	intake_top.move(0);
	scraper.retract();
	
	// chassis.setPose(0, 0, 0);
	chassis.moveToPose(63.5, 22, 180, 2000, {.lead=0.4});
	chassis.waitUntilDone();
	odom_lift.toggle();
	chassis.moveToPose(63.5, -77, 180, 1100);
	intake_bottom.move(-127);
}

/*void blue_left() {
	// odom_lift.extend();
    chassis.setPose(44.5, -8, 270);
	// chassis.moveToPose(14, 29.5, 315, 2000);
	// chassis.moveToPose(16, 16, 45, 2000, {.forwards=false});
	intake_bottom.move(127);
	// intake_top.move(127);
    chassis.moveToPose(5.75, -44.5, 180, 2000, {.lead=0.4, .maxSpeed=80});
	chassis.waitUntilDone();
	scraper.extend();
	// intake_bottom.move(0);
	// intake_middle.move(0);
	// pros::delay(250);
	// pros::delay(10000000000);
	chassis.moveToPose(10, -12, 135, 3000, {.forwards=false});
	chassis.waitUntilDone();
	hood.extend();
	intake_top.move(-127);
	intake_middle.move(127);

	pros::delay(1000);
	intake_top.move(127);
	hood.retract();
	// chassis.moveToPose(20.6, 24.4, 225, 800, {.forwards=false});
	// chassis.turnToHeading(45, 900);
	// chassis.waitUntilDone();
	// intake_bottom.move(127);
	scraper.extend();
    chassis.moveToPose(54, -49, 90, 1900, {.lead=0.3});
	chassis.moveToPose(70, -49, 90, 1100);
    chassis.moveToPose(29, -49, 90, 1500, {.forwards = false, .maxSpeed=100});
	chassis.waitUntilDone();
	hood.extend();
	// chassis.moveToPose(35, -49, 90, 500);
	// chassis.moveToPose(28, -49, 90, 500, {.forwards = false, .minSpeed=80});
	// intake_bottom.move(127);
	// intake_middle.move(127);
	// intake_top.move(127);
	odom_lift.toggle();
}*/

void move_forward() {
	chassis.setPose(0, 0, 0);
	chassis.moveToPose(0, 5, 0, 5000);
}

// void blue_left() {
// 	// odom_lift.extend();
//     chassis.setPose(44.5, -8, 270);
// 	// chassis.moveToPose(14, 29.5, 315, 2000);
// 	// chassis.moveToPose(16, 16, 45, 2000, {.forwards=false});
// 	intake_bottom.move(127);
//     chassis.moveToPose(5.5, -44, 180, 2000, {.lead=0.35});
// 	// chassis.waitUntilDone();
// 	// pros::delay(2000);
// 	// chassis.moveToPose(35, 30, 270, 2000, {.forwards=false});
//     chassis.moveToPose(10, -12, 135, 4000, {.forwards=false});
// 	chassis.waitUntilDone();
// 	intake_middle.move(127);
// 	intake_top.move(-127);
// 	pros::delay(1500);
// 	intake_middle.move(0);
// 	intake_top.move(0);
	
//     chassis.moveToPose(56, -49, 90, 2000, {.lead=0.4});
// 	chassis.moveToPose(67, -49, 90, 1000);
//     chassis.moveToPose(28, -49, 90, 2000, {.forwards = false});
// 	intake_bottom.move(127);
// 	intake_middle.move(127);
// 	intake_top.move(127);
// 	// odom_lift.retract();
// }

void solo_awp() {
	chassis.setPose(46.239, 8.417, 0);
	//turn on color sort light
	// chassis.moveToPoint(46.239, 47.5, 10000050);
	// pros::delay(5000000);

	chassis.moveToPoint(46.239, 46.8, 1250);
	intake_top.move(127);
	intake_middle.move(127);
	intake_bottom.move(127);
	scraper.extend();
	// chassis.waitUntilDone();
	// pros::delay(5000);
	// pros::delay(10000000000000);
	chassis.turnToHeading(90, 500);
	// pros::delay(1000000);
	// pros::delay(5000);
	chassis.moveToPoint(62, 48.5, 1250, {.maxSpeed=80});
	chassis.waitUntilDone();
	// pros::delay(5000);
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	chassis.moveToPoint(20, 49.5, 1750, {.forwards=false, .maxSpeed=80});
	chassis.waitUntil(20);
	hood.extend();
	scraper.retract();
	chassis.waitUntilDone();
	// pros::delay(100000000);

	// waitUntilRed(2000);
	hood.retract();
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	// chassis.setPose(29.7, 49, 90);
	chassis.turnToPoint(23, 25, 600, {.earlyExitRange=15});
	// chassis.turnToHeading(200, 1000, {.maxSpeed=75});

	// chassis.swingToHeading(200, lemlib::DriveSide::RIGHT, 1000, {.maxSpeed=80});
	// chassis.moveToPose(22.7, 15.5, 180, 1800);
	chassis.moveToPose(23, -5, 180, 750);
	while (chassis.isInMotion() && chassis.getPose().y > 28) {
        pros::delay(10);
    }
	scraper.extend();
	chassis.cancelMotion();
	// chassis.waitUntilDone();
	// scraper.extend();
	chassis.turnToHeading(180, 275, {.earlyExitRange=5});
	chassis.waitUntilDone();
	scraper.retract();
	chassis.moveToPoint(23, -18.5, 1500);
	while (chassis.isInMotion() && chassis.getPose().y > -10) {
        pros::delay(10);
    }
	scraper.extend();
	// chassis.cancelMotion();
	// chassis.waitUntil(5);
	// scraper.retract();

	// chassis.waitUntilDone();
	// scraper.extend();
	// pros::delay(1000000000);

	chassis.turnToHeading(135, 300, {.earlyExitRange=5});
	chassis.moveToPoint(11.8, -9, 800, {.forwards=false});

	chassis.waitUntilDone();
	// pros::delay(1000000000000);
	// chassis.setPose(11, -9, 135);
	// chassis.moveToPose(11, -9.75, 135, 3000, {.forwards=false});
	intake_top.move(-80);
	pros::delay(500);
	intake_top.move(127);
	scraper.retract();
	chassis.moveToPoint(47, -46, 1600);
	// pros::delay(10000000000);
	chassis.waitUntilDone();
	scraper.extend();
	chassis.turnToHeading(90, 275);
	chassis.moveToPoint(64, -46, 1250, {.maxSpeed=80});
	chassis.moveToPoint(20, -46, 1750, {.forwards=false, .maxSpeed=80});
	chassis.waitUntil(20);
	hood.extend();
}


void red_right() {}
void red_left() {}
void blue_solo_awp() {}
void red_solo_awp() {}
void skills_auto() {}
void new_solo_awp() {}

void anti_jam() {}
void color_sort_red() {}
void color_sort_blue() {}
void double_park_macro() {}

void tester() {}

// #include "lemlib/chassis/chassis.hpp"
// #include "main.h"
// #include "lemlib/api.hpp" // IWYU pragma: keep
// #include "ports.h"
// #include "pros/misc.h"
// #include "pros/misc.hpp"
// #include "autos.hpp"
// #include "pros/motors.h"

// Constraints constraints {
// 	.maxVelocity = 24.375 * M_PI,
// 	.maxAcceleration = 70,
// 	.maxDeceleration = 70,
// 	.frictionCoefficient = 0.3,
// 	.trackWidth = 10.75
// };

// // robot config stuff
// double wheelDiameter = 3.25;
// double gearRatio = 0.75;
// double RPM = 60.0 / (wheelDiameter * M_PI * gearRatio);
// double beta = 2.0;
// double zeta = 0.7;

// void follow(const Trajectory& trajectory, bool forwards = true) {
// 	double deltaTime = 0;
// 	double startTime = pros::millis() / 1000.0; // in seconds
// 	double currentTime = startTime;
// 	while (currentTime - startTime <= trajectory.duration) {      
// 		State state = trajectory.getStateAt(deltaTime);
// 		double leftVelocity = state.velocity - (state.angularVelocity * constraints.trackWidth * 0.5);
// 		double rightVelocity = state.velocity + (state.angularVelocity * constraints.trackWidth * 0.5);
// 		leftVelocity *= RPM;
// 		rightVelocity *= RPM;
// 		if (forwards) {
// 			left_motors.move_velocity(leftVelocity);
// 			right_motors.move_velocity(rightVelocity);
// 		} else {
// 			left_motors.move_velocity(-rightVelocity);
// 			right_motors.move_velocity(-leftVelocity);
// 		}
// 		pros::delay(10);
// 		currentTime = pros::millis() / 1000.0;
// 		deltaTime = currentTime - startTime;
// 	}
// 	left_motors.brake();
// 	right_motors.brake();
// }

// // use 2-term taylor series centered at 0 to approximate when x is small since sin(x)/x at 0 is undefined
// // we know from l'hopital or whatever tf it's spelled that limit as x approaches 0 of sinc(x) = 1
// double sinc(double x) { 
// 	if (std::fabs(x) < 1e-9) {
// 		return 1.0 - 1.0 / 6.0 * x * x;
// 	} else {
// 		return std::sin(x) / x;
// 	}
// }

// double normalize(double angle) {
// 	angle = std::fmod(angle, 2 * M_PI);
// 	if (angle < -M_PI) {
// 		angle += 2 * M_PI;
// 	} else if (angle >= M_PI) {
// 		angle -= 2 * M_PI;
// 	}
// 	return angle;
// }

// void ramsete(const Trajectory& trajectory, bool forwards = true) {
// 	double deltaTime = 0;
// 	double startTime = pros::millis() / 1000.0; // in seconds
// 	double currentTime = startTime;
// 	while (currentTime - startTime <= trajectory.duration) {      
// 		State state = trajectory.getStateAt(deltaTime);
// 		lemlib::Pose pose = chassis.getPose();
// 		double x = pose.x / 39.3701; // meters
// 		double y = pose.y / 39.3701;
// 		double t = std::fmod(pose.theta, 360.0);
// 		if (!forwards) t = std::fmod(t + 180.0, 360.0);
// 		t = std::fmod(90.0 - t + 360.0, 360.0) * M_PI / 180.0;
// 		// double t = pose.theta;//std::fmod(90.0 - pose.theta + 360.0, 360.0) * M_PI / 180.0;
// 		double xd = state.pose.x / 39.3701;
// 		double yd = state.pose.y / 39.3701;
// 		double td = state.pose.theta;
// 		// if (fabs(td - t) > angular_threshold || (xd - x) > linear_threshold || (yd - y) > linear_threshold) {
// 		double vel = state.velocity / 39.3701; // meters per second
// 		double angVel = state.angularVelocity; // units cancel
// 		double ex = std::cos(t) * (xd - x) + std::sin(t) * (yd - y);
// 		double ey = -1 * std::sin(t) * (xd - x) + std::cos(t) * (yd - y);
// 		double et = normalize(td - t);

// 		double k = 2 * zeta * std::sqrt(angVel * angVel + ::beta * vel * vel);
// 		double rvel = vel * std::cos(et) + k * ex;
// 		double rAngVel = angVel + k * et + ::beta * vel * sinc(et) * ey;

// 		rvel *= 39.37; // convert to inches
// 		double leftVelocity = rvel - (constraints.trackWidth * rAngVel * 0.5);
// 		double rightVelocity = rvel + (constraints.trackWidth * rAngVel * 0.5);
// 		leftVelocity *= RPM;
// 		rightVelocity *= RPM;
// 		if (forwards) {
// 			left_motors.move_velocity(leftVelocity);
// 			right_motors.move_velocity(rightVelocity);
// 		} else {
// 			left_motors.move_velocity(-rightVelocity);
// 			right_motors.move_velocity(-leftVelocity);
// 		}
// 		pros::delay(10);		
// 		currentTime = pros::millis() / 1000.0;
// 		deltaTime = currentTime - startTime;
// 	}
// 	left_motors.brake();
// 	right_motors.brake(); 
// }

// void solo_awp() {
//     chassis.setPose(44.5, 8, 0);
//     //lower scraper
//     intake_bottom.move(127);
//     follow(Trajectory({
//         {Pose(44.5, 8, 90), 30},
//         {Pose(58, 40, 355), 40}
//     }, constraints), true);
//     // chassis.moveToPose(44.5, 48, 0, 1000);
//     // chassis.turnToHeading(90, 1000);
//     chassis.moveToPose(67, chassis.getPose().y, 90, 800, {.minSpeed=110});
//     chassis.waitUntilDone();
//     pros::delay(700);
//     chassis.moveToPose(30, 48.5, 90, 1000, {.forwards=false, .maxSpeed=100});
//     //raise hood
//     chassis.waitUntilDone();
//     intake_middle.move(127);
//     intake_top.move(127);
//     pros::delay(1000);
//     intake_middle.move(0);
//     intake_top.move(0);
//     //close hood
//     // raise scraper
//     chassis.swingToHeading(210, lemlib::DriveSide::RIGHT, 1000, {.maxSpeed=100});
//     // chassis.moveToPoint(40, 48, 1000);
//     // chassis.turnToHeading(230, 1000);
//     // chassis.moveToPose(20, 18, 225, 2000, {.lead=0.9});

//     // chassis.moveToPose(34, 34, 225, 2000, {.lead=0.8});
//     chassis.moveToPose(21, -31, 180, 2300, {.lead=0.75, .minSpeed=60});
//     //lower scraper
//     chassis.moveToPose(9.5, -9.5, 135, 1500, {.forwards=false});   
//     chassis.waitUntilDone();
//     intake_middle.move(127);
//     intake_top.move(-127);
//     pros::delay(500);
//     intake_middle.move(0);
//     intake_top.move(0);
//     ramsete(Trajectory({
//         {Pose(9.5, -9.5, 315), 30},
//         {Pose(58, -36, 356), 60}
//     }, constraints), true); 

//     chassis.moveToPose(62, -47, 90, 1000, {.lead=0.3, .minSpeed=100});
//     // chassis.waitUntilDone();
//     pros::delay(700);
//     // chassis.moveToPose(62, -46, 90, 1000);
//     chassis.moveToPose(24, -47, 90, 1300, {.forwards=false, .maxSpeed=100});
//     chassis.waitUntilDone();
//     intake_middle.move(127);
//     intake_top.move(127);
//     //lift odom
// }

// void blue_right() {
//     chassis.setPose(44.5, 8, 270);
//     chassis.moveToPose(4.4, 42.5, 0, 4000, {.lead=0.5});
//     chassis.moveToPose(17, 17, 45, 4000, {.forwards = false});
//     chassis.moveToPose(58, 46.7, 90, 4000);
//     chassis.moveToPose(31.5, 46.7, 90, 4000, {.forwards = false});
//     // chassis.setPose(0, 0, 90); // compassing heading to standard angle, write converter function later

//     // follow(Trajectory({
//     //     {Pose(0, 0, 0), 10},
//     //     {Pose(10, 10, 90), 10},
//     //     {Pose(20, 20, 0), 10}
//     // }, constraints), true);

//     // use like this for overriding constraints:
//     // ramsete(Trajectory({
//     //     {Pose(53, 64, 270), 10},
//     //     {Pose(55.8, -1, 270), 16}, // was -1, 20
//     //     {Pose(73, 16, 90), 30}
//     // }, constraints.override({.maxVelocity = 50})), true);
// }

// void blue_left() {}
// void red_right() {}
// void red_left() {}
// void blue_solo_awp() {}
// void red_solo_awp() {}
// void skills_auto() {}
// void new_solo_awp() {}

// void anti_jam() {}
// void color_sort_red() {}
// void color_sort_blue() {}
// void double_park_macro() {}

// void tester() {}

void move_intake(int voltage) {
	intake_top.move(voltage);
	intake_middle.move(voltage);
	intake_bottom.move(voltage);
}

void move_intake(int voltage1, int voltage2, int voltage3) {
	intake_top.move(voltage1);
	intake_middle.move(voltage2);
	intake_bottom.move(voltage3);
}

void left_auto() {
	chassis.setPose(44.5, -14, 270);
	move_intake(127);
	chassis.moveToPoint(17, -24, 1600, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();
	scraper.retract();
	chassis.turnToHeading(180, 75);
	chassis.waitUntilDone();
	chassis.moveToPoint(6, -41, 800);
	pros::delay(585);
	scraper.extend();
	chassis.waitUntilDone();
	chassis.turnToHeading(185, 400);
	chassis.waitUntilDone();
	pros::delay(250);
	scraper.retract();

	chassis.turnToHeading(200, 150);
	chassis.waitUntilDone();
	chassis.moveToPoint(23.5, -25.5, 700, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(315, 150);
	chassis.waitUntilDone();
	move_intake(127, 127, 127);
	chassis.moveToPoint(34, -47.25, 1500, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 500);
	chassis.waitUntilDone();
	float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	float y = -70.5 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (4.25 * std::cos(theta));
	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);
	scraper.extend();

	chassis.moveToPose(12, -47.5, 90, 1800, {.forwards=false});
	pros::delay(1000);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	// pros::delay(400);

	chassis.moveToPoint(58, -47.5, 1700, {.maxSpeed=60});
	pros::delay(200);
	hood.retract();
	chassis.waitUntilDone();
	chassis.moveToPoint(40, -47.5, 800, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 350);
	chassis.moveToPoint(10, -14, 1250, {.forwards=false, .maxSpeed=100});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 100);
	chassis.waitUntilDone();
	move_intake(-127);
	pros::delay(200);
	move_intake(-60, 60, 100);
	pros::delay(800);

	move_intake(0);
	scraper.retract();
	chassis.moveToPoint(27, -32, 1000);
	chassis.waitUntilDone();
	hood.retract();
	chassis.turnToHeading(72.5, 275);
	chassis.waitUntilDone();
	chassis.moveToPoint(7, -40, 1200, {.forwards=false});
	chassis.waitUntil(12);
	chassis.turnToHeading(100, 200);
	chassis.waitUntilDone();
}

void right_auto() {
	chassis.setPose(44.5, 14, 270);
	move_intake(127);
	chassis.moveToPoint(17, 24, 1600, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();
	scraper.retract();
	chassis.turnToHeading(0, 100);
	chassis.waitUntilDone();
	chassis.moveToPoint(6.5, 41, 800);
	pros::delay(585);
	scraper.extend();
	chassis.waitUntilDone();
	chassis.turnToHeading(355, 400);
	chassis.waitUntilDone();
	pros::delay(250);
	// scraper.retract();

	chassis.turnToHeading(340, 150);
	chassis.waitUntilDone();
	chassis.moveToPoint(23.5, 25.5, 700, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 150);
	chassis.waitUntilDone();
	move_intake(127, 127, 127);
	chassis.moveToPoint(38, 47.25, 1500, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 500);
	chassis.waitUntilDone();
	float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	float y = 70.5 - (left_distance.get_distance() * std::cos(theta) / 25.4) - (4.25 * std::cos(theta));
	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);

	chassis.moveToPose(12, 47.5, 90, 1750, {.forwards=false});
	pros::delay(700);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	scraper.extend();
	// pros::delay(250);

	move_intake(-127, -127, 127);
	chassis.moveToPoint(58, 47.5, 1600, {.maxSpeed=60});
	pros::delay(300);
	chassis.waitUntilDone();
	chassis.moveToPoint(48, 47.5, 600, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(225, 600);

	move_intake(-127, -80, -10);
	chassis.moveToPoint(10, 12, 1250, {.forwards=true, .maxSpeed=100});
	scraper.retract();
	chassis.waitUntilDone();
	move_intake(-127);
	pros::delay(1400);

	move_intake(0);
	scraper.retract();
	chassis.moveToPoint(27, 28, 700, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(130, 350);
	chassis.waitUntilDone();
	descore.extend();
	chassis.moveToPoint(8, 45, 800, {.forwards=false, .minSpeed=100});
	pros::delay(400);
	descore.retract();
	chassis.waitUntil(12);
	chassis.turnToHeading(80, 200);
	chassis.waitUntilDone();
}
