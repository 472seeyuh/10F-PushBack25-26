#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "autos.hpp"
#include "pros/motors.h"
#include <algorithm>
// #include "testing/CubicBezier.hpp"
// #include "testing/Pose.hpp"

#include "testing/Primitives.hpp"
#include <cmath>
#include <initializer_list>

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

	// follow({
	// 	{{0, 0}, {1, 0}},
	// 	{{5, 5}, {6, 5}}
	// }, 5000);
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
void left_auto() {
	chassis.setPose(44.5, -14, 270);
	move_intake(127);
	descore.extend();
	chassis.moveToPoint(16, -25.5, 1400, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();
	// scraper.retract();
	// chassis.turnToHeading(180, 75);
	// chassis.waitUntilDone();
	// chassis.moveToPoint(6, -41.25, 800);
	// pros::delay(560);
	// scraper.extend();
	// chassis.waitUntilDone();
	// chassis.turnToHeading(180, 400);
	// chassis.waitUntilDone();
	// pros::delay(200);//three balls & under long goal 2 balls

	// scraper.retract();
	// chassis.turnToHeading(200, 150);
	// chassis.waitUntilDone();
	// chassis.moveToPoint(23.5, -32, 700, {.forwards=false});
	// chassis.waitUntilDone();
	// chassis.turnToHeading(315, 150);
	// chassis.waitUntilDone();
	chassis.moveToPoint(18, -23.5, 200);
	chassis.waitUntilDone();
	chassis.turnToHeading(315, 700);
	chassis.waitUntilDone();
	move_intake(127);
	chassis.moveToPoint(34, -47.5, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 500);
	chassis.waitUntilDone();
	
	// float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	// float y = -70.5 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (4.25 * std::cos(theta));
	// chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);
	// scraper.extend();

	chassis.moveToPose(12, -47.5, 90, 2000, {.forwards=false});
	pros::delay(800);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	scraper.extend();
	// pros::delay(100); // scores in long goal

	chassis.moveToPoint(57.5, -47.5, 1500, {.maxSpeed=60});
	pros::delay(300);
	hood.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.moveToPoint(48, -46.5, 500, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 300);
	chassis.moveToPoint(9.5, -11, 1250, {.forwards=false, .maxSpeed=100});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 100);
	chassis.waitUntilDone();
	move_intake(-127);
	pros::delay(200);
	move_intake(-110, 110, 127);
	pros::delay(800);
	move_intake(0);
	scraper.retract();
	hood.retract();
	descore.retract();
	chassis.moveToPoint(32, -32, 1250);
	chassis.waitUntilDone();
	chassis.turnToPoint(72, -23.5, 1000, {.direction=AngularDirection::CCW_COUNTERCLOCKWISE});
	chassis.waitUntilDone();
	chassis.moveToPoint(8, -42, 600, {.forwards=false});
	pros::delay(200);
	descore.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 300);
	chassis.waitUntilDone();
}


