#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include "main.h"
#include <cstdint>
#include "lemlib/api.hpp"

//motor IDs --------------------------------------------------------------------------------
//right side of the dt
inline signed char FR_PULLEY_ID = 13;
inline signed char FR_GEAR_ID = -16;
inline signed char BR_PULLEY_ID = 5;
inline signed char BR_GEAR_ID = -6;

//left side of the dt
inline signed char FL_PULLEY_ID = -15;
inline signed char FL_GEAR_ID = 17;
inline signed char BL_PULLEY_ID = -3;
inline signed char BL_GEAR_ID = 7;

//rollers
inline signed char BASKET_INTAKE_ROLLER_ID = 2;
inline signed char BASKET_CENTER_ROLLER_ID = 11;
inline signed char SCORE_CENTER_ROLLER_ID = 12;
inline signed char SCORE_INTAKE_ROLLER_ID = 1;
inline signed char TOP_ROLLER_ID = 4;

//dt constants -----------------------------------------------------------------------------
inline pros::MotorBrake DT_BREAK_MODE = pros::MotorBrake::brake;
inline pros::MotorUnits DT_MOTOR_UNITS = pros::MotorUnits::degrees;
inline pros::MotorCartridge DT_INTERNAL_GEARSET = pros::MotorCartridge::ratio_6_to_1;
inline double DT_EXTERNAL_GEARSET = 1.0;
inline double DT_TOTAL_GEAR_RATIO = 1.0/6.0;

inline double BOT_TRACK_WIDTH = (11.619 + 10.619) / 2; // measure in inches (split the difference between the outside and inside)
inline double BOT_WHEEL_DIAM = lemlib::Omniwheel::NEW_275;  // 2.75" wheels
inline double BOT_WHEEL_RPM = 600.0; // 6:1

//rollers constants ------------------------------------------------------------------------
inline pros::MotorBrake ROLLER_BREAK_MODE = pros::MotorBrake::brake;
inline pros::MotorUnits ROLLER_MOTOR_UNITS = pros::MotorUnits::degrees;
inline pros::MotorCartridge ROLLER_INTERNAL_GEARSET = pros::MotorCartridge::ratio_6_to_1; //this is not right
inline double ROLLER_SPEED = 50.0;
inline double ROLLER_SPEED_DIFFERENTIAL = 0.0; //to determine which side of the center basket the block goes

//pnuematics -------------------------------------------------------------------------------
inline signed char HOOD_ADI_PORT = 'G';
inline bool HOOD_START_EXTENDED = false; // Set to true if clamp starts extended
inline bool HOOD_EXTENDED_IS_LOW = false; // Set to true if extended is low signal;
//other stuff

//sensors ----------------------------------------------------------------------------------
inline signed char IMU_ID = 14;
inline pros::IMU imu(IMU_ID); //unconventional, but allows ds controller to be in this file

//color sensors
inline signed char CAM1_ID = 0; //THese aren
inline signed char CAM2_ID = 0;
inline signed char CAM3_ID = 0;

//odometry
inline signed char VERTICAL_ODOM = 0;
inline signed char HORIZONAL_ODOM = 0; //might be a second vertical odom pod

//controllers -------------------------------------------------------------------------------
//TODO all of these need to be tuned
inline lemlib::ControllerSettings linearController(
    50.0,   // kP
    0.0,    // kI
    10,      // kD
    3,      // integral anti-windup
    1,      // small error range (inches)
    100,    // small error timeout (ms)
    3,      // large error range (inches)
    500,    // large error timeout (ms)
    0      // max slew (acceleration)
);

// 25-0217 tuned
inline lemlib::ControllerSettings angularController(
    7.0,    // kP
    0.0,    // kI
    70,     // kD
    3.0,    // integral anti-windup
    1.0,    // small error range (degrees)
    100,    // small error timeout (ms)
    3.0,    // large error range (degrees)
    500,    // large error timeout (ms)
    0.0     // max slew (acceleration)
);


// Optional input curves for driver control
inline lemlib::ExpoDriveCurve throttleCurve(
    3,     // joystick deadband out of 127
    10,    // minimum output
    1.019  // expo gain
);

inline lemlib::ExpoDriveCurve steerCurve(
    3,
    10,
    1.019
);

// 3) Odom sensors
// If you do not have tracking wheels or IMU for your small bot, set these to nullptr.
// If you have an inertial sensor, pass its pointer. 
inline lemlib::OdomSensors driveSensors(
    nullptr, // vertical tracking wheel
    nullptr, // second vertical tracking wheel
    nullptr, // horizontal tracking wheel
    nullptr, // second horizontal tracking wheel
    &imu  // inertial sensor pointer (e.g. new pros::Imu(...))
);

//button map -------------------------------------------------------------------------------
inline pros::controller_digital_e_t POSITIVE_INCRIMENT = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_UP;
inline pros::controller_digital_e_t NEGATIVE_INCRIMENT = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_DOWN;
inline pros::controller_digital_e_t SCORE = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_A;
inline pros::controller_digital_e_t INTAKE_CENTER = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_B;
inline pros::controller_digital_e_t INTAKE_BACK = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_X;
// inline pros::controller_digital_e_t UP = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_UP;
// inline pros::controller_digital_e_t UP = pros::controller_digital_e_t::E_CONTROLLER_DIGITAL_UP;



#endif