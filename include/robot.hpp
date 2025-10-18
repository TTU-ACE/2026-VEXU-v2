#ifndef ROBOT_HPP
#define ROBOT_HPP

#include "api.h"
#include "lemlib/api.hpp"
#include <iostream>

class Robot {
    public:
        Robot();

        // ------------- functions ------------
        void arcade(double forward, double turn);
        void intake_center(); //will eventually convert to "intake"
        void intake_back();
        void score_select(int increment);
        void score();
        void roller_stop_all();

        void hood_check();

        // ------------- dt stuff -------------
        pros::MotorGroup leftBase;
        pros::MotorGroup rightBase;
        lemlib::Drivetrain drivetrain;
        lemlib::Chassis chassis;

        // -------------- Motors --------------
        pros::Motor biRoller; //basket side intake
        pros::Motor bcRoller; //basket side center
        pros::Motor scRoller; //score side center
        pros::Motor siRoller; //score side intake
        pros::Motor topRoller; //top

        // ------------ pneumatics ------------
        pros::adi::Pneumatics hoodPiston;

        // ------------- sensors --------------
        //color sensors, odom pods, etc. etc.

    private:
        //idk, whatever I want to add here
        int scoreTier;

};

#endif