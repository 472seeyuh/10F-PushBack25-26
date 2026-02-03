#include "lemlib/chassis/chassis.hpp"
#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "ports.h"
#include "pros/abstract_motor.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "autos.hpp"
#include "pros/motors.h"
// #include "testing/CubicBezier.hpp"
// #include "testing/Pose.hpp"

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
	// chassis.moveToPoint(18, -23.5, 200);
	// chassis.waitUntilDone();
	chassis.turnToPoint(40, -45.9, 400, {.forwards=false});
	chassis.waitUntilDone();
	move_intake(127);
	chassis.moveToPoint(40, -45.9, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 750);
	chassis.waitUntilDone();
	
	float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	float y = -70.5 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (4.25 * std::cos(theta));
	// float y = -70.5 + ((right_distance.get_distance() - (1 * std::tan(theta))) * std::cos(theta) / 25.4) - (3.75 * std::cos(theta)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));

	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);
	scraper.extend();

	// pros::delay(1000000000000);

	chassis.moveToPose(12, -47.15, 90, 2000, {.forwards=false});
	pros::delay(900);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	scraper.extend();
	// pros::delay(100); // scores in long goal
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	chassis.moveToPoint(60, -47.15, 1400, {.maxSpeed=60});
	pros::delay(300);
	hood.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	// chassis.turnToHeading(70, 100);
	// chassis.waitUntilDone();
	// chassis.turnToHeading(110, 100);
	// chassis.waitUntilDone();
	// chassis.turnToHeading(70, 100);
	// chassis.waitUntilDone();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

	chassis.moveToPoint(48, -46.5, 500, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 300);
	chassis.moveToPoint(9.5, -11, 1250, {.forwards=false, .maxSpeed=100});
	chassis.waitUntilDone();
	chassis.turnToHeading(135, 100);
	chassis.waitUntilDone();
	move_intake(-127);
	pros::delay(200);
	move_intake(-127, 127, 127);
	pros::delay(800);
	move_intake(0);
	scraper.retract();
	hood.retract();
	descore.retract();
	chassis.moveToPoint(32, -33.3, 1250);
	chassis.waitUntilDone();
	chassis.turnToPoint(72, -23.5, 1000, {.direction=AngularDirection::CCW_COUNTERCLOCKWISE});
	chassis.waitUntilDone();
	chassis.moveToPoint(8, -42, 600, {.forwards=false, .minSpeed=120});
	pros::delay(200);
	descore.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 300);
	chassis.waitUntilDone();
	// chassis.moveToPoint(chassi)
}


void right_auto() {
	chassis.setPose(44.5, 14, 270);
	move_intake(127);
	descore.extend();
	chassis.moveToPoint(17, 25.5, 1300, {.maxSpeed=67});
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
	chassis.turnToHeading(225, 600);
	chassis.waitUntilDone();
	move_intake(127);
	chassis.moveToPoint(38, 47.2, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	// float theta = (90 - chassis.getPose().theta) * M_PI / 180;

	// float y = 70.5 - (left_distance.get_distance() * std::cos(theta) / 25.4) - (4.25 * std::cos(theta));
	// chassis.setPose(chassis.getPose().05852x, y, chassis.getPose().theta);

	chassis.moveToPose(12, 47.7, 90, 2000, {.forwards=false});
	pros::delay(800);
	hood.extend();
	move_intake(127);
	chassis.waitUntilDone();
	scraper.extend();
	// pros::delay(100);

	move_intake(-127, -127, 127);
	chassis.moveToPoint(60, 47.25, 1350, {.maxSpeed=60});
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(70, 100);
	chassis.waitUntilDone();
	chassis.turnToHeading(110, 100);
	chassis.waitUntilDone();
	// chassis.turnToHeading(70, 100);
	// chassis.waitUntilDone();
	// chassis.turnToHeading(110, 100);
	// chassis.waitUntilDone();
	// chassis.turnToHeading(70, 100);
	// chassis.waitUntilDone();
	chassis.moveToPoint(48, 47.5, 500, {.forwards=false});
	chassis.waitUntilDone();
	chassis.turnToHeading(225, 600);
	chassis.moveToPoint(6.5, 11, 1150, {.forwards=true, .maxSpeed=90});
	scraper.retract();
	pros::delay(300);
	move_intake(-90);
	chassis.waitUntilDone();
	chassis.turnToHeading(225, 200);

	pros::delay(2000);
	move_intake(0);
	scraper.retract();
	chassis.moveToPoint(33.75, 33, 1250, {.forwards=false});
	chassis.waitUntilDone();
	descore.retract();
	// chassis.turnToHeading(110, 650);
	// descore.extend();
	chassis.turnToPoint(72, 23.5, 1000, {.direction=AngularDirection::CCW_COUNTERCLOCKWISE});
	chassis.waitUntilDone();
	chassis.moveToPoint(8, 42, 600, {.forwards=false});
	// pros::delay(200);
	// descore.retract();
	chassis.waitUntilDone();
	chassis.turnToHeading(100, 300);
	chassis.waitUntilDone();
}

// static inline float getWrappedAngle(float deg) {
//     deg = std::fmod(deg, 360.0f);
//     if (deg < 0) deg += 360.0f;
//     return deg;
// }
// static inline float getAngleError(float targetDeg, float currentDeg) {
//     targetDeg = getWrappedAngle(targetDeg);
//     currentDeg = getWrappedAngle(currentDeg);
//     float diff = targetDeg - currentDeg;
//     diff = std::fmod(diff + 180.0f, 360.0f);
//     if (diff < 0) diff += 360.0f;
//     return diff - 180.0f;
// }
// static inline int getSignOf(float x) { return (x > 0) - (x < 0); }

// int getSignOf(float n) {
//     return (n > 0) - (n < 0);
// }

// static inline float wrap360(float deg) {
//     deg = std::fmod(deg, 360.0f);
//     if (deg < 0) deg += 360.0f;
//     return deg;
// }

// float getAngleError(float targetDeg, float currentDeg) {
//     targetDeg  = wrap360(targetDeg);
//     currentDeg = wrap360(currentDeg);

//     float diff = targetDeg - currentDeg;

//     // wrap to [-180, 180]
//     diff = std::fmod(diff + 180.0f, 360.0f);
//     if (diff < 0) diff += 360.0f;
//     return diff - 180.0f;
// }


// float getAngleError(float target, float current) { // IN RADIANS?
//     target = std::fmod(std::fmod(target, 2 * M_PI) + 2 * M_PI, 2 * M_PI);
//     return std::remainder(target - current, 2 * M_PI);
// }

// lemlib::PID lateralPID(lateral_controller.kP, lateral_controller.kI, lateral_controller.kD, lateral_controller.windupRange, true);
// lemlib::PID angularPID(angular_controller.kP, angular_controller.kI, angular_controller.kD, angular_controller.windupRange, true);


// int sgn (float num) {
//     if (num >= 0) return 1;
//     else return -1;
// }

// float find_min_angle(float absTargetAngle, float currentHeading) {
//     float minAngle = absTargetAngle - currentHeading;
//     if (minAngle > 180 || minAngle < -180) minAngle = -1 * sgn(minAngle) * (360 - std::fabs(minAngle));
// 	return minAngle;
// }

/*void follow(const QuinticHermiteSpline& spline, int timeout, Params params) { // fake
    const int startTime = pros::millis();
	int lastTime = startTime;

	int smallExitTime = 0;
	int largeExitTime = 0;
	int velocityExitTime = 0;
	int angleExitTime = 0;

	Point2 prevPoint = spline.getPointAt(0.0f);
    const Point2 endPoint = spline.getPointAt(1.0f);
	const float endAngle = spline.getFirstDerivativeAt(1.0f).getAngle() * 180.0f / M_PI + (params.forwards ? 0 : 180.0f);

    float tPrev = -1.0f;
    bool close = false;

    while (true) {
        lemlib::Pose pose = chassis.getPose();
        Point2 currentPoint(pose.x, pose.y);

		// if (pose.x > -20) break; // better exit condition

        float tClosest = spline.getClosestParameterTo(currentPoint, tPrev);
        tPrev = tClosest;

        Point2 closestPoint = spline.getPointAt(tClosest);

        float curvature = spline.getCurvatureAt(tClosest);
        float scaledLookahead = params.lookaheadDistance / (1.0f + std::fabs(curvature) * params.curvatureGain);
		
		// Switch to settling based on DISTANCE-TO-END (UNSCALED lookahead), not t
		// try using scaledLookahead too for closeness
        if (!close && currentPoint.getDistanceTo(endPoint) < params.lookaheadDistance) close = true;
		
        Point2 carrotPoint;
        if (close) carrotPoint = endPoint;
        else {
            Point2 hit;
            bool hasIntersection = findLookaheadIntersection(spline, currentPoint, tClosest, scaledLookahead, hit);
            if (hasIntersection) carrotPoint = hit;
            else carrotPoint = closestPoint;
        }

        float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
        float targetAngle  = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;

        float angularError = close
            ? getAngleError(endAngle * 180.0f / M_PI, currentAngle)
            : getAngleError(targetAngle, currentAngle);

		float lateralError = spline.getArcLengthBetween(tClosest, 1.0f) * std::fabs(std::cos(angularError * M_PI / 180.0f));
		
		// const int currentTime = pros::millis();
		// int deltaTime = currentTime - lastTime;
		// lastTime = currentTime;

		// auto leftVelocities  = left_motors.get_actual_velocity_all();
		// auto rightVelocities = right_motors.get_actual_velocity_all();

		// bool still = true;
		// if (!checkIfStill(leftVelocities, params) || !checkIfStill(rightVelocities, params)) still = false;

		// const bool inSmallExitRange = (lateralError <= params.smallExitRange);
		// const bool inLargeExitRange = (lateralError <= params.largeExitRange);

		// if (inSmallExitRange) smallExitTime += deltaTime;
		// else smallExitTime = 0;

		// if (inSmallExitRange) largeExitTime = 0;
		// else if (inLargeExitRange) largeExitTime += deltaTime;
		// else largeExitTime = 0;

		// if (still) velocityExitTime += deltaTime;
		// else velocityExitTime = 0;

		// if (std::fabs(angularError) <= params.angleExitRange) angleExitTime += deltaTime;
		// else angleExitTime = 0;

		// const bool smallExit = (smallExitTime >= params.smallExitTimeout);
		// const bool largeExit = (largeExitTime   >= params.largeExitTimeout);
		// const bool velocityExit = (velocityExitTime >= params.velocityExitTimeout);
		// const bool angleExit = (angleExitTime >= params.angleExitTimeout);

		// // if (currentTime - startTime >= timeout || ((smallExit || largeExit) && angleExit) || velocityExit) break;
		// if (currentTime - startTime >= timeout || smallExit || largeExit) break;


		float lateralPower;
		if (!close) lateralPower = params.maxPower / (1.0f + params.curvatureGain * curvature);
		else lateralPower = params.linearGain * lateralError;

		lateralPower *= (params.forwards ? 1.0f : -1.0f);
		float angularPower = params.angularGain * angularError;

        float leftPower  = lateralPower - angularPower;
        float rightPower = lateralPower + angularPower;

        float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
        if (ratio > 1.0f) {
            leftPower  /= ratio;
            rightPower /= ratio;
        }

        left_motors.move(leftPower);
        right_motors.move(rightPower);

        pros::delay(10);
    }

    left_motors.brake();
    right_motors.brake();
}*/

// void follow(const QuinticHermiteSpline& spline, int timeout, Params params) {
//     const int startTime = pros::millis();

//     const Point2  endPoint   = spline.getPointAt(1.0f);
//     const Vector2 endTangent = spline.getFirstDerivativeAt(1.0f);

//     float tPrev = -1.0f;
//     bool close = false;

// 	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

//     while (pros::millis() - startTime < timeout) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         // close when within closeDistance of the END POINT
//         float distance = currentPoint.getDistanceTo(endPoint);
//         if (!close && distance <= params.closeDistance) close = true;

//         // (optional) hard exit when at end
//         if (distance <= params.exitDistance) break; // when it crosses the perpendicular

//         // closest point on spline
//         const float t = spline.getClosestParameterTo(currentPoint, tPrev);
//         tPrev = t;

//         Point2  closestPoint  = spline.getPointAt(t);
//         Vector2 tangentVector = spline.getFirstDerivativeAt(t);

//         // curvature at closest point
//         float curvature = spline.getCurvatureAt(t);

//         // signed cross-track error relative to tangent at closest point
//         Vector2 distanceVector = currentPoint - closestPoint;
//         float signedXTE = currentPoint.getDistanceTo(closestPoint) *
//                           getSignOf(distanceVector.getCrossProductOf(tangentVector));
		
// 		if (!close) tangentVector = tangentVector.getRotatedBy(params.crossTrackGain * signedXTE * curvature);

//         // target heading = tangent angle at closest point (deg)
//         float targetAngle = tangentVector.getAngle() * 180.0f / M_PI;

//         // rotate/bias heading by signed XTE * curvature when NOT close
//         // (theta is in radians; convert to degrees and add to heading)
//         // if (!close) targetAngle += params.crossTrackGain * signedXTE * curvature; //* 180.0f / M_PI;

//         // current robot heading in your coordinate convention
//         float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;

//         // angular error to target heading
//         float angularError = getAngleError(targetAngle, currentAngle);

//         // lateral error still "based on curvature" via your speed scaling
//         float lateralError = distance; // keep your end-distance based slow-down

//         float lateralPower;
//         if (!close) {
//             lateralPower = params.maxPower / (1.0f + params.curvatureGain * curvature);
//         } else {
//             // near the end: drive forward but avoid fighting heading
//             lateralPower = params.linearGain * lateralError *
//                            std::fabs(std::cos(angularError * M_PI / 180.0f));
//         }
//         lateralPower *= (params.forwards ? 1.0f : -1.0f);

//         float angularPower = params.angularGain * angularError;

//         float leftPower  = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
//         if (ratio > 1.0f) {
//             leftPower  /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);

//         pros::delay(10);
//     }

//     left_motors.brake();
//     right_motors.brake();
// }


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
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	chassis.tank(-30, 0);
}