void right_auto() {
	chassis.setPose(44.5, 14, 270);
	move_intake(127);
	descore.extend();
	chassis.moveToPoint(17, 25.5, 1400, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	// pros::delay(650);
	// scraper.retract();
	chassis.waitUntilDone();
	// chassis.turnToHeading(0, 75);
	// chassis.waitUntilDone(); // gets the three balls

	// chassis.moveToPoint(6.75, 42, 800);
	// pros::delay(560);
	// scraper.extend();
	// chassis.waitUntilDone();
	// chassis.turnToHeading(360, 400);
	// chassis.waitUntilDone();
	// pros::delay(200);

	// chassis.turnToHeading(340, 150);
	// pros::delay(100);
	// scraper.retract();
	// chassis.waitUntilDone();
	// chassis.moveToPoint(23.5, 32, 700, {.forwards=false});
	// chassis.waitUntilDone();
	// chassis.turnToHeading(135, 150);
	// chassis.waitUntilDone();
	chassis.turnToHeading(225, 700);
	chassis.waitUntilDone();
	move_intake(127);
	chassis.moveToPoint(38, 47.5, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	// float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	// float y = 70.5 - (left_distance.get_distance() * std::cos(theta) / 25.4) - (4.25 * std::cos(theta));
	// chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);

	chassis.moveToPose(12, 48, 90, 2000, {.forwards=false});
	pros::delay(800);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	scraper.extend();
	// pros::delay(100);

	move_intake(-127, -127, 127);
	chassis.moveToPoint(58, 47.5, 1450, {.maxSpeed=60});
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.moveToPoint(48, 47.5, 500, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(225, 600);
	chassis.moveToPoint(8, 11, 1150, {.forwards=true, .maxSpeed=90});
	scraper.retract();
	pros::delay(300);
	move_intake(-90);
	chassis.waitUntilDone();
	pros::delay(2000);
	move_intake(0);
	scraper.retract();
	chassis.moveToPoint(32, 32, 1250, {.forwards=false});
	chassis.waitUntilDone();
	descore.retract();
	// chassis.turnToHeading(110, 650);
	descore.extend();
	chassis.turnToPoint(72, 23.5, 1000, {.direction=AngularDirection::CCW_COUNTERCLOCKWISE});
	chassis.waitUntilDone();
	chassis.moveToPoint(8, 42, 600, {.forwards=false});
	pros::delay(200);
	descore.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 300);
	chassis.waitUntilDone();
}

int getSignOf(float n) {
    return (n > 0) - (n < 0);
}

/* static inline float wrap360(float deg) {
    deg = std::fmod(deg, 360.0f);
    if (deg < 0) deg += 360.0f;
    return deg;
} */

float getAngleError(float targetDeg, float currentDeg) {
/*     targetDeg  = wrap360(targetDeg);
    currentDeg = wrap360(currentDeg);

    float diff = targetDeg - currentDeg;

    // wrap to [-180, 180]
    diff = std::fmod(diff + 180.0f, 360.0f);
    if (diff < 0) diff += 360.0f;
    return diff - 180.0f; */
	float error=targetDeg-currentDeg;
	while(error>180) error-=360;
	while(error<-180) error+=360;
	return error;
}
void smartTurnToHeading(float targetHeading, int timeout) {
	float currentHeading=chassis.getPose().theta;
	float angleDiff=std::fabs(getAngleError(targetHeading, currentHeading));
	if(angleDiff<=30) {
		chassis.turnToHeading(targetHeading, timeout, {
			.maxSpeed=100,
			.minSpeed=45,
			.earlyExitRange=0.5
		});
	} else if(angleDiff<=100) {
		chassis.turnToHeading(targetHeading, timeout);
	} else {
		chassis.turnToHeading(targetHeading, timeout, {
			.maxSpeed=45,
			.minSpeed=8,
			.earlyExitRange=1
		});
	}
	chassis.waitUntilDone();
	float finalHeading=chassis.getPose().theta;
	if(std::fabs(getAngleError(targetHeading, finalHeading))>2.0) {
		chassis.turnToHeading(targetHeading, timeout/2, {
			.maxSpeed=40,
			.minSpeed=10,
			.earlyExitRange=0.25
		});
		chassis.waitUntilDone();
	}
}
bool headingTaskRunning=false;
pros::Task* headingTask=nullptr;
float heldHeading=0;
float angleDiff(float target, float current) {
	float diff=fmod(target-current+540.0, 360.0)-180.0;
	return diff;
}
void headingCorrectionTask() {
	const float kP=50;
	const int maxCorrection=1000;
	while(headingTaskRunning) {
		float currentHeading=chassis.getPose().theta;
		float error=angleDiff(heldHeading, currentHeading);
		if(fabs(error)>0.5f) {
			float correction=error*kP;
			if(correction>maxCorrection) correction=maxCorrection;
			if(correction<-maxCorrection) correction=-maxCorrection;
			left_motors.move_voltage(correction);
			right_motors.move_voltage(-correction);
		}
		pros::delay(10);
	}
}
void smartDriveToPoint(float targetX, float targetY, int timeout) {
	heldHeading=chassis.getPose().theta;
	headingTaskRunning=true;
	headingTask=new pros::Task(headingCorrectionTask);
	chassis.moveToPoint(targetX, targetY, timeout);
	chassis.waitUntilDone();
	headingTaskRunning=false;
	pros::delay(20);
	delete headingTask;
	headingTask=nullptr;
	lemlib::Pose finalPose=chassis.getPose();
	float dx=targetX-finalPose.x;
	float dy=targetY-finalPose.y;
	float finalDist=std::sqrt(dx*dx+dy*dy);
	if(finalDist>0.5f) {
		float moveAngle=std::atan2(dy, dx);
		float actualDx=finalPose.x-(targetX-dx);
		float actualDy=finalPose.y-(targetY-dy);
		float dotProduct=actualDx*std::cos(moveAngle)+actualDy*std::sin(moveAngle);
		bool overshot=dotProduct>0;
		chassis.moveToPoint(targetX, targetY, timeout/2,{ 
			.forwards=!overshot,
			.maxSpeed=35.0f,
			.minSpeed=15.0f,
			.earlyExitRange=0.1f
		});
		chassis.waitUntilDone();
	}
}

// float getAngleError(float target, float current) { // IN RADIANS?
//     target = std::fmod(std::fmod(target, 2 * M_PI) + 2 * M_PI, 2 * M_PI);
//     return std::remainder(target - current, 2 * M_PI);
// }

lemlib::PID lateralPID(lateral_controller.kP, lateral_controller.kI, lateral_controller.kD, lateral_controller.windupRange, true);
lemlib::PID angularPID(angular_controller.kP, angular_controller.kI, angular_controller.kD, angular_controller.windupRange, true);



// static void followTaskFn(void*) {
//     followRunning = true;
//     followCancel = false;

//     const int startTime = pros::millis();
//     const Point2 endPoint = followJob->spline.getPointAt(1.0f);

//     lateralPID.reset();
//     angularPID.reset();

//     while (!followCancel && (pros::millis() - startTime < followJob->timeout)) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         if (currentPoint.getDistanceTo(endPoint) <= followJob->params.exitDistance) break;

//         float t = followJob->spline.getClosestParameterTo(currentPoint);
//         Point2 closestPoint = followJob->spline.getPointAt(t);

//         Line endTangent = followJob->spline.getTangentLineAt(1.0f);
//         Line closestTangent = followJob->spline.getTangentLineAt(t);

//         Vector2 tangentVector = followJob->spline.getFirstDerivativeAt(t);
//         Vector2 distanceVector = currentPoint - closestPoint;

//         float signedXTE =
//             currentPoint.getDistanceTo(closestPoint) *
//             getSignOf(distanceVector.getCrossProductOf(tangentVector));

//         float theta = followJob->params.crossTrackGain * signedXTE * followJob->spline.getCurvatureAt(t);
//         closestTangent = closestTangent.withRotation(theta, closestPoint);

//         if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < followJob->params.kEpsilon) {
//             Vector2 perpendicular(-endTangent.d.y, endTangent.d.x);
//             endTangent = Line(endTangent.p, perpendicular);
//         }

//         Point2 carrotPoint = endTangent.getIntersectionWith(closestTangent);
//         Vector2 carrotVector = carrotPoint - closestPoint;

//         if (tangentVector.getDotProductOf(carrotVector) < 0.0f)
//             carrotPoint = carrotPoint.getReflectedAcross(closestPoint);

//         float currentAngle = followJob->params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
//         float targetAngle  = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;

//         float angularError = getAngleError(targetAngle, currentAngle);
//         float lateralError =
//             currentPoint.getDistanceTo(carrotPoint) *
//             std::cos(getAngleError(90.0f - pose.theta, targetAngle) * M_PI / 180.0f);

//         float lateralPower = lateralPID.update(lateralError);
//         float angularPower = angularPID.update(angularError);

//         lateralPower = std::clamp(lateralPower, -followJob->params.maxPower, followJob->params.maxPower);
//         angularPower = std::clamp(angularPower, -followJob->params.maxPower, followJob->params.maxPower);

//         if (followJob->params.forwards && lateralPower < std::fabs(followJob->params.minPower) && lateralPower > 0.0f)
//             lateralPower = std::fabs(followJob->params.minPower);
//         else if (!followJob->params.forwards && -lateralPower < std::fabs(followJob->params.minPower) && lateralPower < 0.0f)
//             lateralPower = -std::fabs(followJob->params.minPower);

//         float leftPower  = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / followJob->params.maxPower;
//         if (ratio > 1) {
//             leftPower  /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);

//         pros::delay(10);
//     }

//     left_motors.brake();
//     right_motors.brake();

//     followRunning = false;
// }


// bool followIsRunning() {
//     return followRunning.load();
// }

// void followCancelAsync() {
//     followCancel = true;
// }

// void followAsync(const QuinticHermiteSpline& spline, int timeout, Params params = {}) {
//     if (followRunning) {
//         followCancel = true;
//         pros::delay(20);
//     }

//     followJob = std::make_unique<FollowJob>(FollowJob{ spline, timeout, params });

//     if (followTask) {
//         followTask->remove();
//         delete followTask;
//         followTask = nullptr;
//     }

//     followTask = new pros::Task(followTaskFn, nullptr, "followAsync");
// }

// void followWait() {
//     while (followIsRunning()) pros::delay(10);
// }

int sgn (float num) {
    if (num >= 0) return 1;
    else return -1;
}

float find_min_angle(float absTargetAngle, float currentHeading) {
    float minAngle = absTargetAngle - currentHeading;
    if (minAngle > 180 || minAngle < -180) minAngle = -1 * sgn(minAngle) * (360 - std::fabs(minAngle));
	return minAngle;
}

void follow(const QuinticHermiteSpline& spline, int timeout, Params params) {
    const int startTime = pros::millis();
	// const lemlib::Pose startPose = chassis.getPose();
	// const Point2 startPoint(startPose.x, startPose.y);
    const Point2 endPoint = spline.getPointAt(1.0f);
	// Line endTangent = spline.getTangentLineAt(1.0f);
	// Vector2 endDirection = endTangent.d / endTangent.d.getMagnitude(); // unit end tangent direction

	// const float initialLateralError = startPoint.getDistanceTo(endPoint);
	float tPrev = -1.0f;

	//perpendicular line through endPoint, if cross that break loop

	// lateralPID.reset();
    // angularPID.reset();

    while (pros::millis() - startTime < timeout) {
        lemlib::Pose pose = chassis.getPose();
        Point2 currentPoint(pose.x, pose.y);

        if (currentPoint.getDistanceTo(endPoint) <= params.exitDistance) break;

		float t = spline.getClosestParameterTo(currentPoint, tPrev);
		tPrev = t;

        Point2 closestPoint = spline.getPointAt(t);
        Line closestTangent = spline.getTangentLineAt(t);
		Line endTangent = spline.getTangentLineAt(1.0f);

        Vector2 tangentVector = spline.getFirstDerivativeAt(t);
        Vector2 distanceVector = currentPoint - closestPoint;

        float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));

        float theta = params.crossTrackGain * signedXTE * spline.getCurvatureAt(t);
        closestTangent = closestTangent.withRotation(theta, closestPoint);

		if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
            Vector2 perpendicular(-endTangent.d.y, endTangent.d.x);
            endTangent = Line(endTangent.p, perpendicular);
        }

		Point2 carrotPoint = endTangent.getIntersectionWith(closestTangent);
        
        // Point2 carrotPoint;
		// if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
		// 	if (t < params.endTangentThreshold) {
		// 		Vector2 d = closestTangent.d / closestTangent.d.getMagnitude();
		// 		carrotPoint = closestPoint + d * params.lookaheadDistance;
		// 	} else {
		// 		// Vector2 d = endTangent.d / endTangent.d.getMagnitude();
		// 		// carrotPoint = endTangent.p + d * params.lookaheadDistance;
		// 		carrotPoint = endPoint;
		// 	}
		// } else {
			// carrotPoint = endTangent.getIntersectionWith(closestTangent);
		// }

        Vector2 carrotVector = carrotPoint - closestPoint;

        if (tangentVector.getDotProductOf(carrotVector) < 0.0f) {
			carrotPoint = carrotPoint.getReflectedAcross(closestPoint);
			carrotVector = carrotPoint - closestPoint; // not needed
		}

        float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
        float targetAngle = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
        float angularError = getAngleError(targetAngle, currentAngle);
        float lateralError = currentPoint.getDistanceTo(endPoint);
		// try cos(x)^(2n-1)
        float lateralPower = params.linearGain * lateralError * (params.forwards ? 1 : -1); //lateralPID.update(lateralError);
        float angularPower = params.angularGain * angularError; //angularPID.update(angularError);
		lateralPower *= std::fabs(std::cos(angularError * M_PI / 180.0f));

        // lateralPower = std::clamp(lateralPower, -params.maxPower, params.maxPower);
        // angularPower = std::clamp(angularPower, -params.maxPower, params.maxPower);

		// if (params.forwards) {
		// 	if (lateralPower < 0) lateralPower = 0; // safety
		// 	angularPower = std::clamp(angularPower, -lateralPower, lateralPower);
		// } else {
		// 	if (lateralPower > 0) lateralPower = 0; // safety
		// 	angularPower = std::clamp(angularPower, lateralPower, -lateralPower);
		// }

        // if (params.forwards && lateralPower < std::fabs(params.minPower) && lateralPower > 0.0f) lateralPower = std::fabs(params.minPower);
        // else if (!params.forwards && -lateralPower < std::fabs(params.minPower) && lateralPower < 0.0f) lateralPower = -std::fabs(params.minPower);

        float leftPower = lateralPower - angularPower;
        float rightPower = lateralPower + angularPower;

        float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
        
        if (ratio > 1) {
            leftPower /= ratio;
            rightPower /= ratio;
        }

        left_motors.move(leftPower);
        right_motors.move(rightPower);
		// chassis.moveToPoint(carrotPoint.x, carrotPoint.y, 1000);
        pros::delay(10);
		// chassis.cancelMotion();
    }
	left_motors.brake();
	right_motors.brake();
}


