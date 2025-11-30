#pragma once

#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "mp/Includes.hpp"

// extern Robot robot;

// drivetrain motors
extern pros::MotorGroup left_motors;
extern pros::MotorGroup right_motors;

// drivetrain object
extern lemlib::Drivetrain drivetrain;

// V5 inertial sensor
extern pros::Imu imu;

// rotational sensors for tracking wheels
extern pros::Rotation left_vertical;
extern pros::Rotation right_vertical;
extern pros::Rotation horizontal;

// tracking wheel objects
extern lemlib::TrackingWheel left_vertical_wheel;
extern lemlib::TrackingWheel right_vertical_wheel;
extern lemlib::TrackingWheel horizontal_wheel;

// odometry sensor object
extern lemlib::OdomSensors odom_sensors;

// PID controller objects
extern lemlib::ControllerSettings lateral_controller;
extern lemlib::ControllerSettings angular_controller;

// chassis object
extern lemlib::Chassis chassis;

// controller
extern pros::Controller controller;

// other motor objects
extern pros::Motor intake_top; // 5.5 watts
extern pros::Motor intake_middle; // 5.5 watts
extern pros::Motor intake_bottom;

// pistons
extern pros::adi::Pneumatics scraper;
extern pros::adi::Pneumatics hood;
extern pros::adi::Pneumatics descoreRight;
extern pros::adi::Pneumatics descoreLeft;
extern pros::adi::Pneumatics piston5;
extern pros::adi::Pneumatics piston6;

// color sort sensor
// extern pros::Optical optical;

// double park macro sensor
// extern pros::Distance 