///////////////////////////////////////////////////
////////// clamp rotation to -90, 90 probably so it doesnt rotate behind the spline
////////// also make it so that t of spline can't get smaller
/////////////////////////////////////////////////
// void follow(const QuinticHermiteSpline& spline, int timeout, Params params, bool async) { // theone
//     const int startTime = pros::millis();
// 	int lastTime = startTime;

// 	int smallExitTime = 0;
// 	int largeExitTime = 0;
// 	int velocityExitTime = 0;
// 	int angleExitTime = 0;

//     const Point2 endPoint = spline.getPointAt(1.0f);
// 	const Line endTangent = spline.getTangentLineAt(1.0f);
// 	const Vector2 endVector = spline.getFirstDerivativeAt(1.0f).getUnitVector() * (params.forwards ? 1.0f : -1.0f);
// 	const float endAngle = endVector.getAngle() * 180.0f / M_PI;
// 	const Vector2 orthogonalVector(-endVector.y, endVector.x);
// 	const Line endOrthogonal = Line(endPoint, orthogonalVector);

// 	float tPrev = -1.0f;
// 	bool close = false;
//     while (pros::millis() - startTime < timeout) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

// 		float distance = currentPoint.getDistanceTo(endPoint);
//         // if (distance <= params.exitDistance) break; // EVENTUALLY GET RID OF?????
// 		if (!close && distance <= params.closeDistance) close = true;

// 		float t = spline.getClosestParameterTo(currentPoint, tPrev);
// 		tPrev = t;

//         Point2 closestPoint = spline.getPointAt(t);
//         Line closestTangent = spline.getTangentLineAt(t);

//         Vector2 tangentVector = spline.getFirstDerivativeAt(t);
//         Vector2 distanceVector = currentPoint - closestPoint;

// 		float curvature = spline.getCurvatureAt(t);
//         float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));

// 		if (!close) {
// 			float theta = params.crossTrackGain * signedXTE * curvature; //clamp to -90, 90?
// 			theta = std::clamp(theta, -HALF_PI, HALF_PI);
// 			closestTangent = closestTangent.withRotation(theta, closestPoint);
// 		}

// 		// if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
//         //     Vector2 perpendicular(-endTangent.d.y, endTangent.d.x);
//         //     endTangent = Line(endTangent.p, perpendicular);
//         // }

// 		// Point2 carrotPoint = endTangent.getIntersectionWith(closestTangent);
        
//         Point2 carrotPoint;
// 		if (close) carrotPoint = endPoint;
// 		else if(std::fabs(closestTangent.d.getUnitVector().getCrossProductOf(endTangent.d.getUnitVector())) < params.kEpsilon) carrotPoint = endOrthogonal.getIntersectionWith(closestTangent);
// 		else carrotPoint = endTangent.getIntersectionWith(closestTangent);

//         Vector2 carrotVector = carrotPoint - closestPoint;
// 		//closestTangent.d dot produc instead of tangentVector
//         if (closestTangent.d.getDotProductOf(carrotVector) < 0.0f) carrotPoint = carrotPoint.getReflectedAcross(closestPoint);

//         float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
// 		// if doesnt work dont enforce endAngle
//         float targetAngle = close ? endAngle : currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
//         float angularError = getAngleError(targetAngle, currentAngle);
// 		float angularPower = params.angularGain * angularError; //angularPID.update(angularError);
		
// 		const int currentTime = pros::millis();
// 		int deltaTime = currentTime - lastTime;
// 		lastTime = currentTime;

// 		// auto leftVelocities  = left_motors.get_actual_velocity_all();
// 		// auto rightVelocities = right_motors.get_actual_velocity_all();

// 		// bool stopped = true;
// 		// if (!atRest(leftVelocities, params) || !atRest(rightVelocities, params)) stopped = false;

// 		const bool inSmallExitRange = (distance <= params.smallExitRange);
// 		const bool inLargeExitRange = (distance <= params.largeExitRange);

// 		if (inSmallExitRange) smallExitTime += deltaTime;
// 		else smallExitTime = 0;

// 		if (inSmallExitRange) largeExitTime = 0;
// 		else if (inLargeExitRange) largeExitTime += deltaTime;
// 		else largeExitTime = 0;

// 		// if (stopped) velocityExitTime += deltaTime;
// 		// else velocityExitTime = 0;

// 		if (std::fabs(angularError) <= params.angleExitRange) angleExitTime += deltaTime;
// 		else angleExitTime = 0;

// 		const bool smallExit = (smallExitTime >= params.smallExitTimeout);
// 		const bool largeExit = (largeExitTime   >= params.largeExitTimeout);
// 		const bool velocityExit = (velocityExitTime >= params.velocityExitTimeout);
// 		const bool angleExit = (angleExitTime >= params.angleExitTimeout);

// 		// if (currentTime - startTime >= timeout || ((smallExit || largeExit) && angleExit) || velocityExit) break;
// 		if (currentTime - startTime >= timeout || (smallExit && largeExit && angleExit)) break;

// 		// try cos(x)^(2n-1)	
//         float lateralPower = close ? params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector) : params.maxPower;
// 		// if (close) lateralPower = params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector) * std::fabs(std::cos(angularError * M_PI / 180.0f));  //lateralPID.update(lateralError);
// 		// else lateralPower = params.maxPower * (params.forwards ? 1.0f : -1.0f) / (1.0f + curvature * params.curvatureGain);
// 		lateralPower *= std::fabs(std::pow(std::cos(angularError * M_PI / 180.0f), 1));

// 		// if (params.forwards) angularPower = std::clamp(angularPower, -lateralPower, lateralPower);
// 		// else angularPower = std::clamp(angularPower, lateralPower, -lateralPower);

//         // lateralPower = std::clamp(lateralPower, -params.maxPower, params.maxPower);
//         // angularPower = std::clamp(angularPower, -params.maxPower, params.maxPower);

// 		// if (params.forwards) {
// 		// 	if (lateralPower < 0) lateralPower = 0; // safety
// 		// 	angularPower = std::clamp(angularPower, -lateralPower, lateralPower);
// 		// } else {
// 		// 	if (lateralPower > 0) lateralPower = 0; // safety
// 		// 	angularPower = std::clamp(angularPower, lateralPower, -lateralPower);
// 		// }

//         // if (params.forwards && lateralPower < std::fabs(params.minPower) && lateralPower > 0.0f) lateralPower = std::fabs(params.minPower);
//         // else if (!params.forwards && -lateralPower < std::fabs(params.minPower) && lateralPower < 0.0f) lateralPower = -std::fabs(params.minPower);

//         float leftPower = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
//         if (ratio > 1.0f) {
//             leftPower /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);
//         pros::delay(10);
//     }
// 	left_motors.brake();
// 	right_motors.brake();
// 	controller.rumble("-----------");
// }

// void follow(const QuinticHermiteSpline& spline, int timeout, Params params) {
//     const int startTime = pros::millis();
// 	int lastTime = startTime;