// volatile double g_carrotX = 0.0;
// volatile double g_carrotY = 0.0;
// volatile double g_carrotT = 0.0;
// volatile bool   g_carrotValid = false;

// void follow(const QuinticHermiteSpline& spline, int timeout, Params params) {
//     int startTime = pros::millis();
//     const Point2 endPoint = spline.getPointAt(1.0f);
//     float tPrev = -1.0f;

//     lateralPID.reset();
//     angularPID.reset();

//     // Make sure drivetrain is not actively driving
//     left_motors.brake();
//     right_motors.brake();

//     while (true) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         if (currentPoint.getDistanceTo(endPoint) <= params.exitDistance) break;

//         float t = spline.getClosestParameterTo(currentPoint, tPrev);
//         tPrev = t;

//         Point2 closestPoint = spline.getPointAt(t);

//         Line endTangent = spline.getTangentLineAt(1.0f);
//         Line closestTangent = spline.getTangentLineAt(t);

//         Vector2 tangentVector = spline.getFirstDerivativeAt(t);
//         Vector2 distanceVector = currentPoint - closestPoint;

//         float signedXTE =
//             currentPoint.getDistanceTo(closestPoint) *
//             getSignOf(tangentVector.getCrossProductOf(distanceVector));

//         float theta = params.crossTrackGain * signedXTE * spline.getCurvatureAt(t);
//         closestTangent = closestTangent.withRotation(theta, closestPoint);

