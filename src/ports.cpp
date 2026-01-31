#include "ports.h"
#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "pros/abstract_motor.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/optical.h"
#include "pros/optical.hpp"

// drivetrain motors
pros::MotorGroup left_motors({-10, -8, -20}, pros::MotorGearset::blue, pros::v5::MotorUnits::deg);
pros::MotorGroup right_motors({9, 7, 19}, pros::MotorGearset::blue, pros::v5::MotorUnits::deg);

// instantiating drivetrain object with previous motors and other measurements
lemlib::Drivetrain drivetrain(&left_motors, // left motors
                              &right_motors, // right motors
                              10.625, // track width (inches) from center of one wheel to the other
                              lemlib::Omniwheel::NEW_325, // 3.25 inch omnis
                              450, // drivetrain rpm 450
                              2 // 2 for now
);


// V5 inertial sensor
pros::Imu imu(2);

// rotational sensors for tracking wheels
// pros::Rotation left_vertical(14); // offset -2.857 in
// pros::Rotation right_vertical(-18); // offset 2.935 in
// pros::Rotation horizontal(-15);  // offset -4.246 in
pros::Rotation vertical(5);
pros::Rotation horizontal(4);

// instantiating tracking wheel objects with previous sensors, wheel diameters, and offsets
// for vertical tracking wheels: negative = left, positive = right
// for horizontal tracking wheels: negative = backwards, positive = forwards
// lemlib::TrackingWheel left_vertical_wheel(&left_vertical, 2.00, -2.857);
// lemlib::TrackingWheel right_vertical_wheel(&right_vertical, 2.00, 2.935);
// lemlib::TrackingWheel horizontal_wheel(&horizontal, 2.00, -4.246);
lemlib::TrackingWheel vertical_wheel(&vertical, 2.75, -0.25);
lemlib::TrackingWheel horizontal_wheel(&horizontal, 2.75, -4.5);

// instantiating odometery sensor object with tracking wheels and inertial sensor
lemlib::OdomSensors odom_sensors(&vertical_wheel, // left vertical tracking wheel
                                 nullptr, // right vertical tracking wheel
                                 &horizontal_wheel, // horizontal tracking wheel
                                 nullptr,
                                 &imu // inertial sensor
);

// these two PID objects are temporary, will tune later
// lateral PID controller
// lemlib::ControllerSettings lateral_controller(9.5, // proportional gain (kP)
//                                             0, // integral gain (kI)
//                                             60, // derivative gain (kD)
//                                             3, // anti windup
//                                             0.25, // small error range, in inches
//                                             100, // small error range timeout, in milliseconds
//                                             3, // large error range, in inches
//                                             500, // large error range timeout, in milliseconds
//                                             100 // maximum acceleration (slew)
// );


lemlib::ControllerSettings lateral_controller(  9.7, // proportional gain (kP)
                                                0, // integral gain (kI)
                                                96, // derivative gain (kD)
                                                3, // anti windup
                                                0.1, // small error range, in inches
                                                150, // small error range timeout, in milliseconds
                                                2, // large error range, in inches
                                                500, // large error range timeout, in milliseconds
                                                100 // maximum acceleration (slew)
);
// lemlib::ControllerSettings lateral_controller(  10, // proportional gain (kP)
//                                                 0, // integral gain (kI)
//                                                 75, // derivative gain (kD)
//                                                 3, // anti windup
//                                                 0.25, // small error range, in inches
//                                                 100, // small error range timeout, in milliseconds
//                                                 3, // large error range, in inches
//                                                 500, // large error range timeout, in milliseconds
//                                                 100 // maximum acceleration (slew)
// );
// lemlib::ControllerSettings lateral_controller(  8, // proportional gain (kP)
//                                                 0, // integral gain (kI)
//                                                 46.5, // derivative gain (kD)
//                                                 3, // anti windup
//                                                 1, // small error range, in inches
//                                                 100, // small error range timeout, in milliseconds
//                                                 3, // large error range, in inches
//                                                 500, // large error range timeout, in milliseconds
//                                                 0 // maximum acceleration (slew)
// );

// lemlib::ControllerSettings lateral_controller(  6, // proportional gain (kP)
//                                                 0, // integral gain (kI)
//                                                 3, // derivative gain (kD)
//                                                 0, // anti windup
//                                                 0, // small error range, in inches
//                                                 0, // small error range timeout, in milliseconds
//                                                 0, // large error range, in inches
//                                                 0, // large error range timeout, in milliseconds
//                                                 0 // maximum acceleration (slew)
// );
// angular motion controller ORIGINAL
// lemlib::ControllerSettings angular_controller(4.989, // proportional gain (kP)
//                                              0, // integral gain (kI)
//                                              42.5, // derivative gain (kD)
//                                              3, // anti windup
//                                              1, // small error range, in degrees
//                                              100, // small error range timeout, in milliseconds
//                                              1, // large error range, in degrees
//                                              500, // large error range timeout, in milliseconds
//                                              50 // maximum acceleration (slew)
// );
lemlib::ControllerSettings angular_controller(  3.1, // proportional gain (kP)
                                                0, // integral gain (kI)
                                                23, // derivative gain (kD)
                                                3, // anti windup
                                                1, // small error range, in degrees
                                                100, // small error range timeout, in milliseconds
                                                3, // large error range, in degrees
                                                500, // large error range timeout, in milliseconds
                                                0 // maximum acceleration (slew)
);
// lemlib::ControllerSettings angular_controller(  3, // proportional gain (kP)
//                                                 0, // integral gain (kI)
//                                                 22, // derivative gain (kD)
//                                                 3, // anti windup
//                                                 1, // small error range, in degrees
//                                                 100, // small error range timeout, in milliseconds
//                                                 3, // large error range, in degrees
//                                                 500, // large error range timeout, in milliseconds
//                                                 0 // maximum acceleration (slew)
// );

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

lemlib::PID s_lateralPID(10, 0, 0, lateral_controller.windupRange, true);
lemlib::PID s_angularPID(3.1, 0, 0, angular_controller.windupRange, true);
lemlib::ExitCondition s_lateralLargeExit(lateral_controller.largeError, lateral_controller.largeErrorTimeout);
lemlib::ExitCondition s_lateralSmallExit(lateral_controller.smallError, lateral_controller.smallErrorTimeout);
lemlib::ExitCondition s_angularLargeExit(angular_controller.largeError, angular_controller.largeErrorTimeout);
lemlib::ExitCondition s_angularSmallExit(angular_controller.smallError, angular_controller.smallErrorTimeout);

// rest of the motors on the robot

pros::Motor intake_top(6, pros::MotorGearset::green);
pros::Motor intake_middle(18, pros::MotorGearset::green);
pros::Motor intake_bottom(17, pros::MotorGearset::blue);

pros::MotorGroup intake_group({6, 18, 17});

pros::adi::Pneumatics scraper('h', false);
pros::adi::Pneumatics hood('f', false);
pros::adi::Pneumatics descore('e', false);
pros::adi::Pneumatics double_park('c', false);
pros::adi::Pneumatics odom_lift('d', true); // remember to change names in ports.h
pros::adi::Pneumatics middle_descore('g', false);
// pros::adi::Pneumatics piston6('h', false);
// pros::adi::Pneumatics piston7('h', false);

pros::Distance park(12);
pros::Distance left_distance(3);
pros::Distance right_distance(14);
pros::Distance front_distance(16);
pros::Distance front_distance_right(21);
pros::Optical color_sort(13);