#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "autos.hpp"
#include "pros/motors.h"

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

void solo_awp() {
	odom_lift.extend();
    chassis.setPose(44.5, 8, 0);
    //lower scraper
	scraper.extend();
    intake_bottom.move(127);
	// intake_middle.move(127);
    follow(Trajectory({
        {Pose(44.5, 8, 90), 30},
        {Pose(58, 42, 355), 40}
    }, constraints), true);
    // chassis.moveToPose(44.5, 48, 0, 1000);
    // chassis.turnToHeading(90, 1000);
    chassis.moveToPose(67, chassis.getPose().y, 90, 1150);
    chassis.moveToPose(30, 48.5, 90, 1000, {.forwards=false, .maxSpeed=100});
    //raise hood
	hood.extend();
    chassis.waitUntilDone();
    intake_middle.move(127);
    intake_top.move(127);
    pros::delay(1000);
    intake_middle.move(0);
    intake_top.move(0);
    //close hood
	hood.retract();
	scraper.retract();

    // raise scraper
    chassis.swingToHeading(218, lemlib::DriveSide::RIGHT, 1000);
    // chassis.moveToPoint(40, 48, 1000);
    // chassis.turnToHeading(230, 1000);
    // chassis.moveToPose(20, 18, 225, 2000, {.lead=0.9});

    // chassis.moveToPose(34, 34, 225, 2000, {.lead=0.8});
    chassis.moveToPose(21, -31, 180, 2300, {.lead=0.75, .minSpeed=50});
	chassis.waitUntilDone();
    //lower scraper
	scraper.extend();
    chassis.moveToPose(9.5, -9.5, 135, 1500, {.forwards=false});   
    chassis.waitUntilDone();
    intake_middle.move(127);
    intake_top.move(-127);
    pros::delay(500);
    intake_middle.move(0);
    intake_top.move(0);
    ramsete(Trajectory({
        {Pose(9.5, -9.5, 315), 30},
        {Pose(56, -40, 350), 60}
    }, constraints), true); 
    chassis.moveToPose(67, chassis.getPose().y, 90, 1150, {.minSpeed=80});
    // chassis.waitUntilDone();
    // pros::delay(700);
    // chassis.moveToPose(62, -46, 90, 1000);
    chassis.moveToPose(28, -46.75, 90, 1500, {.forwards=false, .maxSpeed=100});
    chassis.waitUntilDone();
	hood.extend();
    intake_middle.move(127);
    intake_top.move(127);
    //lift odom
	odom_lift.retract();
}

void blue_right() {
	odom_lift.extend();
    chassis.setPose(44.5, 8, 270);
	// chassis.moveToPose(14, 29.5, 315, 2000);
	// chassis.moveToPose(16, 16, 45, 2000, {.forwards=false});
	intake_bottom.move(127);
    chassis.moveToPose(5.5, 44, 0, 4000, {.lead=0.35});
	chassis.moveToPose(35, 30, 270, 2000, {.forwards=false});
    chassis.moveToPose(10, 13, 225, 2000);
	chassis.waitUntilDone();
	intake_bottom.move(-127);
	intake_middle.move(-127);
	pros::delay(2000);
	intake_middle.move(0);
	intake_bottom.move(0);
	chassis.moveToPose(20, 23, 225, 1000, {.forwards=false});
	chassis.turnToHeading(45, 1000);
	chassis.waitUntilDone();
	intake_bottom.move(127);
	scraper.extend();
    chassis.moveToPose(58, 48.5, 90, 2000);
	chassis.moveToPose(67, 48.5, 90, 1000);
    chassis.moveToPose(31.5, 48.5, 90, 2000, {.forwards = false});
	intake_bottom.move(127);
	intake_middle.move(127);
	intake_top.move(127);
	odom_lift.retract();
}

void blue_left() {
	odom_lift.extend();
    chassis.setPose(44.5, -8, 270);
	// chassis.moveToPose(14, 29.5, 315, 2000);
	// chassis.moveToPose(16, 16, 45, 2000, {.forwards=false});
	intake_bottom.move(127);
    chassis.moveToPose(5.5, -44, 180, 2000, {.lead=0.35});
	// chassis.waitUntilDone();
	// pros::delay(2000);
	// chassis.moveToPose(35, 30, 270, 2000, {.forwards=false});
    chassis.moveToPose(10, -12, 135, 4000, {.forwards=false});
	chassis.waitUntilDone();
	intake_middle.move(127);
	intake_top.move(-127);
	pros::delay(1500);
	intake_middle.move(0);
	intake_top.move(0);
	
    chassis.moveToPose(56, -49, 90, 2000, {.lead=0.4});
	chassis.moveToPose(67, -49, 90, 1000);
    chassis.moveToPose(28, -49, 90, 2000, {.forwards = false});
	intake_bottom.move(127);
	intake_middle.move(127);
	intake_top.move(127);
	odom_lift.retract();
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