//         Point2 carrotPoint;
//         if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
//             if (t < params.endTangentThreshold) {
//                 Vector2 d = closestTangent.d / closestTangent.d.getMagnitude();
//                 carrotPoint = closestPoint + d * params.lookaheadDistance;
//             } else {
//                 Vector2 d = endTangent.d / endTangent.d.getMagnitude();
//                 carrotPoint = endTangent.p + d * params.lookaheadDistance;
//             }
//         } else {
//             carrotPoint = endTangent.getIntersectionWith(closestTangent);
//         }

//         Vector2 carrotVector = carrotPoint - closestPoint;
//         if (tangentVector.getDotProductOf(carrotVector) < 0.0f)
//             carrotPoint = carrotPoint.getReflectedAcross(closestPoint);

// 		float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
//         float targetAngle = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
//         float angularError = getAngleError(targetAngle, currentAngle);

//         // Publish carrot point for the brain screen task
//         g_carrotX = carrotPoint.x;
//         g_carrotY = carrotPoint.y;
//         g_carrotT = angularError;
//         g_carrotValid = true;

//         // IMPORTANT: do NOT move the robot
//         left_motors.brake();
//         right_motors.brake();

//         pros::delay(10);
//     }

//     left_motors.brake();
//     right_motors.brake();
//     g_carrotValid = false; // optional: hide when done
// }


void testing() {
	chassis.setPose(-40, 0, 90);
	follow({
		{-40, 0}, // P0
		{20, 0},  // T0
		{0, 30}, // P1
		{60, 30}  // T1
	}, 100000);
    // chassis.setPose(-33, 8, 90);

    // CubicBezier curve(
    //     VecPoint(-33, -8),
    //     VecPoint(14, -33),
    //     VecPoint(47, -24),
    //     VecPoint(14, 19)
    // );

    // follow(curve, true, 10000000);	
}


// float angularVoltageConstant = 2;
// float linearVoltageConstant = 8; 
// void follow(CubicBezier curve, bool forwards, float timeout){
// //    if(splitCurve){
// //         curve.findExtrema();
// //     }
//     float closestTVal = 0.0;
//     float prevClosestTVal = 0.0;
//     float currentPathIndex = 0;
//     float maxPathIndexes = curve.extremaCurves.size(); //length of the curve path thingy
//     CubicBezier currentPath = maxPathIndexes == 0 ? curve : curve.extremaCurves[currentPathIndex];
//     bool exitPath = false; 

//     CMath::Pose endingPoint = CMath::Pose(curve.getPoint(1.0).x, curve.getPoint(1.0).y, 361);
//     int timer = 0;
//     while(timer < timeout){
//         //First phase of the algorithm: find the cross track error and closet t value
// 		lemlib::Pose pose = chassis.getPose();
//         CMath::Pose currentPose = {pose.x, pose.y, 90 - pose.theta}; 
//         if(!forwards) {
//             currentPose.theta += CMath::PI; 
//         }
//         currentPose.theta = CMath::rescale180(currentPose.theta, true);
//         VecPoint currentPoint = VecPoint(currentPose.x, currentPose.y);

//         //previous closest t value is the initial guess
//         while(true){
//             closestTVal = currentPath.smallestDistance(currentPoint, prevClosestTVal);
//             //if the closestTVal is equal to 1.0 (or greater) then we need to move on the next path
//             if(closestTVal >= 0.985){
//                 //we finished entirity of the pat
//                 if(currentPathIndex == maxPathIndexes){
//                     exitPath = true; 
//                     break;
//                 }
//                 //we only finished a portion of the path, and we need to move on to the next portoin
//                 currentPathIndex++; 
//                 currentPath = curve.extremaCurves[currentPathIndex];
//                 prevClosestTVal = 0.0; 
//             }
//             else{ //TVal is between 0 and 1, so we take our closestTVal and dip
//                 break;
//             }
//         }
//         prevClosestTVal = closestTVal; //used as the next estimation next round
        
//         if(exitPath){
//             break;
//         }

//         //signed cross track error, sign of distanceVector x tangentVector = sign of error
//         VecPoint tangentVector = currentPath.getDerivative(closestTVal);
//         VecPoint distanceVector = currentPoint - currentPath.getPoint(closestTVal);
//         float signedCrossTrackError = currentPoint.distance(currentPath.getPoint(closestTVal)); //not signed yet
//         signedCrossTrackError *= CMath::sgn(tangentVector.cross(distanceVector));

//         //phase 2, finding the carrot point
//         Line endPointTangentLine = currentPath.getTangentLine(1.0); //line through the end point
//         Line closestPointLine = currentPath.getTangentLine(closestTVal);

//         //the carrot point that we want to follow
//         VecPoint carrotPoint = endPointTangentLine.intersection(closestPointLine);
//         CMath::Pose carrotPointPose = CMath::Pose(carrotPoint.x, carrotPoint.y, 361);

//         // chassis.moveToPoint(carrotPoint.x, carrotPoint.y, 1000);
// 		// pros::delay(10);
// 		// chassis.cancelMotion();
//         //write code to move towards carrotPoint (or turn towards carrot point)
//         float angularError = CMath::angleError(currentPose.angle(carrotPointPose), currentPose.theta, true);
//         float distanceError = currentPose.distance(endingPoint);

//         float angularPower = angularVoltageConstant * (CMath::radToDeg(angularError));
//         float lateralPower = linearVoltageConstant * (distanceError) * (forwards ? 1 : -1);
//         lateralPower *= fabs(cos(angularError));

//         float leftPower = lateralPower + angularPower;
//         float rightPower = lateralPower - angularPower;

// 		left_motors.move(leftPower);
// 		right_motors.move(rightPower);

//         //MOVE ROBOT WITH THE GIVEN ANGULAR POWER AND LATERAL POWER
//         //DID NOT IMPLEMENT BECAUSE IMPLEMENTATION TO MOVE MOTORS BY VOLTAGE IS DIFFERENT FOR EVERY SYSTEM
        
//         timer += 10;
// 		pros::delay(10);
//     }