// 	int smallExitTime = 0;
// 	int largeExitTime = 0;
// 	int velocityExitTime = 0;
// 	int angleExitTime = 0;
// 	// const lemlib::Pose startPose = chassis.getPose();
// 	// const Point2 startPoint(startPose.x, startPose.y);
//  	const Point2 endPoint = spline.getPointAt(1.0f);
// 	const Line endTangent = spline.getTangentLineAt(1.0f);
// 	const Vector2 endVector = spline.getFirstDerivativeAt(1.0f).getUnitVector() * (params.forwards ? 1.0f : -1.0f);
// 	const float endAngle = endVector.getAngle() * 180.0f / M_PI;
// 	const Vector2 orthogonalVector(-endVector.y, endVector.x);
// 	const Line endOrthogonal = Line(endPoint, orthogonalVector);	// Line endTangent = spline.getTangentLineAt(1.0f);
// 	// Vector2 endDirection = endTangent.d / endTangent.d.getMagnitude(); // unit end tangent direction

// 	// const float initialLateralError = startPoint.getDistanceTo(endPoint);
// 	float tPrev = -1.0f;
// 	bool close = false;

// 	//perpendicular line through endPoint, if cross that break loop

// 	// lateralPID.reset();
//     // angularPID.reset();

//     while (pros::millis() - startTime < timeout) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

// 		float distance = currentPoint.getDistanceTo(endPoint);
//         // if (currentPoint.getDistanceTo(endPoint) <= params.exitDistance) break;
// 		if (!close && distance <= params.closeDistance) close = true;

// 		float t = spline.getClosestParameterTo(currentPoint, tPrev);
// 		tPrev = t;

//         Point2 closestPoint = spline.getPointAt(t);
//         Line closestTangent = spline.getTangentLineAt(t);
// 		Line endTangent = spline.getTangentLineAt(1.0f);

//         Vector2 pathTangent   = spline.getFirstDerivativeAt(t);                       // r'(t), ALWAYS forward along spline
// 		Vector2 travelTangent = pathTangent * (params.forwards ? 1.0f : -1.0f);        // direction robot is intended to move
// 		Vector2 distanceVector = currentPoint - closestPoint;

// 		float curvature = spline.getCurvatureAt(t);

// 		// signed XTE should be based on the path's forward tangent, not travel direction
// 		float signedXTE =
// 			currentPoint.getDistanceTo(closestPoint) *
// 			getSignOf(distanceVector.getCrossProductOf(pathTangent));

//         if (!close) {
// 			float theta = params.crossTrackGain * signedXTE * curvature; //clamp to -90, 90?
// 			theta = std::clamp(theta, -HALF_PI, HALF_PI);
// 			closestTangent = closestTangent.withRotation(theta, closestPoint);
// 		}

// 		Point2 carrotPoint;
// 		if (close) carrotPoint = endPoint;
// 		else if(std::fabs(closestTangent.d.getUnitVector().getCrossProductOf(endTangent.d.getUnitVector())) < params.kEpsilon) carrotPoint = endOrthogonal.getIntersectionWith(closestTangent);
// 		else carrotPoint = endTangent.getIntersectionWith(closestTangent);
        
//         // Point2 carrotPoint;
// 		// if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
// 		// 	if (t < params.endTangentThreshold) {
// 		// 		Vector2 d = closestTangent.d / closestTangent.d.getMagnitude();
// 		// 		carrotPoint = closestPoint + d * params.lookaheadDistance;
// 		// 	} else {
// 		// 		// Vector2 d = endTangent.d / endTangent.d.getMagnitude();
// 		// 		// carrotPoint = endTangent.p + d * params.lookaheadDistance;
// 		// 		carrotPoint = endPoint;
// 		// 	}
// 		// } else {
// 			// carrotPoint = endTangent.getIntersectionWith(closestTangent);
// 		// }

//         Vector2 carrotVector = carrotPoint - closestPoint;

//         if (travelTangent.getDotProductOf(carrotVector) < 0.0f) {
// 			carrotPoint = carrotPoint.getReflectedAcross(closestPoint);
// 			carrotVector = carrotPoint - closestPoint; // not needed
// 		}

//         float currentAngle = 90.0f - pose.theta;// : 270.0f - pose.theta;
//         float targetAngle = close ? endAngle : currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
// 		targetAngle += (params.forwards ? 0.0f : 180.0f);
//         float angularError = getAngleError(targetAngle, currentAngle);
//         // float lateralError = currentPoint.getDistanceTo(endPoint);
// 		// try cos(x)^(2n-1)
//         // float lateralPower = params.linearGain * lateralError * (params.forwards ? 1 : -1); //lateralPID.update(lateralError);
//         float angularPower = params.angularGain * angularError; //angularPID.update(angularError);

// 		const int currentTime = pros::millis();
// 		int deltaTime = currentTime - lastTime;
// 		lastTime = currentTime;

// 		// auto leftVelocities  = left_motors.get_actual_velocity_all();
// 		// auto rightVelocities = right_motors.get_actual_velocity_all();

// 		// bool stopped = true;
// 		// if (!atRest(leftVelocities, params) || !atRest(rightVelocities, params)) stopped = false;

// 		const bool inSmallExitRange = (distance <= params.smallExitRange);
// 		const bool inLargeExitRange = (distance <= params.largeExitRange);

// 		if (inSmallExitRange) smallExitTime += deltaTime;
// 		else smallExitTime = 0;

// 		if (inSmallExitRange) largeExitTime = 0;
// 		else if (inLargeExitRange) largeExitTime += deltaTime;
// 		else largeExitTime = 0;

// 		// if (stopped) velocityExitTime += deltaTime;
// 		// else velocityExitTime = 0;

// 		if (std::fabs(angularError) <= params.angleExitRange) angleExitTime += deltaTime;
// 		else angleExitTime = 0;

// 		const bool smallExit = (smallExitTime >= params.smallExitTimeout);
// 		const bool largeExit = (largeExitTime   >= params.largeExitTimeout);
// 		const bool velocityExit = (velocityExitTime >= params.velocityExitTimeout);
// 		const bool angleExit = (angleExitTime >= params.angleExitTimeout);

// 		// if (currentTime - startTime >= timeout || ((smallExit || largeExit) && angleExit) || velocityExit) break;
// 		if (currentTime - startTime >= timeout || (smallExit && largeExit && angleExit)) break;


// 		// lateralPower *= std::fabs(std::cos(angularError * M_PI / 180.0f));
// 		float lateralPower = close ? params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector) : params.maxPower * (params.forwards ? 1.0f : -1.0f) / (1.0f + curvature * params.curvatureGain);
// 		// if (close) lateralPower = params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector) * std::fabs(std::cos(angularError * M_PI / 180.0f));  //lateralPID.update(lateralError);
// 		// else lateralPower = params.maxPower * (params.forwards ? 1.0f : -1.0f) / (1.0f + curvature * params.curvatureGain);
// 		lateralPower *= std::fabs(std::pow(std::cos(angularError * M_PI / 180.0f), 9));

//         // lateralPower = std::clamp(lateralPower, -params.maxPower, params.maxPower);
//         // angularPower = std::clamp(angularPower, -params.maxPower, params.maxPower);

// 		// if (params.forwards) {
// 		// 	if (lateralPower < 0) lateralPower = 0; // safety
// 		// 	angularPower = std::clamp(angularPower, -lateralPower, lateralPower);
// 		// } else {
// 		// 	if (lateralPower > 0) lateralPower = 0; // safety
// 		// 	angularPower = std::clamp(angularPower, lateralPower, -lateralPower);
// 		// }

//         // if (params.forwards && lateralPower < std::fabs(params.minPower) && lateralPower > 0.0f) lateralPower = std::fabs(params.minPower);
//         // else if (!params.forwards && -lateralPower < std::fabs(params.minPower) && lateralPower < 0.0f) lateralPower = -std::fabs(params.minPower);

//         float leftPower = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
        
//         if (ratio > 1.0f) {
//             leftPower /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);
// 		// chassis.moveToPoint(carrotPoint.x, carrotPoint.y, 1000);
//         pros::delay(10);
// 		// chassis.cancelMotion();
//     }
// 	left_motors.brake();
// 	right_motors.brake();
// 	// controller.rumble("---------");
// }


