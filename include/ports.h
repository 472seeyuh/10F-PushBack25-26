#pragma once

#include "lemlib/chassis/chassis.hpp"
// #include "lemlib/chassis/trackingWheel.hpp"
#include "lemlib/exitcondition.hpp"
#include "lemlib/pid.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/distance.h"
#include "pros//optical.hpp"
#include "lemlib/api.hpp"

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

extern lemlib::PID s_lateralPID;
extern lemlib::PID s_angularPID;
extern lemlib::ExitCondition s_lateralLargeExit;
extern lemlib::ExitCondition s_lateralSmallExit;
extern lemlib::ExitCondition s_angularLargeExit;
extern lemlib::ExitCondition s_angularSmallExit;

// chassis object
extern lemlib::Chassis chassis;

// other motor objects
extern pros::Motor intake_top;
extern pros::Motor intake_middle;
extern pros::Motor intake_bottom;
extern pros::v5::MotorGroup intake_group;


extern pros::adi::Pneumatics scraper;
extern pros::adi::Pneumatics hood;
extern pros::adi::Pneumatics descore;
extern pros::adi::Pneumatics double_park;
extern pros::adi::Pneumatics odom_lift;
extern pros::adi::Pneumatics middle_descore;
// extern pros::adi::Pneumatics piston5;
// extern pros::adi::Pneumatics piston6;
// extern pros::adi::Pneumatics piston7;
extern pros::Distance left_distance;
extern pros::Distance right_distance;
extern pros::Distance front_distance;
extern pros::Distance front_distance_right;
extern pros::MotorGroup entire;
// sensors
extern pros::Distance park;
extern pros::Optical color_sort;

extern pros::Controller controller;