// }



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
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	int scraperTime = 2850;
	float matchloader1 = 58;
	float matchloader2 = 57.4;
	float matchloader3 = 55.25;
	float matchloader4 = 62.25;
	int goalTime = 1380;
	int numJiggles = 8;
	chassis.setPose(0, 0, 270);

	odom_lift.toggle();
	pros::delay(300);
	intake_bottom.move(127);
	intake_middle.move(127);
	intake_top.move(60);
	///*
	chassis.moveToPoint(-10, 0, 150, {.maxSpeed=40});
	// left_motors.move_relative(30, 127);
	// right_motors.move_relative(30, 127);
	chassis.waitUntilDone();
	pros::delay(1500);
	// pros::delay(100000000000);
	// chassis.moveToPoint(10, 0, 200, {.forwards=false, .maxSpeed=40});
	chassis.moveToPoint(-100, 0, 1500, {.maxSpeed=60});
	chassis.moveToPoint(10, 0, 250, {.forwards=false, .maxSpeed=40});
	chassis.moveToPoint(-100, 0, 1000, {.maxSpeed=60});
	// chassis.moveToPoint(-40, 0, 1750, {.maxSpeed=100});
	chassis.waitUntilDone();
	if (front_distance.get_distance() < 50 && front_distance_right.get_distance() < 50) {
		chassis.setPose(0, 0, 270);
		// descore.extend();
		// controller.rumble("---");
	}
	//*/
	scraper.extend();

	// // pros::delay(1500);
	chassis.moveToPoint(10, 0, 1000, {.forwards=false});
	float theta = (90 - chassis.getPose().theta - 180) * M_PI / 180;
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	while (chassis.isInMotion() && front_distance.get_distance() * std::cos(theta) < 500) {
		pros::delay(10);
		theta = (90 - chassis.getPose().theta - 180) * M_PI / 180;
	}
	chassis.cancelMotion();
	odom_lift.toggle();
	pros::delay(300);
	chassis.turnToHeading(270, 300);
	chassis.waitUntilDone();
	// chassis.moveToPoint(-100, chassis.getPose().y, 1000, {.maxSpeed=30});
	// while (chassis.isInMotion() && front_distance.get_distance() > 460) {
	// 	pros::delay(10);
	// }
	// chassis.cancelMotion();
	// chassis.waitUntilDone();
	// chassis.moveToPoint(-20, chassis.getPose().y, 1000, {.maxSpeed=25});
	// // while (chassis.isInMotion() && front_distance.get_distance() > 460) {
	// // 	pros::delay(10);
	// // }
	// chassis.cancelMotion();
	// chassis.waitUntilDone();
	// float dist = front_distance.get_distance();
	// if (dist > 458 && dist < 462) {
	// 	chassis.setPose(chassis.getPose().x, chassis.getPose().y, 270);
	// 	descore.extend();
	// }
	// pros::delay(500);
	// float x = -72 + 7.5 + (front_distance.get_distance() / 25.4); // starting angle is 270



	
	theta = (90 - chassis.getPose().theta) * M_PI / 180;
	float x = -71 - ((front_distance.get_distance() - 6.5 * std::tan(theta)) * std::cos(theta) / 25.4) - (5.75 * std::cos(theta));
	float y = 	y = 71 - ((right_distance.get_distance() - (1 * std::tan(theta))) * std::cos(theta - M_PI) / 25.4) - (3.75 * std::cos(theta - M_PI)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));
	chassis.setPose(x, y, chassis.getPose().theta); //first reset





	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	descore.extend();
	scraper.retract();
	// pros::delay(10000000000000000);
	// pros::delay(7500);

	// Point2 current(x, y);
	// Point2 target()
	// pros::delay(100000000000);
	// intake_bottom.move(127);
	// intake_middle.move(127);
	// intake_top.move(127);
	chassis.moveToPoint(-24, 0, 1000, {.forwards=false});
	chassis.turnToPoint(-20, 21, 500);
	chassis.moveToPoint(-20, 21, 1250);
	// chassis.turnToHeading(345, 300);
	chassis.moveToPose(-10.65, 10.75, 315, 2000, {.forwards=false});
	chassis.waitUntilDone();
	scraper.extend();
	hood.extend();
	pros::delay(200);
	hood.retract();
	intake_bottom.move(0);
	intake_middle.move(-127);
	intake_top.move(-127);
	pros::delay(125);
	intake_top.move_velocity(-70);
	intake_middle.move_velocity(60);
	intake_bottom.move_velocity(600);
	pros::delay(3525); //make 4 seconds	
	intake_middle.move(-127);
	pros::delay(100);
	intake_middle.move(127);
	pros::delay(375);
	intake_top.brake();
	intake_middle.brake();
	intake_bottom.brake();
	// pros::delay(1000000000000);
	// pros::delay(100000000000000000);
	// intake_bottom.move(127);
	// intake_middle.move(127);
	
	// pros::delay(10000000000);
	chassis.moveToPoint(-45, 46.7, 1500); // first matchloader
	chassis.waitUntilDone();
	intake_middle.move(127);
	intake_bottom.move(127);
	intake_top.move(127);
	// scraper.extend();
	chassis.turnToHeading(270, 500); // try turning to the point below
	chassis.waitUntilDone();
	// theta = (90 - chassis.getPose().theta) * M_PI / 180;
	// y = 71 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (3.75 * std::cos(theta));
	// chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);
	// int time = pros::millis();
	chassis.moveToPoint(-matchloader1, 48.4, scraperTime - 1800, {.maxSpeed=60});
	chassis.waitUntilDone();
	for (int i = 0; i < numJiggles; ++i) {
		chassis.turnToHeading(278, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(262, 100);
		chassis.waitUntilDone();
	}
	// chassis.cancelAllMotions();
	// time = scraperTime - (pros::millis() - time);
	// if (time > 0) pros::delay(time);
		// pros::delay(100000000000);

	// chassis.turnToHeading(270, 250);

	// pros::delay(5000);
	// pros::delay(scraperTime);

	// pros::delay(2500);

	// follow({
	// 	{-53, 48.5}, // P0
	// 	{-53, 64},  // T0
	// 	{0, 59.25}, // P1
	// 	{32, 59.25}  // T1
	// }, 5000, {.forwards=false});

	// pros::delay(10000000000000000);
	chassis.moveToPoint(-28, 63.5, 1250, {.forwards=false});
	chassis.waitUntilDone();
	scraper.retract();
	chassis.turnToHeading(267, 500);
	// chassis.waitUntilDone();
	// theta = (90 - chassis.getPose().theta) * M_PI / 180;
	// x = -71 - (front_distance.get_distance() * std::cos(theta) / 25.4) - (6.5 * std::cos(theta));
	// // x = -71 - ((front_distance.get_distance() - 6.25 * std::tan(theta + M_PI)) * std::cos(theta) / 25.4) - (6.5 * std::cos(theta));

	// // x = 72 - (front_distance.get_distance() * std::cos(theta) / 25.4) - (7.5 * std::cos(theta));
	// y = 71 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (4.5 * std::cos(theta)); // second reset
	// chassis.setPose(x, y, chassis.getPose().theta);
	// pros::delay(10000000000000);
	// follow({
	// 	{-36, 62}, // P0
	// 	{-0, 61.2},  // T0
	// 	{40, 49}, // P1
	// 	{40, 9.6}  // T1
	// }, 5000, {.forwards=false});
	// descore.extend();
	chassis.moveToPoint(40, 62, 1800, {.forwards=false});
	chassis.turnToHeading(0, 500);
	chassis.moveToPoint(chassis.getPose().x, 70, 750);
	chassis.waitUntilDone();
	x = 71 - 6.75 - (right_distance.get_distance() / 25.4);
	y = 71 - 7.5;
	chassis.setPose(x, y, 0);

	// chassis.moveToPoint(40, 62, 2000, {.forwards=false});
	// chassis.waitUntilDone();
	// chassis.turnToHeading(135, 1000);
	chassis.moveToPoint(38, 49, 1000, {.forwards=false});
	chassis.turnToHeading(90, 500);
	chassis.moveToPoint(25, 48, 1000, {.forwards=false});
	// chassis.waitUntilDone();
	chassis.turnToHeading(90, 200);
	hood.extend();
	scraper.extend();
	move_intake(-127);
	pros::delay(150);
	move_intake(127);
	pros::delay(goalTime);
	// descore.retract();
	// time = pros::millis();
	// time = pros::millis();
	chassis.moveToPoint(matchloader2, 47.4, scraperTime - 1600, {.maxSpeed=60});
	intake_top.move(-127);
	chassis.waitUntil(10);
	hood.retract();
	intake_top.move(127);
	

	// pros::delay(scraperTime - (pros::millis() - time));
	chassis.waitUntilDone();
	for (int i = 0; i < numJiggles - 1; ++i) {
		chassis.turnToHeading(98, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(82, 100);
		chassis.waitUntilDone();
	}
	// chassis.turnToHeading(90, 250);
	// chassis.waitUntilDone();
	// time = scraperTime - (pros::millis() - time);
	// if (time > 0) pros::delay(time);
	// chassis.waitUntilDone();
	// pros::delay(scraperTime);

	// chassis.waitUntilDone();
	// pros::delay(2500);
	chassis.moveToPoint(25, 48.05, 2000, {.forwards=false});
	chassis.waitUntil(20);
	hood.extend();
	// scraper.retract();
	chassis.turnToHeading(90, 200);
	chassis.waitUntilDone();
	pros::delay(goalTime);
	chassis.turnToPoint(42, -46.8, 650);
	chassis.waitUntilDone();
	hood.retract();
	chassis.moveToPoint(42, -46.8, 2000);
	chassis.waitUntilDone();
	// scraper.extend();
	chassis.turnToHeading(90, 750);
	// time = pros::millis();
	// time = pros::millis();

	chassis.moveToPoint(matchloader3, -47.2, scraperTime - 1700, {.maxSpeed=60});
	chassis.waitUntilDone();
	for (int i = 0; i < numJiggles - 1; ++i) {
		chassis.turnToHeading(98, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(82, 100);
		chassis.waitUntilDone();
	}
	// time = scraperTime - (pros::millis() - time)
	// if (time > 0) pros::delay(time);
	// chassis.waitUntilDone();
	// pros::delay(scraperTime - (pros::millis() - time));
	// chassis.turnToHeading(90, 250);
	// chassis.waitUntilDone();
	// pros::delay(scraperTime);
	// pros::delay(2200);
	//second long goal
	chassis.moveToPoint(26, -63, 1250, {.forwards=false});
	chassis.waitUntilDone();
	scraper.retract();
	// descore.extend();
	chassis.turnToHeading(87, 500);
	chassis.waitUntilDone();
	// theta = (90 - chassis.getPose().theta) * M_PI / 180;
	// x = 71 - (front_distance.get_distance() * std::cos(theta) / 25.4) - (6.5 * std::cos(theta));
	// // x = 71 - ((front_distance.get_distance() - 6.25 * std::tan(theta + M_PI)) * std::cos(theta) / 25.4) - (6.5 * std::cos(theta));
	// y = -71 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (4.5 * std::cos(theta)); // third reset
	// chassis.setPose(x, y, chassis.getPose().theta);
	// descore.extend();
	// follow({
	// 	{-36, 62}, // P0
	// 	{-0, 61.2},  // T0
	// 	{40, 49}, // P1
	// 	{40, 9.6}  // T1
	// }, 5000, {.forwards=false});
	// pros::delay(100000000000000);
	chassis.moveToPoint(-43, -63, 1800, {.forwards=false});
	chassis.turnToHeading(180, 500);
	chassis.moveToPoint(chassis.getPose().x, -70, 750);
	chassis.waitUntilDone();
	x = -71 + 6.75 + (right_distance.get_distance() / 25.4);
	y = -71 + 7.5;
	chassis.setPose(x, y, 180);
	// chassis.turnToHeading(135, 1000);
	chassis.moveToPoint(-38, -48.95, 1000, {.forwards=false});
	chassis.turnToHeading(270, 500);
	chassis.moveToPoint(-25, -47.9, 1000, {.forwards=false});
	// chassis.waitUntilDone();
	chassis.turnToHeading(270, 200);

	hood.extend();
	scraper.extend();
	move_intake(-127);
	pros::delay(150);
	move_intake(127);
	pros::delay(goalTime);
	// descore.retract();
	// time = pros::millis();
	// time = pros::millis();
	chassis.moveToPoint(-matchloader4, -47.4, scraperTime - 1700, {.maxSpeed=60});
	intake_top.move(-127);
	chassis.waitUntil(10);
	hood.retract();
	intake_top.move(127);
	chassis.waitUntilDone();
	// time = scraperTime - (pros::millis() - time);
	// if (time > 0) pros::delay(time);
	for (int i = 0; i < numJiggles; ++i) {
		chassis.turnToHeading(278, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(262, 100);
		chassis.waitUntilDone();
	}
	// pros::delay(scraperTime - (pros::millis() - time));
	// chassis.turnToHeading(270, 250);
	// chassis.waitUntilDone();
	// pros::delay(scraperTime);
	chassis.moveToPoint(-25, -47.95, 1750, {.forwards=false});
	chassis.waitUntil(20);
	hood.extend();
	scraper.retract();
	chassis.turnToHeading(270, 200);
	chassis.waitUntilDone();
	pros::delay(goalTime);

	//parking zone
	chassis.moveToPoint(-62, -27, 1200);
	chassis.waitUntilDone();
	hood.retract();
	chassis.turnToHeading(345, 500);
	chassis.waitUntilDone();
	// intake_bottom.move(-127);
	odom_lift.toggle();
	chassis.moveToPoint(-110.3, 70.3, 1300);
	move_intake(-127);
	// while (chassis.isInMotion() && front_distance_right.get_distance() > 1650) {
	// 	pros::delay(10);
	// }
	// chassis.cancelMotion();

	// chassis.setPose(44.5, 8, 0);
    // //lower scraper
	// // scraper.extend();
    // intake_bottom.move(127);
	// intake_middle.move(127);
	// // intake_top.move(127);
    // followScraper(Trajectory({
    //     {Pose(44.5, 8, 90), 30},
    //     {Pose(58, 42, 355), 40}
    // }, constraints), true);
	// // intake_bottom.move(127);
    // // chassis.moveToPose(44.5, 48, 0, 1000);
    // // chassis.turnToHeading(90, 1000);
    // chassis.moveToPose(70, chassis.getPose().y, 90, 1200);
    // chassis.moveToPose(30, 48.5, 90, 3000, {.forwards=false});
    // //raise hood
	// // intake_bottom.move(127);

    // chassis.waitUntilDone();
	// hood.extend();
	// intake_top.move(127);
    // // intake_middle.move(127);
    // pros::delay(3000);
    // // intake_middle.move(0);
    // // intake_top.move(0);
    // //close hood
	// intake_top.move(0);
	// scraper.retract();
	
	// // chassis.setPose(0, 0, 0);
	// chassis.moveToPose(63.5, 22, 180, 2000, {.lead=0.4});
	// chassis.waitUntilDone();
	// odom_lift.toggle();
	// chassis.moveToPose(63.5, -77, 180, 1100);
	// intake_bottom.move(-127);
}

void solo_awp_push() {
    chassis.setPose(-47, -7.5, 0);

    move_intake(127);
    chassis.moveToPoint(-47, 5, 500);
    // chassis.waitUntilDone();
    chassis.moveToPoint(-47, -45.4, 1350, {.forwards=false});
    pros::delay(500);
    scraper.extend();
    chassis.waitUntilDone();
    chassis.turnToHeading(270, 450);
    chassis.waitUntilDone();
    chassis.moveToPoint(-60, -46.45, 1200, {.maxSpeed=80});
    chassis.waitUntilDone();
    // pros::delay(300);s
    chassis.moveToPoint(-28, -47.15, 1800, {.forwards=false, .maxSpeed=80});
    chassis.waitUntil(20);
	hood.extend();
	scraper.retract();
	chassis.waitUntilDone();
	// pros::delay(700);
    // hood.extend();
    // move_intake(127);
    // scraper.retract();
    // chassis.waitUntilDone();
    // pros::delay(500);
	move_intake(0);
    chassis.turnToPoint(-23.75, -22, 650);
    chassis.waitUntilDone();
	hood.retract();
    move_intake(-127, -127, 127);
    chassis.moveToPoint(-23.75, -22, 700);
    pros::delay(350);
    scraper.extend();
    chassis.waitUntilDone();
    // pros::delay(300);
	// chassis.moveToPose(-11, -11.5, 315, 700);
    // chassis.moveToPoint(-10, -10, 700);
    // chassis.waitUntilDone();
    // move_intake(-110);
    // pros::delay(400);
	// move_intake(0);

    // chassis.moveToPoint(-24, -24, 700, {.forwards=false});
    // chassis.waitUntilDone();
    chassis.turnToPoint(-20, 24, 300);
    chassis.waitUntilDone();
    move_intake(127);
    // hood.retract();
    scraper.retract();
    chassis.moveToPoint(-20, 25, 1300, {.maxSpeed=100});
    pros::delay(690);
    scraper.extend();
    chassis.waitUntilDone();
    // pros::delay(300);
    chassis.turnToHeading(315, 350);
    chassis.waitUntilDone();
    chassis.moveToPoint(-8.5, 11.5, 800, {.forwards=false});
    pros::delay(600);
    move_intake(-127);
    chassis.waitUntilDone();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    move_intake(-127, 127, 0);
	pros::delay(500);

	// move_intake(-80, -80, 127);
	chassis.moveToPoint(-46, 47.95, 1350, {.maxSpeed=100});
	intake_top.move(127);
	intake_middle.move(-127);
	intake_bottom.move(127);
	chassis.waitUntilDone();
	left_motors.brake();
	right_motors.brake();
	move_intake(127);
	float theta = (90 - chassis.getPose().theta) * M_PI / 180;
	float y = 71 - ((right_distance.get_distance() - (1 * std::tan(theta))) * std::cos(theta - M_PI) / 25.4) - (3.75 * std::cos(theta - M_PI)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));
	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta); //first reset
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	// chassis.turnToPoint(-58, 47.5, 500);
	chassis.turnToHeading(270, 400);
	chassis.waitUntilDone();
	// pros::delay(10000000000000000000);
	chassis.moveToPoint(-57, 47.7, 1100, {.maxSpeed=80});
	chassis.waitUntilDone();
	chassis.moveToPoint(-25, 47.85, 2000, {.forwards=false});
	chassis.waitUntil(20);
	hood.extend();
	// chassis.turnToHeading(270, 1000);
	// scraper.retract();
	// chassis.waitUntilDone();
}
// void solo_awp_push() {
//     chassis.setPose(-47, -7.5, 0);

//     move_intake(127);
//     chassis.moveToPoint(-47, 5, 500);
//     chassis.waitUntilDone();
//     chassis.moveToPoint(-47, -46, 1400, {.forwards=false});
//     pros::delay(500);
//     scraper.extend();
//     chassis.waitUntilDone();
//     chassis.turnToHeading(270, 450);
//     chassis.waitUntilDone();
//     chassis.moveToPoint(-60, -46.25, 1200, {.maxSpeed=80});
//     chassis.waitUntilDone();
//     pros::delay(300);
//     chassis.moveToPoint(-30, -47, 1700, {.forwards=false, .maxSpeed=80});
//     pros::delay(700);
//     hood.extend();
//     move_intake(127);
//     scraper.retract();
//     chassis.waitUntilDone();
//     // pros::delay(500);

//     chassis.turnToPoint(-23.5, -22, 650);
//     chassis.waitUntilDone();
//     move_intake(-127, -127, 127);
//     chassis.moveToPoint(-23.5, -22, 800);
//     pros::delay(400);
//     scraper.extend();
//     chassis.waitUntilDone();
//     // pros::delay(300);
// 	// chassis.moveToPose(-11, -11.5, 315, 700);
//     // chassis.moveToPoint(-10, -10, 700);
//     // chassis.waitUntilDone();
//     // move_intake(-110);
//     // pros::delay(400);
// 	// move_intake(0);

//     // chassis.moveToPoint(-24, -24, 700, {.forwards=false});
//     // chassis.waitUntilDone();
//     chassis.turnToPoint(-20, 24, 300);
//     chassis.waitUntilDone();
//     move_intake(127);
//     hood.retract();
//     scraper.retract();
//     chassis.moveToPoint(-20, 24, 1400, {.maxSpeed=100});
//     pros::delay(700);
//     scraper.extend();
//     chassis.waitUntilDone();
//     // pros::delay(300);
//     chassis.turnToHeading(315, 350);
//     chassis.waitUntilDone();
//     chassis.moveToPoint(-8.5, 12, 800, {.forwards=false});
//     pros::delay(700);
//     move_intake(-127);
//     chassis.waitUntilDone();
//     move_intake(-80, 80, 127);
// 	pros::delay(500);

// 	move_intake(100, -100, 0);
// 	chassis.moveToPoint(-47.5, 44.25, 1000);
// 	chassis.waitUntilDone();
// 	move_intake(127);
// 	// chassis.turnToPoint(-58, 47.5, 500);
// 	chassis.turnToHeading(270, 500);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(-58.5, 47.25, 1000);
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(-29, 47.5, 2000, {.forwards=false});
// 	pros::delay(900);
// 	move_intake(127);
// 	hood.extend();
// 	chassis.waitUntilDone();
// }




void move_forward() {
	chassis.setPose(0, 0, 0);
	chassis.moveToPose(0, 5, 0, 5000);
}


void solo_awp() {
	chassis.setPose(46.239, 6.5, 180);
	//turn on color sort light
	// chassis.moveToPoint(46.239, 47.5, 10000050);
	// pros::delay(5000000);
	chassis.moveToPoint(46.239, -3.25, 500);

	chassis.moveToPoint(46.239, 44.75, 1200, {.forwards=false});
	intake_top.move(127);
	intake_middle.move(127);
	intake_bottom.move(127);
	scraper.extend();

	// chassis.waitUntilDone();
	// chassis.waitUntilDone();
	// pros::delay(5000);
	// pros::delay(10000000000000);
	chassis.turnToHeading(90, 350);

	// pros::delay(1000000);
	// pros::delay(5000);
	chassis.moveToPoint(62, 45, 1000, {.maxSpeed=80});
	chassis.waitUntilDone();
	// pros::delay(230);
	// move_intake(0);
	// pros::delay(10000000000000000);
	// pros::delay(5000);
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	chassis.moveToPoint(28, 45, 2100, {.forwards=false, .maxSpeed=80});
	chassis.waitUntil(20);
	hood.extend();
	scraper.retract();
	chassis.waitUntilDone();
	// pros::delay(100000000);

	// waitUntilRed(2000);
	// intake_top.move(0);
	// chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	// chassis.setPose(29.7, 49, 90);
	// chassis.turnToHeading(202, 500);
	// chassis.turnToPoint(27.3, 29.4, 600, {.earlyExitRange=15});
	// chassis.turnToHeading(200, 1000, {.maxSpeed=75});

	// chassis.swingToHeading(200, lemlib::DriveSide::RIGHT, 1000, {.maxSpeed=80});
	// chassis.moveToPose(22.7, 15.5, 180, 1800);
	chassis.swingToPoint(22, 24.5, lemlib::DriveSide::RIGHT, 750);
	chassis.moveToPoint(22, 24.5, 750);


	while (chassis.isInMotion() && chassis.getPose().y > 32) {
        pros::delay(10);
    }
	scraper.extend();
	// pros::delay(10000000000);

	// chassis.cancelMotion();
	chassis.waitUntilDone();
	// scraper.extend();
	hood.retract();


	// chassis.waitUntilDone();
	// scraper.extend();
	chassis.turnToHeading(180, 275, {.earlyExitRange=5});
	chassis.waitUntilDone();
	scraper.retract();
	// pros::delay(10000000000);

	chassis.moveToPoint(21, -20, 1300);
	while (chassis.isInMotion() && chassis.getPose().y > -8.67) {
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
	// pros::delay(1000000000);
	chassis.moveToPoint(10.7, -10.6, 900, {.forwards=false});
	chassis.waitUntilDone();
	intake_top.move(-80);
	intake_middle.move(-127);
	intake_bottom.move(-127);
	chassis.turnToHeading(135, 200);
	// pros::delay(1000000000000);
	// chassis.setPose(11, -9, 135);
	// chassis.moveToPose(11, -9.75, 135, 3000, {.forwards=false});
	chassis.waitUntilDone();
	// pros::delay(150);
	intake_middle.move(127);
	intake_bottom.move(127);
	pros::delay(500);
	// intake_middle.move(-60);
	// intake_bottom.move(-60);
	// intake_top.move(-60);
	// pros::delay(1000000000000);
	// scraper.retract();
	chassis.moveToPoint(43, -43, 1150);
	// intake_group.move(-90);
	intake_middle.move_relative(-90, 100);
	intake_bottom.move(80);
	chassis.waitUntilDone();
	intake_top.move(127);
	intake_middle.move(127);
	intake_bottom.move(127);

	// pros::delay(10000000000);
	chassis.waitUntilDone();
	// scraper.extend();
	chassis.turnToHeading(90, 250);
	chassis.moveToPoint(60, -46.9, 1100, {.maxSpeed=70});
	chassis.waitUntilDone();
	pros::delay(200);
	chassis.moveToPoint(24, -46.9, 1750, {.forwards=false, .maxSpeed=80});
	chassis.waitUntil(20);
	hood.extend();
}

void four_right() {
	chassis.setPose(44.5, 14, 270);
	move_intake(127);
	descore.extend();
	chassis.moveToPoint(17, 25.5, 1200, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();
	descore.retract();
	chassis.turnToHeading(225, 500);
	chassis.waitUntilDone();
	move_intake(127);
	chassis.moveToPoint(38, 47.5, 800, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	float y = 70.5 - (left_distance.get_distance() * std::cos(theta) / 25.4) - (4.25 * std::cos(theta));
	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);

	chassis.moveToPoint(25, 48.5, 800, {.forwards=false});
	chassis.waitUntilDone();

	// smartDriveToPoint(25, 48.5, 800);
	hood.extend();
	move_intake(127);
	pros::delay(850);
	
	chassis.moveToPoint(44, 47.5, 600);
	chassis.waitUntilDone();
	move_intake(0);
	chassis.turnToHeading(50, 400);
	chassis.waitUntilDone();
	chassis.moveToPose(8, 38.5, 90, 2000, {.forwards=false});
	chassis.waitUntilDone();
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