void follow(const QuinticHermiteSpline& spline, int timeout, Params params) { //thetwo
    const int startTime = pros::millis();
	int lastTime = startTime;

	int smallExitTime = 0;
	int largeExitTime = 0;
	int velocityExitTime = 0;
	int angleExitTime = 0;
	// const lemlib::Pose startPose = chassis.getPose();
	// const Point2 startPoint(startPose.x, startPose.y);
 	const Point2 endPoint = spline.getPointAt(1.0f);
	const Line endTangent = spline.getTangentLineAt(1.0f);
	const Vector2 endVector = spline.getFirstDerivativeAt(1.0f).getUnitVector();
	const float endAngle = endVector.getAngle() * 180.0f / M_PI;// + (params.forwards ? 0.0f : 180.0f);;
	const Vector2 orthogonalVector(-endVector.y, endVector.x);
	const Line endOrthogonal = Line(endPoint, orthogonalVector);	// Line endTangent = spline.getTangentLineAt(1.0f);
	// Vector2 endDirection = endTangent.d / endTangent.d.getMagnitude(); // unit end tangent direction

	// const float initialLateralError = startPoint.getDistanceTo(endPoint);
	float tPrev = -1.0f;
	float prevLateralPower = 0;
	bool close = false;

	//perpendicular line through endPoint, if cross that break loop

	// lateralPID.reset();
    // angularPID.reset();

    while (pros::millis() - startTime < timeout) {
        lemlib::Pose pose = chassis.getPose();
        Point2 currentPoint(pose.x, pose.y);

		float distance = currentPoint.getDistanceTo(endPoint);
        // if (currentPoint.getDistanceTo(endPoint) <= params.exitDistance) break;
		if (!close && distance <= params.closeDistance) close = true;

		float t = spline.getClosestParameterTo(currentPoint, tPrev);
		t = std::max(t, tPrev);   // don’t go backwards
		tPrev = t;

        Point2 closestPoint = spline.getPointAt(t);
        Line closestTangent = spline.getTangentLineAt(t);
		Line endTangent = spline.getTangentLineAt(1.0f);

        Vector2 tangentVector = spline.getFirstDerivativeAt(t);
        Vector2 distanceVector = currentPoint - closestPoint;

		// float curvature = spline.getCurvatureAt(t);

        if (!close) {
			float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));
			float speed = std::fabs(prevLateralPower);
			float theta = params.crossTrackGain * signedXTE; //std::atan2(params.crossTrackGain * signedXTE, speed);
			theta = std::clamp(theta, -HALF_PI, HALF_PI);
			closestTangent = closestTangent.withRotation(theta, closestPoint);
			// float theta = params.crossTrackGain * signedXTE * curvature; //clamp to -90, 90?
			// closestTangent = closestTangent.withRotation(theta, closestPoint);
		}

		Point2 carrotPoint;
		if (close) carrotPoint = endPoint;
		else if(std::fabs(closestTangent.d.getUnitVector().getCrossProductOf(endTangent.d.getUnitVector())) < params.kEpsilon) carrotPoint = endOrthogonal.getIntersectionWith(closestTangent);
		else carrotPoint = endTangent.getIntersectionWith(closestTangent);
        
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
        float targetAngle = close ? endAngle : currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
        float angularError = getAngleError(targetAngle, currentAngle);
        // float lateralError = currentPoint.getDistanceTo(endPoint);
		// try cos(x)^(2n-1)
        // float lateralPower = params.linearGain * lateralError * (params.forwards ? 1 : -1); //lateralPID.update(lateralError);
        float angularPower = params.angularGain * angularError; //angularPID.update(angularError);

		const int currentTime = pros::millis();
		int deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		// auto leftVelocities  = left_motors.get_actual_velocity_all();
		// auto rightVelocities = right_motors.get_actual_velocity_all();

		// bool stopped = true;
		// if (!atRest(leftVelocities, params) || !atRest(rightVelocities, params)) stopped = false;

		const bool inSmallExitRange = (distance <= params.smallExitRange);
		const bool inLargeExitRange = (distance <= params.largeExitRange);

		if (inSmallExitRange) smallExitTime += deltaTime;
		else smallExitTime = 0;

		if (inSmallExitRange) largeExitTime = 0;
		else if (inLargeExitRange) largeExitTime += deltaTime;
		else largeExitTime = 0;

		// if (stopped) velocityExitTime += deltaTime;
		// else velocityExitTime = 0;

		if (std::fabs(angularError) <= params.angleExitRange) angleExitTime += deltaTime;
		else angleExitTime = 0;

		const bool smallExit = (smallExitTime >= params.smallExitTimeout);
		const bool largeExit = (largeExitTime   >= params.largeExitTimeout);
		const bool velocityExit = (velocityExitTime >= params.velocityExitTimeout);
		const bool angleExit = (angleExitTime >= params.angleExitTimeout);

		if (currentTime - startTime >= timeout || ((smallExit || largeExit) && angleExit)) break;


		// lateralPower *= std::fabs(std::cos(angularError * M_PI / 180.0f));
		// float curvature = spline.getCurvatureAt(t);
		// float tEnd = advanceByArc(spline, t, 25); // e.g. 18-30"
		// float kMax = 0.0f;
		// const int samples = 8;

		// for (int i = 0; i <= samples; ++i) {
		// 	float u = (float)i / (float)samples;
		// 	float ti = t + (tEnd - t) * u;
		// 	float k = spline.getCurvatureAt(ti);
		// 	if (std::isfinite(k)) kMax = std::max(kMax, k);
		// }

		// float lateralPower = close
		// 	? params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector)
		// 	: params.maxPower / (1.0f + kMax * params.curvatureGain);


		// float tCurv = advanceByArc(spline, t, 5); // e.g. 8"
		// float curvature = spline.getCurvatureAt(tCurv);
		// if (!std::isfinite(curvature)) curvature = 0.0f;

		float curvature = spline.getCurvatureAt(t);//advanceByArc(spline, t, std::fabs(prevLateralPower) * params.curvatureLookaheadGain));
		//retune curvature gain, we can do 1 / sqrt(1 + x) or 1 / (1 + sqrt(x)) !!!!!!
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		float lateralPower = close ? params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector) : params.maxPower / std::sqrt(1.0f + (curvature * params.curvatureGain));
		// if (close) lateralPower = params.linearGain * (endPoint - currentPoint).getDotProductOf(endVector) * std::fabs(std::cos(angularError * M_PI / 180.0f));  //lateralPID.update(lateralError);
		// else lateralPower = params.maxPower * (params.forwards ? 1.0f : -1.0f) / (1.0f + curvature * params.curvatureGain);
		lateralPower *= (params.forwards ? 1.0f : -1.0f) * std::fabs(std::cos(angularError * M_PI / 180.0f));
		// if (close) lateralPower *= std::fabs(std::cos(angularError * M_PI / 180.0f));
		prevLateralPower = lateralPower;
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
        
        if (ratio > 1.0f) {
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
	// controller.rumble("---------");
}


// void follow(const QuinticHermiteSpline& spline, int timeout, Params params) {
//     const int startTime = pros::millis();
//     const Point2 endPoint = spline.getPointAt(1.0f);
// 	Vector2 endTangent = spline.getFirstDerivativeAt(1.0f);
//     float tPrev = -1.0f;
//     bool close = false;
//     while (pros::millis() - startTime < timeout) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         // if (currentPoint.getDistanceTo(endPoint) <= params.exitDistance) break; // better exit condition

//         float t = spline.getClosestParameterTo(currentPoint, tPrev);
//         tPrev = t;

//         if (!close && t >= 0.9f) close = true;

//         Point2 carrotPoint;
// 		float curvature = spline.getCurvatureAt(t);
//         if (close) {
//             carrotPoint = endPoint;
//         } else {
//             Point2  closestPoint  = spline.getPointAt(t);
//             Vector2 tangentVector = spline.getFirstDerivativeAt(t);
//             Vector2 distanceVector = currentPoint - closestPoint;
//             float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));
//             float theta = params.crossTrackGain * signedXTE * curvature;
//             Vector2 carrotVector = tangentVector.getRotatedBy(theta).getUnitVector() * params.lookaheadDistance; // / (1.0f + params.curvatureGain * std::fabs(curvature));;
//             carrotPoint = closestPoint + carrotVector;
//         }

//         float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
//         float targetAngle  = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
//         float angularError = close ? getAngleError(endTangent.getAngle() * 180.0f / M_PI, currentAngle) : getAngleError(targetAngle, currentAngle);
//         float lateralError = currentPoint.getDistanceTo(endPoint); //spline.getArcLengthBetween(t, 1.0f);

//         // float lateralPower = params.linearGain * lateralError * (params.forwards ? 1.0f : -1.0f);
// 		float lateralPower;
// 		if (!close) lateralPower = params.maxPower / (1.0f + params.curvatureGain * curvature);
// 		else lateralPower = params.linearGain * lateralError * std::fabs(std::cos(angularError * M_PI / 180.0f)); // linear gain only towards end matters
// 		lateralPower *= (params.forwards ? 1.0f : -1.0f); // remember to tune cross track gain
//         float angularPower = params.angularGain * angularError;

//         float leftPower  = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

// 		// calculate with velocity and centripetal acceleration and friction coefficient when have time like for mp
// 		// also try clamping lateralPower directly instead of using for ratio
// 		// float maxPower = params.maxPower / (1.0f + params.curvatureGain * curvature);

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
//         if (ratio > 1.0f) {
//             leftPower  /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);

//         pros::delay(10);
//     }

//     left_motors.brake();
//     right_motors.brake();
// }


// void follow(const QuinticHermiteSpline& spline, int timeout, Params params) {
//     const int startTime = pros::millis();
// 	// const lemlib::Pose startPose = chassis.getPose();
// 	// const Point2 startPoint(startPose.x, startPose.y);
//     const Point2 endPoint = spline.getPointAt(1.0f);
// 	// Line endTangent = spline.getTangentLineAt(1.0f);
// 	// Vector2 endDirection = endTangent.d / endTangent.d.getMagnitude(); // unit end tangent direction

// 	// const float initialLateralError = startPoint.getDistanceTo(endPoint);
// 	float tPrev = -1.0f;

// 	//perpendicular line through endPoint, if cross that break loop
// 	// wont ever cross that line, no??
// 	// unless do the lookahead thing for the end.
// 	bool close = false;

// 	// lateralPID.reset();
//     // angularPID.reset();

//     while (pros::millis() - startTime < timeout) {
//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         if (currentPoint.getDistanceTo(endPoint) <= params.exitDistance) break;

// 		float t = spline.getClosestParameterTo(currentPoint, tPrev);
// 		tPrev = t;

//         Point2 closestPoint = spline.getPointAt(t);
//         Line closestTangent = spline.getTangentLineAt(t);
// 		Line endTangent = spline.getTangentLineAt(1.0f);

//         Vector2 tangentVector = spline.getFirstDerivativeAt(t);
//         Vector2 distanceVector = currentPoint - closestPoint;

//         float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));

//         float theta = params.crossTrackGain * signedXTE * spline.getCurvatureAt(t);
//         closestTangent = closestTangent.withRotation(theta, closestPoint);

// 		if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
//             Vector2 perpendicular(-endTangent.d.y, endTangent.d.x);
//             endTangent = Line(endTangent.p, perpendicular);
//         }

// 		Point2 carrotPoint = endTangent.getIntersectionWith(closestTangent);
        
//         // Point2 carrotPoint;
// 		// if (std::fabs(closestTangent.d.getCrossProductOf(endTangent.d)) < params.kEpsilon) {
// 		// 	if (t < params.endTangentThreshold) {
// 		// 		Vector2 d = closestTangent.d / closestTangent.d.getMagnitude();
// 		// 		carrotPoint = closestPoint + d * params.lookaheadDistance;
// 		// 	} else {
// 		// 		// Vector2 d = endTangent.d / endTangent.d.getMagnitude();
// 		// 		// carrotPoint = endTangent.p + d * params.lookaheadDistance;
// 		// 		carrotPoint = endPoint;
// 		// 	}
// 		// } else {
// 			// carrotPoint = endTangent.getIntersectionWith(closestTangent);
// 		// }

//         Vector2 carrotVector = carrotPoint - closestPoint;

//         if (tangentVector.getDotProductOf(carrotVector) < 0.0f) {
// 			carrotPoint = carrotPoint.getReflectedAcross(closestPoint);
// 			carrotVector = carrotPoint - closestPoint; // not needed
// 		}

//         float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
//         float targetAngle = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;
//         float angularError = getAngleError(targetAngle, currentAngle);
//         // float lateralError = currentPoint.getDistanceTo(endPoint); // some do distance to carrot
// 		float lateralError = spline.getArcLengthBetween(t, 1.0f);

// 		if (lateralError < 7.5 && close == false) close = true; // swap this to distance to endPoint from current if above changes
// 		if (close) carrotPoint = endPoint;
// 		// try cos(x)^(2n-1)
//         float lateralPower = params.linearGain * lateralError * (params.forwards ? 1 : -1); //lateralPID.update(lateralError);
//         float angularPower = params.angularGain * angularError; //angularPID.update(angularError);
// 		if (close) lateralPower *= std::fabs(std::cos(angularError * M_PI / 180.0f));

