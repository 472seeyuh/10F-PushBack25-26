// #include <cmath>
// #include "lemlib/chassis/chassis.hpp"
// #include "lemlib/logger/logger.hpp"
// #include "lemlib/timer.hpp"
// #include "lemlib/util.hpp"
// #include "pros/misc.hpp"
// #include "ports.h"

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

// void lemlib::Chassis::followSpline(const QuinticHermiteSpline& spline, int timeout, Params params, bool async) {
//     // take the mutex
//     this->requestMotionStart();
//     // were all motions cancelled?
//     if (!this->motionRunning) return;
//     // if the function is async, run it in a new task
//     if (async) {
//         pros::Task task([&]() { followSpline(spline, timeout, params, false); });
//         this->endMotion();
//         pros::delay(10); // delay to give the task time to start
//         return;
//     }

//     // reset PIDs and exit conditions
//     s_lateralPID.reset();
//     s_lateralLargeExit.reset();
//     s_lateralSmallExit.reset();
//     s_angularPID.reset();
//     s_angularLargeExit.reset();
//     s_angularSmallExit.reset();

//     // calculate target pose in standard form
//     // Pose target(x, y, M_PI_2 - degToRad(theta));
//     // if (!params.forwards) target.theta = fmod(target.theta + M_PI, 2 * M_PI); // backwards movement

//     // use global horizontalDrift is horizontalDrift is 0
//     // if (params.horizontalDrift == 0) params.horizontalDrift = drivetrain.horizontalDrift;

//     // initialize vars used between iterations
//     Pose lastPose = getPose();
//     distTraveled = 0;
//     Timer timer(timeout);
//     const Point2 endPoint = spline.getPointAt(1.0f);
// 	const Vector2 endTangent = spline.getFirstDerivativeAt(1.0f);
//     const float endAngle = params.forwards ? endTangent.getAngle() * 180.0f / M_PI : endTangent.getAngle() * 180.0f / M_PI + 180.0f;
//     float prevT = -1.0f;
//     bool close = false;
//     bool lateralSettled = false;
//     // bool prevSameSide = false;
//     // float prevLateralOut = 0; // previous lateral power
//     // float prevAngularOut = 0; // previous angular power
//     const int compState = pros::competition::get_status();

//     // main loop
//     while (!timer.isDone() &&
//            ((!lateralSettled || (!s_angularLargeExit.getExit() && !s_angularSmallExit.getExit())) || !close) &&
//            this->motionRunning) {
//         // update position
//         const Pose pose = getPose();
//         Point2 currentPoint(pose.x, pose.y);

//         // update distance traveled
//         distTraveled += pose.distance(lastPose);
//         lastPose = pose;
//         float t = spline.getClosestParameterTo(currentPoint, prevT);
//         prevT = t;
    
//         float curvature = spline.getCurvatureAt(t);
//         float scaledLookaheadDistance = params.lookaheadDistance / (1.0f + params.curvatureGain * std::fabs(curvature));

//         if (!close && currentPoint.getDistanceTo(endPoint) < scaledLookaheadDistance) close = true;

//         // check if the lateral controller has settled
//         if (s_lateralLargeExit.getExit() && s_lateralSmallExit.getExit()) lateralSettled = true;

//         Point2 carrotPoint = endPoint;
//         if (!close) {
//             Point2  closestPoint = spline.getPointAt(t);
//             Vector2 tangentVector = spline.getFirstDerivativeAt(t);
//             Vector2 distanceVector = currentPoint - closestPoint;
//             float signedXTE = currentPoint.getDistanceTo(closestPoint) * getSignOf(distanceVector.getCrossProductOf(tangentVector));
//             float theta = params.crossTrackGain * signedXTE * curvature;
//             Vector2 carrotVector = tangentVector.getRotatedBy(theta).getUnitVector() * scaledLookaheadDistance;
//             carrotPoint = closestPoint + carrotVector;
//         }

//         //implement the same side thing if necessary, for now seems kind of useless

//         float currentAngle = params.forwards ? 90.0f - pose.theta : 270.0f - pose.theta;
//         float targetAngle  = params.forwards ? currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI : currentPoint.getAngleTo(carrotPoint) * 180.0f / M_PI + 180.0f;
//         float angularError = close ? getAngleError(endAngle, currentAngle) : getAngleError(targetAngle, currentAngle);
//         float lateralError = spline.getArcLengthBetween(t, 1.0f) * (params.forwards ? 1.0f : -1.0f);
//         if (close) {
//             lateralError *= std::fabs(std::cos(angularError * M_PI / 180.0f));
//         }

//         // update exit conditions
//         s_lateralSmallExit.update(lateralError);
//         s_lateralLargeExit.update(lateralError);
//         s_angularSmallExit.update(angularError);
//         s_angularLargeExit.update(angularError);

//         // get output from PIDs
//         float lateralOutput = s_lateralPID.update(lateralError);
//         float angularOutput = s_angularPID.update(angularError);
   
//         //can try slew/clamping

//         // constrain lateral output by the max speed it can travel at without
//         // try overturn
//         // const float overturn = fabs(angularOut) + fabs(lateralOut) - params.maxPower;
//         // if (overturn > 0) lateralOut -= lateralOut > 0 ? overturn : -overturn;

//         // prevent moving in the wrong direction
//         // if (params.forwards && !close) lateralOutput = std::fmax(lateralOutput, 0);
//         // else if (!params.forwards && !close) lateralOutput = std::fmin(lateralOutput, 0);

//         infoSink()->debug("lateralOut: {} angularOut: {}", lateralOutput, angularOutput);

//         // ratio the speeds to respect the max speed
//         float leftPower = lateralOutput - angularOutput;
//         float rightPower = lateralOutput + angularOutput;

//         // float maxPower = params.maxPower / (1.0f + params.curvatureGain * curvature);

//         const float ratio = std::max(std::fabs(leftPower), std::fabs(rightPower)) / params.maxPower;
//         if (ratio > 1.0f) {
//             leftPower /= ratio;
//             rightPower /= ratio;
//         }

//         // move the drivetrain
//         drivetrain.leftMotors->move(leftPower);
//         drivetrain.rightMotors->move(rightPower);

//         // delay to save resources
//         pros::delay(10);
//     }

//     // stop the drivetrain
//     drivetrain.leftMotors->move(0);
//     drivetrain.rightMotors->move(0);
//     // set distTraveled to -1 to indicate that the function has finished
//     distTraveled = -1;
//     this->endMotion();
// }