#pragma once

#include "lemlib/api.hpp"
#include "api.h"

inline pros::Controller controller(pros::E_CONTROLLER_MASTER);

// drivetrain motors
inline pros::MotorGroup left_motors({-2, -4, -9}, pros::MotorGearset::blue, pros::v5::MotorUnits::deg);
inline pros::MotorGroup right_motors({1, 5, 10}, pros::MotorGearset::blue, pros::v5::MotorUnits::deg);

// instantiating drivetrain object with previous motors and other measurements
inline lemlib::Drivetrain drivetrain(&left_motors, // left motors
                              &right_motors, // right motors
                              10.625, // track width (inches) from center of one wheel to the other
                              lemlib::Omniwheel::NEW_325, // 3.25 inch omnis
                              450, // drivetrain rpm 450
                              2 // 2 for now
);

inline pros::Imu imu(10); // REPLACE THIS PORT I DIDNT CHECK YESTERDAY!!!!!!!!!!!!!!!!!!!!!
inline pros::Rotation vertical(5); // THESE PORTS TOO!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
inline pros::Rotation horizontal(4); // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

inline lemlib::TrackingWheel vertical_wheel(&vertical, 2.75, -0.25);
inline lemlib::TrackingWheel horizontal_wheel(&horizontal, 2.75, -4.5);

// instantiating odometery sensor object with tracking wheels and inertial sensor
inline lemlib::OdomSensors odom_sensors(&vertical_wheel, // left vertical tracking wheel
                                 nullptr, // right vertical tracking wheel
                                 &horizontal_wheel, // horizontal tracking wheel
                                 nullptr,
                                 &imu // inertial sensor
);

inline lemlib::ControllerSettings lateral_controller(  9.7, // proportional gain (kP)
                                                0, // integral gain (kI)
                                                96, // derivative gain (kD)
                                                3, // anti windup
                                                0.1, // small error range, in inches
                                                150, // small error range timeout, in milliseconds
                                                2, // large error range, in inches
                                                500, // large error range timeout, in milliseconds
                                                100 // maximum acceleration (slew)
);

inline lemlib::ControllerSettings angular_controller(  3.1, // proportional gain (kP)
                                                0, // integral gain (kI)
                                                23, // derivative gain (kD)
                                                3, // anti windup
                                                1, // small error range, in degrees
                                                100, // small error range timeout, in milliseconds
                                                3, // large error range, in degrees
                                                500, // large error range timeout, in milliseconds
                                                0 // maximum acceleration (slew)
);

inline lemlib::Chassis chassis(drivetrain, // drivetrain settings
                               lateral_controller, // lateral PID controller
                               angular_controller, // angular PID controller
                               odom_sensors); // odometry sensors

inline lemlib::PID s_lateralPID(10, 0, 0, lateral_controller.windupRange, true);
inline lemlib::PID s_angularPID(3.1, 0, 0, angular_controller.windupRange, true);
inline lemlib::ExitCondition s_lateralLargeExit(lateral_controller.largeError, lateral_controller.largeErrorTimeout);
inline lemlib::ExitCondition s_lateralSmallExit(lateral_controller.smallError, lateral_controller.smallErrorTimeout);
inline lemlib::ExitCondition s_angularLargeExit(angular_controller.largeError, angular_controller.largeErrorTimeout);
inline lemlib::ExitCondition s_angularSmallExit(angular_controller.smallError, angular_controller.smallErrorTimeout);

inline pros::Motor intake(-11, pros::v5::MotorGears::blue);
inline pros::Motor lever(20, pros::v5::MotorGears::blue);

inline pros::adi::Pneumatics scraper('A', false);
inline pros::adi::Pneumatics hood('H', false);
inline pros::adi::Pneumatics lift('E', false);
inline pros::adi::Pneumatics wing('B', false);
inline pros::adi::Pneumatics intakeLift('G', true);
inline pros::adi::Pneumatics odomLift('C', false);
inline pros::Rotation lever_rotation(15);
inline pros::Distance left_dist(3);
inline pros::Distance right_dist(14);
inline pros::Distance front_dist(21);

inline const float LEVER_TOP = 180.0f;
inline const float LEVER_BOTTOM = -10.0f;
inline const float THRESHOLD = 2.0f;
inline const float CUSHION_ZONE = 35.0f;
inline const float DEAD_ZONE = 5.0f;       
inline const int SLOW_POWER = 30;            
inline double lever_target = LEVER_BOTTOM;
inline bool lever_active = false;

inline void lever_task_fn() {
    while (true) {
        float current_pos = lever_rotation.get_position() / 100.0f;

        if (lever_target == LEVER_TOP) {
            lever_active = true;
            hood.extend();
            if (current_pos < (LEVER_TOP - DEAD_ZONE)) {
                lever.move(127);
            } else {
                lever.move(0);
            }
        } else {
            hood.retract();
            if (current_pos <= (LEVER_BOTTOM + DEAD_ZONE)) {
                lever.move(0);
            } else if (current_pos <= (LEVER_BOTTOM + CUSHION_ZONE)) {
                lever.move(-SLOW_POWER);
                lever_active = false;

            } else {
                lever.move(-127);
            }
        }

        bool r1 = controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1);
        bool r2 = controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2);

        if (r1 && r2) intake.move(0);
        else if (r1) intake.move(127);
        else if (r2) intake.move(-127);
        else if (lever_active) intake.move(127);
        else intake.move(0);

        pros::delay(20); 
    }
}