//         // lateralPower = std::clamp(lateralPower, -params.maxPower, params.maxPower);
//         // angularPower = std::clamp(angularPower, -params.maxPower, params.maxPower);

// 		// if (params.forwards) {
// 		// 	if (lateralPower < 0) lateralPower = 0; // safety
// 		// 	angularPower = std::clamp(angularPower, -lateralPower, lateralPower);
// 		// } else {
// 		// 	if (lateralPower > 0) lateralPower = 0; // safety
// 		// 	angularPower = std::clamp(angularPower, lateralPower, -lateralPower);
// 		// }

//         // if (params.forwards && lateralPower < std::fabs(params.minPower) && lateralPower > 0.0f) lateralPower = std::fabs(params.minPower);
//         // else if (!params.forwards && -lateralPower < std::fabs(params.minPower) && lateralPower < 0.0f) lateralPower = -std::fabs(params.minPower);


// 		//overturn??
// 		//prevent moving in wrong direction??

//         float leftPower = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
        
//         if (ratio > 1) {
//             leftPower /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);
// 		// chassis.moveToPoint(carrotPoint.x, carrotPoint.y, 1000);
//         pros::delay(10);
// 		// chassis.cancelMotion();
//     }
// 	left_motors.brake();
// 	right_motors.brake();
// }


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


