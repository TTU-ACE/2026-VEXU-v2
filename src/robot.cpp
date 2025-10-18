#include "robot.hpp"
#include "constants.hpp"
#include "pros/motors.hpp"
#include "pros/rtos.hpp"

Robot::Robot()
    : 
        leftBase({FL_PULLEY_ID, FL_GEAR_ID, BL_GEAR_ID, BL_PULLEY_ID}, DT_INTERNAL_GEARSET, DT_MOTOR_UNITS),
        rightBase({FR_PULLEY_ID, FR_GEAR_ID, BR_GEAR_ID, BR_PULLEY_ID}, DT_INTERNAL_GEARSET, DT_MOTOR_UNITS),

        // Create a Lemlib Drivetrain
        drivetrain(
            &leftBase, 
            &rightBase,
            BOT_TRACK_WIDTH,            
            BOT_WHEEL_DIAM,
            BOT_WHEEL_RPM,              
            0
        ),

        // Create the Chassis object
        chassis(
            drivetrain,
            linearController,      
            angularController,     
            driveSensors,          
            &throttleCurve,        // Optional joystick expo curve
            &steerCurve            // Optional joystick expo curve
        ),

        biRoller(BASKET_INTAKE_ROLLER_ID, ROLLER_INTERNAL_GEARSET, ROLLER_MOTOR_UNITS),
        bcRoller(BASKET_CENTER_ROLLER_ID, ROLLER_INTERNAL_GEARSET, ROLLER_MOTOR_UNITS),
        scRoller(SCORE_CENTER_ROLLER_ID, ROLLER_INTERNAL_GEARSET, ROLLER_MOTOR_UNITS),
        siRoller(SCORE_INTAKE_ROLLER_ID, ROLLER_INTERNAL_GEARSET, ROLLER_MOTOR_UNITS),
        topRoller(TOP_ROLLER_ID, ROLLER_INTERNAL_GEARSET, ROLLER_MOTOR_UNITS),

        hoodPiston(HOOD_ADI_PORT, HOOD_START_EXTENDED, HOOD_EXTENDED_IS_LOW)

{
    //biRoller,bcRoller,scRoller,siRoller,topRoller.set_brake_mode(DT_BREAK_MODE);
}

//add functions here ------------------------------------------------------------------

//arcade drive through lemlib chassis
void Robot::arcade(double forward, double turn) {
    chassis.arcade(forward, turn);
}

//intake to the center basket
void Robot::intake_center() {
    biRoller.move_velocity(ROLLER_SPEED);
    bcRoller.move_velocity(ROLLER_SPEED);
    scRoller.move_velocity(ROLLER_SPEED);
    siRoller.move_velocity(ROLLER_SPEED);
}
        
//intake to the back basket
void Robot::intake_back() {
    biRoller.move_velocity(ROLLER_SPEED);
    bcRoller.move_velocity(ROLLER_SPEED);
    scRoller.move_velocity(ROLLER_SPEED);
    siRoller.move_velocity(ROLLER_SPEED);
}
        
//scoring teir selector
void Robot::score_select(int increment) {
    int oldTier = scoreTier;
    scoreTier += increment;

    //rollover through 1-3
    if (scoreTier > 3) {
        scoreTier = 1;
    }
    else if (scoreTier < 1) {
        scoreTier = 3;
    }
}
        
//score at teir defined by the score index
void Robot::score() {
    //switch to preform action according to the index
    switch (scoreTier) {
        case 1:
            bcRoller.move_velocity(ROLLER_SPEED - ROLLER_SPEED_DIFFERENTIAL);
            scRoller.move_velocity(ROLLER_SPEED);
            siRoller.move_velocity(ROLLER_SPEED);
            break;
    
        case 2:
            bcRoller.move_velocity(ROLLER_SPEED - ROLLER_SPEED_DIFFERENTIAL);
            scRoller.move_velocity(ROLLER_SPEED);
            siRoller.move_velocity(ROLLER_SPEED);
            topRoller.move_velocity(ROLLER_SPEED);
            break;

        case 3:
            bcRoller.move_velocity(ROLLER_SPEED - ROLLER_SPEED_DIFFERENTIAL);
            scRoller.move_velocity(ROLLER_SPEED);
            siRoller.move_velocity(ROLLER_SPEED);
            topRoller.move_velocity(ROLLER_SPEED);
            break;

        default:
            break;
    }
}

//stop all rollers
void Robot::roller_stop_all() {}

//check if the hood is extended and extend if not
void Robot::hood_check() {
    switch (hoodPiston.is_extended()) {
        case 0:
            hoodPiston.extend();

        default:
            break;
    }
}