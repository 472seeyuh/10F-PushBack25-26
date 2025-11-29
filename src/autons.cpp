#include "autons.hpp"
#include "ports.h"
#include <cmath>

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// scroll past yap to find the code for routes
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// Reminder: put into hpp file later

Constraints constraints {
	.maxVelocity = 24.375 * M_PI,
	.maxAcceleration = 75,
	.maxDeceleration = 75,
	.frictionCoefficient = 0.5,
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

void blue_left() {
    chassis.setPose(53, 64, 180); // compassing heading to standard angle, write converter function later

    ramsete(Trajectory({
        {Pose(53, 64, 270), 10},
        {Pose(55.8, -1, 270), 10},
        {Pose(73, 16, 90), 10}
    }, constraints), true);

    // use like this for overriding constraints:
    // ramsete(Trajectory({
    //     {Pose(53, 64, 270), 10},
    //     {Pose(55.8, -1, 270), 16}, // was -1, 20
    //     {Pose(73, 16, 90), 30}
    // }, constraints.override({.maxVelocity = 50})), true);
}

void blue_right() {}
void red_right() {}
void red_left() {}
void blue_solo_awp() {}
void red_solo_awp() {}
void skills_auto() {}
void new_solo_awp() {}
void anti_jam() {}
void tester() {}