void skills() {
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	int scraperTime = 2850;
	int hoodTime = 875;
	float matchloader1 = 60;
	float matchloader2 = 57.75;
	float matchloader3 = 55.25;
	float matchloader4 = 59;
	int goalTime = 1180;
	int numJiggles = 10;
	chassis.setPose(0, 0, 270);
	odom_lift.toggle();
	pros::delay(300);
	intake_bottom.move(127);
	intake_middle.move(127);
	intake_top.move(127);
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
	pros::delay(500);
	chassis.moveToPoint(-100, 0, 500, {.maxSpeed=60});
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
	pros::delay(200);
	chassis.turnToHeading(270, 200);
	chassis.waitUntilDone();

	theta = (90 - chassis.getPose().theta) * M_PI / 180;
	float x = -71 - ((front_distance.get_distance() - 6.5 * std::tan(theta)) * std::cos(theta) / 25.4) - (5.75 * std::cos(theta));
	float y = 71 - ((right_distance.get_distance() + (1 * std::tan(theta))) * std::cos(theta - M_PI) / 25.4) - (3.75 * std::cos(theta - M_PI)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));
	chassis.setPose(x, y, chassis.getPose().theta); //first reset
	pros::delay(10);
	scraper.retract();
	chassis.moveToPoint(-23, 0, 800, {.forwards=false});
	chassis.turnToPoint(-18.5, 21, 500);
	chassis.moveToPoint(-18.5, 21, 1150);
	// chassis.turnToHeading(345, 300);
	chassis.moveToPose(-10.65, 10.75, 315, 1650, {.forwards=false});
	chassis.waitUntilDone();
	scraper.extend();
	hood.extend();
	move_intake(127, 0, 0);
	pros::delay(300);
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
	chassis.moveToPoint(-45, 47, 1300); // first matchloader
	chassis.waitUntilDone();
	intake_middle.move(127);
	intake_bottom.move(127);
	intake_top.move(127);
	// scraper.extend();
	chassis.turnToHeading(270, 400); // try turning to the point below
	chassis.waitUntilDone();
	// theta = (90 - chassis.getPose().theta) * M_PI / 180;
	// y = 71 + (right_distance.get_distance() * std::cos(theta) / 25.4) + (3.75 * std::cos(theta));
	// chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta);
	// int time = pros::millis();
	chassis.moveToPoint(-matchloader1, 47.9, scraperTime - 1600, {.maxSpeed=60});
	chassis.waitUntilDone();
	for (int i = 0; i < numJiggles; ++i) {
		chassis.turnToHeading(275, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(265, 100);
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
	chassis.moveToPoint(40, 62.5, 1500, {.forwards=false});
	chassis.turnToHeading(0, 500);
	chassis.moveToPoint(chassis.getPose().x, 100, 750);
	chassis.waitUntilDone();
	x = 71 - 6.75 - (right_distance.get_distance() / 25.4);
	y = 71 - 7.5;
	chassis.setPose(x, y, 0);
	pros::delay(10);

	// chassis.moveToPoint(40, 62, 2000, {.forwards=false});
	// chassis.waitUntilDone();
	// chassis.turnToHeading(135, 1000);
	chassis.moveToPoint(38, 49.05, 800, {.forwards=false});
	chassis.turnToHeading(90, 500);
	chassis.moveToPoint(25, 48.75, 1000, {.forwards=false});
	// chassis.waitUntilDone();
	chassis.turnToHeading(90, 200);
	hood.extend();
	scraper.extend();
	move_intake(-127);
	pros::delay(150);
	move_intake(127);
	pros::delay(goalTime + 150);
	// descore.retract();
	// time = pros::millis();
	// time = pros::millis();
	chassis.moveToPoint(matchloader2, 48.65, scraperTime - 1500, {.maxSpeed=60});
	intake_top.move(-127);
	// pros::delay(500);
	chassis.waitUntil(10);
	hood.retract();
	intake_top.move(127);
	

	// pros::delay(scraperTime - (pros::millis() - time));
	chassis.waitUntilDone();
	for (int i = 0; i < numJiggles - 1; ++i) {
		chassis.turnToHeading(100, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(80, 100);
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
	chassis.moveToPoint(25, 48.6, 2000, {.forwards=false});
	pros::delay(hoodTime);
	// chassis.waitUntil(20);
	hood.extend();
	// scraper.retract();
	chassis.turnToHeading(90, 200);
	// chassis.waitUntilDone();
	pros::delay(goalTime);
	// pros::delay(10000000000000000000);

	chassis.turnToPoint(42, -47.25, 650);
	chassis.waitUntilDone();
	hood.retract();
	chassis.moveToPoint(42, -47.25, 1900);
	chassis.waitUntilDone();
	// scraper.extend();
	chassis.turnToHeading(90, 700);
	// time = pros::millis();
	// time = pros::millis();

	chassis.moveToPoint(matchloader3, -47.3, scraperTime - 1600, {.maxSpeed=60});
	chassis.waitUntilDone();
	for (int i = 0; i < numJiggles - 1; ++i) {
		chassis.turnToHeading(100, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(80, 100);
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
	chassis.moveToPoint(-45, -63, 1750, {.forwards=false});
	chassis.turnToHeading(180, 500);
	chassis.moveToPoint(chassis.getPose().x, -100, 750);
	chassis.waitUntilDone();
	x = -71 + 6.75 + (right_distance.get_distance() / 25.4);
	y = -71 + 7.5;
	chassis.setPose(x, y, 180);
	pros::delay(10);
	// chassis.turnToHeading(135, 1000);
	chassis.moveToPoint(-38, -49.4, 800, {.forwards=false});
	chassis.turnToHeading(270, 500);
	chassis.moveToPoint(-25, -48.5, 1000, {.forwards=false});
	// chassis.waitUntilDone();
	chassis.turnToHeading(270, 200);

	hood.extend();
	scraper.extend();
	move_intake(-127);
	pros::delay(150);
	move_intake(127);
	pros::delay(goalTime + 50);
	// descore.retract();
	// time = pros::millis();
	// time = pros::millis();
	chassis.moveToPoint(-matchloader4, -48.55, scraperTime - 1400, {.maxSpeed=60});
	intake_top.move(-127);
	chassis.waitUntil(10);
	hood.retract();
	intake_top.move(127);
	chassis.waitUntilDone();
	// time = scraperTime - (pros::millis() - time);
	// if (time > 0) pros::delay(time);
	for (int i = 0; i < numJiggles; ++i) {
		chassis.turnToHeading(280, 100);
		chassis.waitUntilDone();
		chassis.turnToHeading(260, 100);
		chassis.waitUntilDone();
	}
	// pros::delay(scraperTime - (pros::millis() - time));
	// chassis.turnToHeading(270, 250);
	// chassis.waitUntilDone();
	// pros::delay(scraperTime);
	chassis.moveToPoint(-25, -48.5, 1750, {.forwards=false});
	// chassis.waitUntil(20);
	pros::delay(hoodTime); //second hoodTime
	hood.extend();
	scraper.retract();
	chassis.turnToHeading(270, 200);
	chassis.waitUntilDone();
	pros::delay(goalTime);

	//parking zone
	chassis.moveToPoint(-62, -30, 1200);
	chassis.waitUntilDone();
	hood.retract();
	chassis.turnToHeading(345, 500);
	chassis.waitUntilDone();
	// intake_bottom.move(-127);
	odom_lift.toggle();
	chassis.moveToPoint(-110.3, 70.3, 1300, {.minSpeed=100});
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
    chassis.moveToPoint(-47, -45.725, 1350, {.forwards=false, .maxSpeed=100});
    pros::delay(500);
    scraper.extend();
    chassis.waitUntilDone();
    chassis.turnToHeading(270, 450);
    chassis.waitUntilDone();
    chassis.moveToPoint(-60.25, -46.4, 1100, {.maxSpeed=100});
    chassis.waitUntilDone();
    // pros::delay(300);s
    chassis.moveToPoint(-28, -47.05, 1800, {.forwards=false, .maxSpeed=80});
    chassis.waitUntil(20);
	// move_intake(-127, -127, -127);
	// pros::delay(50);
	// move_intake(127, 127, 127);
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
    pros::delay(330);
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
    chassis.moveToPoint(-20, 24, 1300, {.maxSpeed=100});
    pros::delay(750);
    scraper.extend();
    chassis.waitUntilDone();
    // pros::delay(300);
    // chassis.turnToHeading(315, 350);
	chassis.turnToPoint(-8.5, 11.5, 350, {.forwards=false});
    chassis.waitUntilDone();
    chassis.moveToPoint(-8.5, 11.5, 800, {.forwards=false});
    pros::delay(600);
    move_intake(-127);
    chassis.waitUntilDone();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    move_intake(-100, 127, 0);
	pros::delay(350);
	intake_middle.move(0);
	pros::delay(200);

	// move_intake(-80, -80, 127);
	chassis.moveToPoint(-46, 49, 1350, {.maxSpeed=100});
	intake_top.move(127);
	intake_middle.move(-127);
	intake_bottom.move(127);
	chassis.waitUntilDone();
	left_motors.brake();
	right_motors.brake();
	move_intake(127);

	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	// chassis.turnToPoint(-58, 47.5, 500);
	chassis.turnToHeading(270, 450);
	chassis.waitUntilDone();
	float theta = (90 - chassis.getPose().theta) * M_PI / 180;
	float y = 71 - ((right_distance.get_distance() - (1 * std::tan(theta))) * std::cos(theta - M_PI) / 25.4) - (3.75 * std::cos(theta - M_PI)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));
	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta); //first reset
	// pros::delay(10000000000000000000);
	chassis.moveToPoint(-60.25, 48.3, 1050, {.maxSpeed=80});
	chassis.waitUntilDone();
	chassis.moveToPoint(-25, 48.35, 2000, {.forwards=false});
	chassis.waitUntil(20);
	move_intake(-127, -127, -127);
	pros::delay(50);
	move_intake(127, 127, 127);
	hood.extend();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	// chassis.turnToHeading(270, 1000);
	// scraper.retract();
	// chassis.waitUntilDone();
}


void eight_right() {
	chassis.setPose(44.5, 14, 270);
	move_intake(127);
	chassis.moveToPoint(17, 25.5, 1200, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();

	chassis.turnToHeading(315, 275);
	chassis.waitUntilDone();
	scraper.retract();
	chassis.moveToPoint(4.75, 41.75, 1000, {.maxSpeed=67});
	chassis.waitUntilDone();
	chassis.moveToPoint(17, 25.5, 675, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToHeading(225, 575);
	chassis.waitUntilDone();
	move_intake(127);
	scraper.extend();
	chassis.moveToPoint(38, 47.75, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	chassis.moveToPoint(57, 47.75, 1400, {.maxSpeed=67});
	scraper.extend();
	hood.retract();
	chassis.waitUntilDone();

	chassis.moveToPoint(26, 47.75, 50, {.forwards=false});
	chassis.waitUntilDone();
	pros::delay(150);
	chassis.moveToPoint(25.5, 48, 900, {.forwards=false});
	// pros::delay(250);
	chassis.waitUntil(7.5);
	scraper.retract();
	move_intake(0);
	chassis.waitUntilDone();
	hood.extend();
	move_intake(127);

	pros::delay(1600);
	chassis.moveToPoint(40, chassis.getPose().y, 250);
	hood.retract();
	chassis.waitUntilDone();
	pros::delay(50);
	chassis.moveToPoint(24, 47.75, 1000, {.forwards=false, .minSpeed=127});
	chassis.waitUntilDone();
	chassis.moveToPoint(24, 47.75, 5000, {.forwards=false, .maxSpeed=20});
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
}

void eight_left() {
	chassis.setPose(44.5, -14, 270);
	move_intake(127);
	chassis.moveToPoint(17, -25.5, 1200, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();

	chassis.turnToHeading(225, 275);
	chassis.waitUntilDone();
	scraper.retract();
	chassis.moveToPoint(4.75, -41.75, 1000, {.maxSpeed=67});
	chassis.waitUntilDone();
	chassis.moveToPoint(17, -25.5, 675, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToHeading(315, 575);
	chassis.waitUntilDone();
	move_intake(127);
	scraper.extend();
	chassis.moveToPoint(38, -47.5, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	chassis.moveToPoint(57, -47.65, 1500, {.maxSpeed=67});
	scraper.extend();
	hood.retract();
	chassis.waitUntilDone();

	chassis.moveToPoint(26, -47.5, 50, {.forwards=false});
	chassis.waitUntilDone();
	pros::delay(150);
	chassis.moveToPoint(25.5, -48, 900, {.forwards=false});
	chassis.waitUntil(7.5);
	scraper.retract();
	move_intake(0);
	chassis.waitUntilDone();
	hood.extend();
	move_intake(127);

	pros::delay(1600);
	chassis.moveToPoint(40, chassis.getPose().y, 250);
	hood.retract();
	chassis.waitUntilDone();
	pros::delay(50);
	chassis.moveToPoint(24, -47.5, 1000, {.forwards=false, .minSpeed=127});
	chassis.waitUntilDone();
	chassis.moveToPoint(24, -47.5, 5000, {.forwards=false, .maxSpeed=20});
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
}

void five_three_left() {
	chassis.setPose(44.5, -14, 270);
	move_intake(127);
	chassis.moveToPoint(17, -25.5, 1200, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();

	chassis.turnToHeading(225, 275);
	chassis.waitUntilDone();
	scraper.retract();
	chassis.moveToPoint(4.75, -41.75, 1000, {.maxSpeed=67});
	chassis.waitUntilDone();
	chassis.moveToPoint(17, -25.5, 675, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToHeading(315, 575);
	chassis.waitUntilDone();
	move_intake(127);
	scraper.extend();
	chassis.moveToPoint(38, -47.35, 900, {.forwards=false, .maxSpeed=80});
	chassis.waitUntilDone();
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	chassis.moveToPoint(25.5, -47.85, 700, {.forwards=false});
	chassis.waitUntilDone();
	hood.extend();

	pros::delay(850);
	chassis.moveToPoint(57, -47.6, 1500, {.maxSpeed=67});
	scraper.extend();
	hood.retract();
	chassis.waitUntilDone();

	// chassis.moveToPoint(26, -47.5, 50, {.forwards=false});
	// chassis.waitUntilDone();
	// pros::delay(150);
	chassis.moveToPoint(47.5, -47.5, 600, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToHeading(135, 300);
	chassis.waitUntilDone();

	descore.extend();
	chassis.moveToPose(9, -11, 135, 1450, {.forwards=false});
	// pros::delay(1200);
	chassis.waitUntilDone();
	move_intake(-127, -127, -127);
	pros::delay(150);
	move_intake(-50, 50, 127);
	pros::delay(750);

	descore.retract();
	chassis.moveToPoint(25, -36.4, 750);
	move_intake(0);
	chassis.waitUntilDone();
	chassis.turnToHeading(80, 475);
	chassis.waitUntilDone();
	chassis.moveToPoint(9.5, -37.5, 1000, {.forwards=false, .maxSpeed=67});
	chassis.waitUntilDone();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	chassis.turnToHeading(90, 200);
}



void five_three_right() {
	chassis.setPose(44.5, 14, 270);
	move_intake(127);
	chassis.moveToPoint(17, 25.5, 1200, {.maxSpeed=67});
	pros::delay(750);
	scraper.extend();
	chassis.waitUntilDone();

	chassis.turnToHeading(315, 275);
	chassis.waitUntilDone();
	scraper.retract();
	chassis.moveToPoint(4.75, 41.75, 1000, {.maxSpeed=67});
	chassis.waitUntilDone();
	chassis.moveToPoint(17, 25.5, 675, {.forwards=false});
	chassis.waitUntilDone();

	chassis.turnToHeading(225, 575);
	chassis.waitUntilDone();
	move_intake(127);
	scraper.extend();
	chassis.moveToPoint(38, 48, 900, {.forwards=false, .maxSpeed=80});
	// chassis.waitUntilDone();
	move_intake(-127);
	pros::delay(100);
	move_intake(0);
	chassis.turnToHeading(90, 600);
	chassis.waitUntilDone();

	chassis.moveToPoint(25.5, 47.95, 700, {.forwards=false});
	chassis.waitUntilDone();
	hood.extend();
	move_intake(127);
	pros::delay(875);
	chassis.moveToPoint(57, 47.8, 1450, {.maxSpeed=67});
	move_intake(0, 0, 127);
	scraper.extend();
	hood.retract();
	chassis.waitUntilDone();

	// chassis.moveToPoint(26, -47.5, 50, {.forwards=false});
	// chassis.waitUntilDone();
	// pros::delay(150);
	chassis.moveToPoint(47.5, 47.75, 600, {.forwards=false});
	pros::delay(300);
	move_intake(0);
	chassis.waitUntilDone();

	chassis.turnToHeading(225, 600);
	chassis.waitUntilDone();

	descore.extend();
	scraper.retract();
	chassis.moveToPoint(10.75, 13.9, 1450);
	chassis.waitUntilDone();
	move_intake(-127, -127, -80);
	chassis.turnToHeading(225, 250);
	// pros::delay(1200);
	chassis.waitUntilDone();
	// pros::delay(150);
	// move_intake(-50, 50, 127);
	pros::delay(900);

	descore.retract();
	chassis.moveToPoint(25, 36.1, 750, {.forwards=false});
	move_intake(0);
	chassis.waitUntilDone();
	chassis.turnToHeading(100, 475);
	chassis.waitUntilDone();
	chassis.moveToPoint(9.5, 37.5, 1000, {.forwards=false, .maxSpeed=67});
	chassis.waitUntilDone();
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
	chassis.turnToHeading(90, 200);
}

void testing() {
	// chassis.setPose(-57.12, 45.60, 270);
	// followPath({
	// 	{{-57.12, 45.60}, {-23.76, 46.32}},
	// 	{{-20.88, 60.96}, {9.12, 60.96}},
  	// 	{{37.44, 60.96}, {68.40, 59.76}},
	// 	{{41.28, 45.12}, {19.92, 45.60}}
	// }, 10000, {.forwards=false});
	chassis.setPose(-40, 0, 90);
	follow({
// 		{-56.16, -27.32},
// {-3.84, -27.56},
// {46.32, -40.56},
// {46.32, -74.88}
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

void followPath(const std::vector<Knot2>& knots, int timeout, Params params) {
    auto splines = buildSplines(knots);

    const int startTime = pros::millis();
    int lastTime = startTime;

    int smallExitTime = 0;
    int largeExitTime = 0;
    int velocityExitTime = 0;
    int angleExitTime = 0;

    size_t seg = 0;
    float tPrev = -1.0f;
    bool close = false;

    while (pros::millis() - startTime < timeout) {
        QuinticHermiteSpline& spline = splines[seg];
        const bool isLast = (seg + 1 == splines.size());

        lemlib::Pose pose = chassis.getPose();
        Point2 currentPoint(pose.x, pose.y);

        // Current segment end info
        const Point2 segEndPoint = spline.getPointAt(1.0f);
        const float distToSegEnd = currentPoint.getDistanceTo(segEndPoint);

        // mark "close to joint/end"
        if (!close && distToSegEnd <= params.closeDistance) close = true;

        // closest point on current segment
        float t = spline.getClosestParameterTo(currentPoint, tPrev);
        tPrev = t;

        Point2 closestPoint = spline.getPointAt(t);
        Line closestTangent = spline.getTangentLineAt(t);
        Vector2 tangentVector = spline.getFirstDerivativeAt(t);

        Vector2 distanceVector = currentPoint - closestPoint;
        float curvature = spline.getCurvatureAt(t);
        float signedXTE = currentPoint.getDistanceTo(closestPoint) *
                          getSignOf(distanceVector.getCrossProductOf(tangentVector));

        // Cross-track correction (same as you had)
        if (!close) {
            float theta = params.crossTrackGain * signedXTE * curvature;
            theta = std::clamp(theta, -HALF_PI, HALF_PI);
            closestTangent = closestTangent.withRotation(theta, closestPoint);
        }

        // ---- CHAINING LOGIC: choose which "goal tangent" we intersect with ----
        // Default: use end tangent of THIS segment.
        // Near a joint and not last: use start tangent of NEXT segment (guides you into next segment).
        Line goalTangent = spline.getTangentLineAt(1.0f);
        Line goalOrthogonal = orthogonalLineAtEnd(spline);

        if (!isLast && close) {
            // use next segment’s start tangent at the joint point
            goalTangent = splines[seg + 1].getTangentLineAt(0.0f);

            // orthogonal line through the joint based on next direction (optional but nice)
            // build orthogonal using next segment start derivative
            const Point2 joint = segEndPoint;
            Vector2 nextVec = splines[seg + 1].getFirstDerivativeAt(0.0f).getUnitVector();
            Vector2 nextOrtho(-nextVec.y, nextVec.x);
            goalOrthogonal = Line(joint, nextOrtho);
        }

        // Compute carrot point via line intersection
        Point2 carrotPoint;
        if (close && isLast) {
            // final approach: go straight to final end point
            carrotPoint = segEndPoint;
        } else if (std::fabs(closestTangent.d.getUnitVector().getCrossProductOf(goalTangent.d.getUnitVector()))
                   < params.kEpsilon) {
            carrotPoint = goalOrthogonal.getIntersectionWith(closestTangent);
        } else {
            carrotPoint = goalTangent.getIntersectionWith(closestTangent);
        }

        // Ensure carrot is “ahead” of tangent
        Vector2 carrotVector = carrotPoint - closestPoint;
        if (tangentVector.getDotProductOf(carrotVector) < 0.0f) {
            carrotPoint = carrotPoint.getReflectedAcross(closestPoint);
            carrotVector = carrotPoint - closestPoint;
        }

        // Target angle:
        // - only lock to endAngle on the LAST segment when close
        float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
        float targetAngle;
        float finalEndAngle = endAngleDeg(spline);
        if (isLast && close) targetAngle = finalEndAngle;
        else targetAngle = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;

		// targetAngle += params.forwards ? 0.0f : 180.0f;

        float angularError = getAngleError(targetAngle, currentAngle);
        float angularPower = params.angularGain * angularError;

        const int currentTime = pros::millis();
        int deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        // ---- SWITCH SEGMENT when near end and progressed enough ----
        // Important: do this BEFORE exit logic, otherwise you’ll “exit early” at joints.
        if (!isLast && distToSegEnd <= params.switchDistance && t >= params.switchT) {
            seg++;
            tPrev = -1.0f;
            close = false;

            // reset timers that were based on end distance/angle conditions
            smallExitTime = 0;
            largeExitTime = 0;
            velocityExitTime = 0;
            angleExitTime = 0;

            // skip power output this iteration so we recompute using new segment next loop
            pros::delay(10);
            continue;
        }

        // ---- EXIT LOGIC: only on final segment ----
        if (isLast) {
            const bool inSmallExitRange = (distToSegEnd <= params.smallExitRange);
            const bool inLargeExitRange = (distToSegEnd <= params.largeExitRange);

            if (inSmallExitRange) smallExitTime += deltaTime;
            else smallExitTime = 0;

            if (inSmallExitRange) largeExitTime = 0;
            else if (inLargeExitRange) largeExitTime += deltaTime;
            else largeExitTime = 0;

            if (std::fabs(angularError) <= params.angleExitRange) angleExitTime += deltaTime;
            else angleExitTime = 0;

            const bool smallExit = (smallExitTime >= params.smallExitTimeout);
            const bool largeExit = (largeExitTime >= params.largeExitTimeout);
            const bool angleExit = (angleExitTime >= params.angleExitTimeout);

            if (currentTime - startTime >= timeout || (smallExit && largeExit && angleExit)) break;
        } else {
            if (currentTime - startTime >= timeout) break;
        }

        // Linear power (same shape as yours, but for non-last segments don’t use endVector-to-final)
        float lateralPower;
        if (isLast && close) {
            // final “pull-in” along end direction
            Vector2 endVector = spline.getFirstDerivativeAt(1.0f).getUnitVector();
            lateralPower = params.linearGain * (segEndPoint - currentPoint).getDotProductOf(endVector);
        } else {
            lateralPower = params.maxPower / (1.0f + curvature * params.curvatureGain);
        }

        lateralPower *= std::fabs(std::pow(std::cos(angularError * M_PI / 180.0f), 9)) * (params.forwards ? 1.0f : -1.0f);

        float leftPower = lateralPower - angularPower;
        float rightPower = lateralPower + angularPower;

        float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
        if (ratio > 1.0f) {
            leftPower /= ratio;
            rightPower /= ratio;
        }

        left_motors.move(leftPower);
        right_motors.move(rightPower);
        pros::delay(10);
    }

    left_motors.brake();
    right_motors.brake();
}

// void followPath(const std::vector<Knot2>& knots, int timeout, Params params) {
//     auto splines = buildSplines(knots);

//     const int startTime = pros::millis();
//     int lastTime = startTime;

//     int smallExitTime = 0;
//     int largeExitTime = 0;
//     int velocityExitTime = 0;
//     int angleExitTime = 0;

//     size_t seg = 0;
//     float tPrev = -1.0f;
//     bool close = false;

//     while (pros::millis() - startTime < timeout) {
//         QuinticHermiteSpline& spline = splines[seg];
//         const bool isLast = (seg + 1 == splines.size());

//         lemlib::Pose pose = chassis.getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         // Current segment end info
//         const Point2 segEndPoint = spline.getPointAt(1.0f);
//         const float distToSegEnd = currentPoint.getDistanceTo(segEndPoint);

//         // mark "close to joint/end"
//         if (!close && distToSegEnd <= params.closeDistance) close = true;

//         // closest point on current segment
//         float t = spline.getClosestParameterTo(currentPoint, tPrev);
//         tPrev = t;

//         Point2 closestPoint = spline.getPointAt(t);
//         Line closestTangent = spline.getTangentLineAt(t);
//         Vector2 tangentVector = spline.getFirstDerivativeAt(t);

//         Vector2 distanceVector = currentPoint - closestPoint;
//         float curvature = spline.getCurvatureAt(t);
//         float signedXTE = currentPoint.getDistanceTo(closestPoint) *
//                           getSignOf(distanceVector.getCrossProductOf(tangentVector));

//         // Cross-track correction (same as you had)
//         if (!close) {
//             float theta = params.crossTrackGain * signedXTE * curvature;
//             theta = std::clamp(theta, -HALF_PI, HALF_PI);
//             closestTangent = closestTangent.withRotation(theta, closestPoint);
//         }

//         // ---- CHAINING LOGIC: choose which "goal tangent" we intersect with ----
//         // Default: use end tangent of THIS segment.
//         // Near a joint and not last: use start tangent of NEXT segment (guides you into next segment).
//         Line goalTangent = spline.getTangentLineAt(1.0f);
//         Line goalOrthogonal = orthogonalLineAtEnd(spline, params.forwards);

//         if (!isLast && close) {
//             // use next segment’s start tangent at the joint point
//             goalTangent = splines[seg + 1].getTangentLineAt(0.0f);

//             // orthogonal line through the joint based on next direction (optional but nice)
//             // build orthogonal using next segment start derivative
//             const Point2 joint = segEndPoint;
//             Vector2 nextVec = splines[seg + 1].getFirstDerivativeAt(0.0f).getUnitVector() *
//                               (params.forwards ? 1.0f : -1.0f);
//             Vector2 nextOrtho(-nextVec.y, nextVec.x);
//             goalOrthogonal = Line(joint, nextOrtho);
//         }

//         // Compute carrot point via line intersection
//         Point2 carrotPoint;
//         if (close && isLast) {
//             // final approach: go straight to final end point
//             carrotPoint = segEndPoint;
//         } else if (std::fabs(closestTangent.d.getUnitVector().getCrossProductOf(goalTangent.d.getUnitVector()))
//                    < params.kEpsilon) {
//             carrotPoint = goalOrthogonal.getIntersectionWith(closestTangent);
//         } else {
//             carrotPoint = goalTangent.getIntersectionWith(closestTangent);
//         }

//         // Ensure carrot is “ahead” of tangent
//         Vector2 carrotVector = carrotPoint - closestPoint;
//         if (tangentVector.getDotProductOf(carrotVector) < 0.0f) {
//             carrotPoint = carrotPoint.getReflectedAcross(closestPoint);
//             carrotVector = carrotPoint - closestPoint;
//         }

//         // Target angle:
//         // - only lock to endAngle on the LAST segment when close
//         float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
//         float targetAngle;
//         float finalEndAngle = endAngleDeg(spline, params.forwards);
//         if (isLast && close) targetAngle = finalEndAngle;
//         else targetAngle = currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI;

// 		// targetAngle += params.forwards ? 0.0f : 180.0f;

//         float angularError = getAngleError(targetAngle, currentAngle);
//         float angularPower = params.angularGain * angularError;

//         const int currentTime = pros::millis();
//         int deltaTime = currentTime - lastTime;
//         lastTime = currentTime;

//         // ---- SWITCH SEGMENT when near end and progressed enough ----
//         // Important: do this BEFORE exit logic, otherwise you’ll “exit early” at joints.
//         if (!isLast && distToSegEnd <= params.switchDistance && t >= params.switchT) {
//             seg++;
//             tPrev = -1.0f;
//             close = false;

//             // reset timers that were based on end distance/angle conditions
//             smallExitTime = 0;
//             largeExitTime = 0;
//             velocityExitTime = 0;
//             angleExitTime = 0;

//             // skip power output this iteration so we recompute using new segment next loop
//             pros::delay(10);
//             continue;
//         }

//         // ---- EXIT LOGIC: only on final segment ----
//         if (isLast) {
//             const bool inSmallExitRange = (distToSegEnd <= params.smallExitRange);
//             const bool inLargeExitRange = (distToSegEnd <= params.largeExitRange);

//             if (inSmallExitRange) smallExitTime += deltaTime;
//             else smallExitTime = 0;

//             if (inSmallExitRange) largeExitTime = 0;
//             else if (inLargeExitRange) largeExitTime += deltaTime;
//             else largeExitTime = 0;

//             if (std::fabs(angularError) <= params.angleExitRange) angleExitTime += deltaTime;
//             else angleExitTime = 0;

//             const bool smallExit = (smallExitTime >= params.smallExitTimeout);
//             const bool largeExit = (largeExitTime >= params.largeExitTimeout);
//             const bool angleExit = (angleExitTime >= params.angleExitTimeout);

//             if (currentTime - startTime >= timeout || (smallExit && largeExit && angleExit)) break;
//         } else {
//             if (currentTime - startTime >= timeout) break;
//         }

//         // Linear power (same shape as yours, but for non-last segments don’t use endVector-to-final)
//         float lateralPower;
//         if (isLast && close) {
//             // final “pull-in” along end direction
//             Vector2 endVector = spline.getFirstDerivativeAt(1.0f).getUnitVector() *
//                                 (params.forwards ? 1.0f : -1.0f);
//             lateralPower = params.linearGain * (segEndPoint - currentPoint).getDotProductOf(endVector);
//         } else {
//             lateralPower = params.maxPower / (1.0f + curvature * params.curvatureGain);
//         }

//         lateralPower *= std::fabs(std::pow(std::cos(angularError * M_PI / 180.0f), 9));// * (params.forwards ? 1.0f : -1.0f);

//         float leftPower = lateralPower - angularPower;
//         float rightPower = lateralPower + angularPower;

//         float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
//         if (ratio > 1.0f) {
//             leftPower /= ratio;
//             rightPower /= ratio;
//         }

//         left_motors.move(leftPower);
//         right_motors.move(rightPower);
//         pros::delay(10);
//     }

//     left_motors.brake();
//     right_motors.brake();
// }



/*void follow(const QuinticHermiteSpline& spline, int timeout, Params params) { // real
    // take the mutex
    // this->requestMotionStart();
    // // were all motions cancelled?
    // if (!this->motionRunning) return;
    // // if the function is async, run it in a new task
    // if (async) {
    //     pros::Task task([&]() { followSpline(spline, timeout, params, false); });
    //     this->endMotion();
    //     pros::delay(10); // delay to give the task time to start
    //     return;
    // }

    // reset PIDs and exit conditions
    // s_lateralPID.reset();
    // s_lateralLargeExit.reset();
    // s_lateralSmallExit.reset();
    // s_angularPID.reset();
    // s_angularLargeExit.reset();
    // s_angularSmallExit.reset();

    // calculate target pose in standard form
    // Pose target(x, y, M_PI_2 - degToRad(theta));
    // if (!params.forwards) target.theta = fmod(target.theta + M_PI, 2 * M_PI); // backwards movement

    // use global horizontalDrift is horizontalDrift is 0
    // if (params.horizontalDrift == 0) params.horizontalDrift = drivetrain.horizontalDrift;

    // initialize vars used between iterations
    // Pose lastPose = getPose();
    // distTraveled = 0;
    // Timer timer(timeout);
    const Point2 endPoint = spline.getPointAt(1.0f);
	const Vector2 endTangent = spline.getFirstDerivativeAt(1.0f);
    const float endAngle = params.forwards ? endTangent.getAngle() * 180.0f / M_PI : endTangent.getAngle() * 180.0f / M_PI + 180.0f;
    float prevT = -1.0f;
    bool close = false;
	const int startTime = pros::millis();
    while (pros::millis() - startTime < timeout) {
    // bool lateralSettled = false;
    // bool prevSameSide = false;
    // float prevLateralOut = 0; // previous lateral power
    // float prevAngularOut = 0; // previous angular power
    // const int compState = pros::competition::get_status();

    // main loop
        // update position
        const lemlib::Pose pose = chassis.getPose();
        Point2 currentPoint(pose.x, pose.y);

        // update distance traveled
        // distTraveled += pose.distance(lastPose);
        // lastPose = pose;
        float t = spline.getClosestParameterTo(currentPoint, prevT);
        prevT = t;
    
        float curvature = spline.getCurvatureAt(t);
        float scaledLookaheadDistance = params.lookaheadDistance / (1.0f + params.curvatureGain * std::fabs(curvature));

        if (!close && currentPoint.getDistanceTo(endPoint) < scaledLookaheadDistance) close = true;

        // check if the lateral controller has settled
        // if (s_lateralLargeExit.getExit() && s_lateralSmallExit.getExit()) lateralSettled = true;

        Point2 carrotPoint = endPoint;
        if (!close) {
            Point2  closestPoint = spline.getPointAt(t);
            Vector2 tangentVector = spline.getFirstDerivativeAt(t);
            Vector2 distanceVector = currentPoint - closestPoint;
            float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));
            float theta = params.crossTrackGain * signedXTE * curvature;
            Vector2 carrotVector = tangentVector.getRotatedBy(theta).getUnitVector() * scaledLookaheadDistance;
            carrotPoint = closestPoint + carrotVector;
        }

        //implement the same side thing if necessary, for now seems kind of useless

        float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
        float targetAngle  = params.forwards ? currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI : currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI + 180.0f;
        float angularError = close ? getAngleError(endAngle, currentAngle) : getAngleError(targetAngle, currentAngle);
        float lateralError = spline.getArcLengthBetween(t, 1.0f) * (params.forwards ? 1.0f : -1.0f);
        if (close) {
            lateralError *= std::fabs(std::cos(angularError * M_PI / 180.0f));
        }

        // update exit conditions
        // s_lateralSmallExit.update(lateralError);
        // s_lateralLargeExit.update(lateralError);
        // s_angularSmallExit.update(angularError);
        // s_angularLargeExit.update(angularError);

        // get output from PIDs
        float lateralOutput = params.linearGain * lateralError; //s_lateralPID.update(lateralError);
        float angularOutput = params.angularGain * angularError; //s_angularPID.update(angularError);
   
        //can try slew/clamping

        // constrain lateral output by the max speed it can travel at without
        // try overturn
        // const float overturn = fabs(angularOut) + fabs(lateralOut) - params.maxPower;
        // if (overturn > 0) lateralOut -= lateralOut > 0 ? overturn : -overturn;

        // prevent moving in the wrong direction
        // if (params.forwards && !close) lateralOutput = std::fmax(lateralOutput, 0);
        // else if (!params.forwards && !close) lateralOutput = std::fmin(lateralOutput, 0);

        // infoSink()->debug("lateralOut: {} angularOut: {}", lateralOutput, angularOutput);

        // ratio the speeds to respect the max speed
        float leftPower = lateralOutput - angularOutput;
        float rightPower = lateralOutput + angularOutput;

        // float maxPower = params.maxPower / (1.0f + params.curvatureGain * curvature);

        const float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
        if (ratio > 1.0f) {
            leftPower /= ratio;
            rightPower /= ratio;
        }

        // move the drivetrain
		left_motors.move(leftPower);
		right_motors.move(rightPower);
        // drivetrain.leftMotors->move(leftPower);
        // drivetrain.rightMotors->move(rightPower);

        // delay to save resources
        pros::delay(10);
    }
	left_motors.brake();
	right_motors.brake();
    // stop the drivetrain
    // drivetrain.leftMotors->move(0);
    // drivetrain.rightMotors->move(0);
    // set distTraveled to -1 to indicate that the function has finished
    // distTraveled = -1;
    // this->endMotion();
}*/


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


// void solo_awp_push() {
//     chassis.setPose(-47, -7.5, 0);

//     move_intake(127);
//     chassis.moveToPoint(-47, 5, 500);
//     // chassis.waitUntilDone();
//     chassis.moveToPoint(-47, -45.35, 1350, {.forwards=false});
//     pros::delay(500);
//     scraper.extend();
//     chassis.waitUntilDone();
//     chassis.turnToHeading(270, 450);
//     chassis.waitUntilDone();
//     chassis.moveToPoint(-60, -46.5, 800, {.maxSpeed=80});
//     chassis.waitUntilDone();
//     // pros::delay(300);s
//     chassis.moveToPoint(-28, -47.15, 1800, {.forwards=false, .maxSpeed=80});
//     chassis.waitUntil(20);
// 	hood.extend();
// 	scraper.retract();
// 	chassis.waitUntilDone();
// 	// pros::delay(700);
//     // hood.extend();
//     // move_intake(127);
//     // scraper.retract();
//     // chassis.waitUntilDone();
//     // pros::delay(500);
// 	move_intake(0);
//     chassis.turnToPoint(-23.75, -22, 650);
//     chassis.waitUntilDone();
// 	hood.retract();
//     move_intake(-127, -127, 127);
//     chassis.moveToPoint(-23.75, -22, 700);
//     pros::delay(340);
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
//     chassis.turnToPoint(-20, 12, 300);
//     chassis.waitUntilDone();
//     move_intake(127);
//     // hood.retract();
//     scraper.retract();
//     chassis.moveToPoint(-20, 12, 1300, {.maxSpeed=100});
//     pros::delay(690);
//     scraper.extend();
//     chassis.waitUntilDone();
//     // pros::delay(300);
//     // chassis.turnToHeading(315, 350);
// 	chassis.turnToPoint(-8.5, 11.5, 350, {.forwards=false});
//     chassis.waitUntilDone();
//     chassis.moveToPoint(-8.5, 11.5, 800, {.forwards=false});
//     pros::delay(600);
//     move_intake(-127);
//     chassis.waitUntilDone();
// 	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
//     move_intake(-127, 127, 0);
// 	pros::delay(500);

// 	// move_intake(-80, -80, 127);
// 	chassis.moveToPoint(-46, 47.95, 1300, {.maxSpeed=100});
// 	intake_top.move(127);
// 	intake_middle.move(-127);
// 	intake_bottom.move(127);
// 	chassis.waitUntilDone();
// 	left_motors.brake();
// 	right_motors.brake();
// 	move_intake(127);
// 	float theta = (90 - chassis.getPose().theta) * M_PI / 180;
// 	float y = 71 - ((right_distance.get_distance() - (1 * std::tan(theta))) * std::cos(theta - M_PI) / 25.4) - (3.75 * std::cos(theta - M_PI)); //(left_distance.get_distance() - right_distance.get_distance()) * std::cos(theta - M_PI) / 25.4 + (1 * std::sin(theta - M_PI));
// 	chassis.setPose(chassis.getPose().x, y, chassis.getPose().theta); //first reset
// 	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
// 	// chassis.turnToPoint(-58, 47.5, 500);
// 	chassis.turnToHeading(270, 400);
// 	chassis.waitUntilDone();
// 	// pros::delay(10000000000000000000);
// 	chassis.moveToPoint(-60.25, 47.7, 1100, {.maxSpeed=80});
// 	chassis.waitUntilDone();
// 	chassis.moveToPoint(-25, 47.85, 2000, {.forwards=false});
// 	chassis.waitUntil(20);
// 	hood.extend();
// 	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
// 	// chassis.turnToHeading(270, 1000);
// 	// scraper.retract();
// 	// chassis.waitUntilDone();
// }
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