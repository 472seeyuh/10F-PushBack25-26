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

void move_forward() {
	chassis.setPose(0, 0, 0);
	chassis.moveToPose(0, 5, 0, 5000);
}

void left_auto() {
	chassis.setPose(44.5, -14, 270);
	move_intake(127);
	chassis.moveToPoint(17, -25.5, 1600, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();
	scraper.retract();
	chassis.turnToHeading(180, 75);
	chassis.waitUntilDone();
	chassis.moveToPoint(6, -41.25, 800);
	pros::delay(585);
	scraper.extend();
	chassis.waitUntilDone();
	chassis.turnToHeading(180, 400);
	chassis.waitUntilDone();
	pros::delay(200);

	scraper.retract();
	chassis.turnToHeading(200, 150);
	chassis.waitUntilDone();
	chassis.moveToPoint(23.5, -25.5, 700, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(315, 150);
	chassis.waitUntilDone();
	move_intake(127, 127, 127);
	chassis.moveToPoint(34, -47.5, 1500, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 500);
	chassis.waitUntilDone();
	chassis.moveToPose(12, -47.5, 90, 2200, {.forwards=false});
	pros::delay(1100);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	scraper.extend();
	pros::delay(300);

	chassis.moveToPoint(58, -47.5, 1700, {.maxSpeed=60});
	pros::delay(300);
	hood.retract();
	chassis.waitUntilDone();
	chassis.moveToPoint(48, -46.5, 600, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 350);
	chassis.moveToPoint(12, -13.5, 1250, {.forwards=false, .maxSpeed=100});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 100);
	chassis.waitUntilDone();
	move_intake(-127);
	pros::delay(200);
	move_intake(-90, 90, 100);
	pros::delay(800);

	move_intake(0);
	scraper.retract();
	hood.retract();
	chassis.moveToPoint(38, -47.5, 1050);
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 350);
	chassis.waitUntilDone();
	chassis.moveToPoint(30, -47.5, 1200);
	chassis.waitUntilDone();
	// chassis.moveToPoint(27, -31, 900);
	// chassis.waitUntilDone();
	// hood.retract();
	// chassis.turnToHeading(82.5, 300);
	// chassis.waitUntilDone();
	// chassis.moveToPoint(7, -40, 1200, {.forwards=false});
	// chassis.waitUntil(12);
	// chassis.turnToHeading(100, 200);
	// chassis.waitUntilDone();
}

// void left_auto() {
// 	chassis.setPose(44.5, -14, 270);
// 	move_intake(127);
// 	chassis.moveToPoint(17, -24, 1600, {.maxSpeed=67});
// 	pros::delay(750);
// 	scraper.extend();
// 	chassis.waitUntilDone();
// 	scraper.retract();
// 	chassis.turnToHeading(180, 75);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(6, -41, 800);
// 	pros::delay(585);
// 	scraper.extend();
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(185, 400);
// 	chassis.waitUntilDone();
// 	pros::delay(250);
// 	scraper.retract();

// 	chassis.turnToHeading(200, 150);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(23.5, -25.5, 700, {.forwards=false});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(315, 150);
// 	chassis.waitUntilDone();
// 	move_intake(127, 127, 127);
// 	chassis.moveToPoint(34, -47.25, 1500, {.forwards=false, .maxSpeed=80});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(90, 500);
// 	chassis.waitUntilDone();
// 	float theta = (90 - chassis.getPose().theta) * M_PI / 180;

// 	float y = -70.5 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (4.25 * std::cos(theta));
// 	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);
// 	scraper.extend();

// 	chassis.moveToPose(12, -47.5, 90, 1800, {.forwards=false});
// 	pros::delay(1000);
// 	hood.extend();
// 	move_intake(127);
// 	chassis.waitUntilDone();
// 	// pros::delay(400);

// 	chassis.moveToPoint(58, -47.5, 1700, {.maxSpeed=60});
// 	pros::delay(200);
// 	hood.retract();
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(40, -47.5, 800, {.forwards=false});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(135, 350);
// 	chassis.moveToPoint(10, -14, 1250, {.forwards=false, .maxSpeed=100});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(135, 100);
// 	chassis.waitUntilDone();
// 	move_intake(-127);
// 	pros::delay(200);
// 	move_intake(-60, 60, 100);
// 	pros::delay(800);

// 	move_intake(0);
// 	scraper.retract();
// 	chassis.moveToPoint(27, -32, 1000);
// 	chassis.waitUntilDone();
// 	hood.retract();
// 	chassis.turnToHeading(72.5, 275);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(7, -40, 1200, {.forwards=false});
// 	chassis.waitUntil(12);
// 	chassis.turnToHeading(100, 200);
// 	chassis.waitUntilDone();
// }

// void right_auto() {
// 	chassis.setPose(44.5, 14, 270);
// 	move_intake(127);
// 	chassis.moveToPoint(17, 25.5, 1600, {.maxSpeed=67});
// 	pros::delay(750);
// 	scraper.extend();
// 	chassis.waitUntilDone();
// 	scraper.retract();
// 	chassis.turnToHeading(0, 125);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(5.5, 41, 800);
// 	pros::delay(585);
// 	scraper.extend();
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(0, 400);
// 	chassis.waitUntilDone();
// 	pros::delay(200);
// 	scraper.retract();

// 	chassis.turnToHeading(340, 150);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(23.5, 25.5, 700, {.forwards=false});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(135, 150);
// 	chassis.waitUntilDone();
// 	move_intake(127, 127, 127);
// 	chassis.moveToPoint(38, 47.5, 800, {.forwards=false});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(180, 200);
// 	chassis.waitUntilDone();
// 	chassis.moveToPose(12, 49, 90, 2100, {.forwards=false});
// 	pros::delay(1350);
// 	hood.extend();
// 	move_intake(127);
// 	chassis.waitUntilDone();
// 	scraper.extend();
// 	pros::delay(800);

// 	move_intake(0, 0, 127);
// 	chassis.moveToPoint(60, 47.5, 1550, {.maxSpeed=60});
// 	pros::delay(300);
// 	hood.retract();
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(48, 47.5, 600, {.forwards=false});
// 	chassis.waitUntilDone();
// 	chassis.turnToHeading(225, 600);
// 	chassis.moveToPoint(12, 12, 1250, {.forwards=true, .maxSpeed=100});
// 	scraper.retract();
// 	chassis.waitUntilDone();
// 	move_intake(-127);
// 	pros::delay(1500);

// 	move_intake(0);
// 	scraper.retract();
// 	chassis.moveToPoint(27, 31, 800, {.forwards=false});
// 	chassis.waitUntilDone();
// 	hood.retract();
// 	chassis.turnToHeading(117.5, 400);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(6, 46, 1200, {.forwards=false});
// 	chassis.waitUntil(20);
// 	chassis.turnToHeading(80, 200);
// 	chassis.waitUntilDone();
// }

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
