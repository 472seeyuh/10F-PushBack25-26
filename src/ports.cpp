#include "ports.h"
#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "pros/abstract_motor.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"

// drivetrain motors
pros::MotorGroup left_motors({-10, -8, -20}, pros::MotorGearset::blue);
pros::MotorGroup right_motors({9, 7, 19}, pros::MotorGearset::blue);

// instantiating drivetrain object with previous motors and other measurements
lemlib::Drivetrain drivetrain(&left_motors, // left motors
                              &right_motors, // right motors
                              11.624, // track width (inches) from center of one wheel to the other
                              lemlib::Omniwheel::NEW_325, // 3.25 inch omnis
                              450, // drivetrain rpm 450
                              2 // 2 for now
);

// V5 inertial sensor
pros::Imu imu(2);

// rotational sensors for tracking wheels
pros::Rotation vertical(5); // offset -2.857 in
pros::Rotation horizontal(4);  // offset -4.246 in

// instantiating tracking wheel objects with previous sensors, wheel diameters, and offsets
// for vertical tracking wheels: negative = left, positive = right
// for horizontal tracking wheels: negative = backwards, positive = forwards
lemlib::TrackingWheel vertical_wheel(&vertical, lemlib::Omniwheel::NEW_275, -3.25); // CHANGE OFFSETS
lemlib::TrackingWheel horizontal_wheel(&horizontal, lemlib::Omniwheel::NEW_275, -4.246);

// instantiating odometery sensor object with tracking wheels and inertial sensor
lemlib::OdomSensors odom_sensors(&vertical_wheel, // left vertical tracking wheel
                                 nullptr, // right vertical tracking wheel
                                 &horizontal_wheel, // horizontal tracking wheel
                                 nullptr,
                                 &imu // inertial sensor
);

// these two PID objects are temporary, will tune later
// lateral PID controller
lemlib::ControllerSettings lateral_controller(10, // proportional gain (kP)
                                            0, // integral gain (kI)
                                            45, // derivative gain (kD)
                                            3, // anti windup
                                            0.7, // small error range, in inches
                                            100, // small error range timeout, in milliseconds
                                            3, // large error range, in inches
                                            500, // large error range timeout, in milliseconds
                                            0 // maximum acceleration (slew)
);

// angular motion controller
lemlib::ControllerSettings angular_controller(3.5, // proportional gain (kP)
                                             0, // integral gain (kI)
                                             31, // derivative gain (kD)
                                             3, // anti windup
                                             1, // small error range, in degrees
                                             100, // small error range timeout, in milliseconds
                                             1, // large error range, in degrees
                                             500, // large error range timeout, in milliseconds
                                             0 // maximum acceleration (slew)
);
// lemlib::ControllerSettings lateral_controller(10, // proportional gain (kP)
//                                               0, // integral gain (kI)
//                                               3, // derivative gain (kD)
//                                               3, // anti windup
//                                               1, // small error range, in inches
//                                               100, // small error range timeout, in milliseconds
//                                               3, // large error range, in inches
//                                               500, // large error range timeout, in milliseconds
//                                               20 // maximum acceleration (slew)
// );

// // angular PID controller
// lemlib::ControllerSettings angular_controller(2, // proportional gain (kP)
//                                               0, // integral gain (kI)
//                                               10, // derivative gain (kD)
//                                               0, // anti windup
//                                               0, // small error range, in degrees
//                                               0, // small error range timeout, in milliseconds
//                                               0, // large error range, in degrees
//                                               0, // large error range timeout, in milliseconds
//                                               0 // maximum acceleration (slew)
// );

lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateral_controller, // lateral PID controller
                        angular_controller, // angular PID controller
                        odom_sensors); // odometry sensors

// controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

// rest of the motors on the robot

pros::Motor intake_top(6, pros::MotorGearset::green); // 5.5w (color sort, middle/top goal scoring)
pros::Motor intake_middle(-18, pros::MotorGearset::green); // 5.5w
pros::Motor intake_bottom(17, pros::MotorGearset::blue); // 11w

pros::adi::Pneumatics scraper('a', false);
pros::adi::Pneumatics hood('b', false);
pros::adi::Pneumatics descoreRight('c', false);
pros::adi::Pneumatics descoreLeft('d', false);
pros::adi::Pneumatics piston5('e', false); // remember to change names in ports.h
pros::adi::Pneumatics piston6('f', false);
