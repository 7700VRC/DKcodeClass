/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       georgekirkman                                             */
/*    Created:      11/1/2025, 10:05:42 AM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

using namespace vex;

// A global instance of competition
competition Competition;

// define your global instances of motors and other devices here
brain Brain; 
controller Controller1;
motor LF=motor(PORT3,ratio6_1,true);
motor LB=motor(PORT11,ratio6_1,true);
motor RF=motor(PORT18,ratio6_1,false);
motor RB=motor(PORT19,ratio6_1,false);

//intake etc
motor InR=motor(PORT4,ratio6_1,false);
motor InL=motor(PORT5,ratio6_1,true);
motor Conveyor=motor(PORT6,ratio6_1,false);
motor Indexer=motor(PORT7,ratio6_1,false);

digital_out Pneu1(Brain.ThreeWirePort.A);

float D=3.25; //wheel diameter
float Pi=3.14; 
float G=3.0/5.0;
// Custom functions
void drive(int lspeed,int rspeed, int wt ){
  LF.spin(forward,lspeed,pct);
  LB.spin(forward,lspeed,pct);
  RF.spin(forward,rspeed,pct);
  RB.spin(forward,rspeed,pct);
  wait(wt,msec);
}

void driveVolts(int lspeed,int rspeed, int wt ){
  lspeed=lspeed*120;
  rspeed=rspeed*120;
  LF.spin(forward,lspeed,voltageUnits::mV);
  LB.spin(forward,lspeed,voltageUnits::mV);
  RF.spin(forward,rspeed,voltageUnits::mV);
  RB.spin(forward,rspeed,voltageUnits::mV);
  wait(wt,msec);
}

void driveBrake(){
  LF.stop(brake);
  LB.stop(brake);
  RF.stop(brake);
  RB.stop(brake);
}

void driveCoast(){
  LF.stop(coast);
  LB.stop(coast);
  RF.stop(coast);
  RB.stop(coast);
}

//intake and scoring

void load(){
  InR.spin(forward,100,pct);
  InL.spin(forward,100,pct);
  Conveyor.spin(forward,100,pct);
  Indexer.stop(brake);
}

void scoreMiddleHigh(){
  Pneu1.set(false);
  InR.spin(forward,100,pct);
  InL.spin(forward,100,pct);
  Conveyor.spin(forward,100,pct);
  Indexer.spin(forward,100,pct);
}

void scoreTube(){
  Pneu1.set(true);
  InR.spin(forward,100,pct);
  InL.spin(forward,100,pct);
  Conveyor.spin(forward,100,pct);
  Indexer.spin(forward,100,pct);
}

void scoreMiddleLow(){
  InR.spin(forward,-100,pct);
  InL.spin(forward,-100,pct);
  Conveyor.spin(forward,100,pct);
  Indexer.spin(forward,100,pct);
}

void stopConveyors(){
  InR.stop(brake);
  InL.stop(brake);
  Conveyor.stop(brake);
  Indexer.stop(brake);
}

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
  drive(50,50,1000);
  drive(0,0,0);
  wait(1000,msec);
  driveVolts(50,50,1000);
  driveBrake();
   wait(1000,msec);
   drive(50,-50, 1000);
   driveBrake();
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void usercontrol(void) {
  // User control code here, inside the loop
  void driveBrake();
  float ks=0.8;
  while (true) {
    int axis3=Controller1.Axis3.position();
    int axis1=Controller1.Axis1.position();
    drive(axis3+ks*axis1,axis3-ks*axis1,10);

if(Controller1.ButtonA.pressing()){
    load();
}
if(Controller1.ButtonB.pressing()){
  scoreMiddleHigh();
}
if(Controller1.ButtonX.pressing()){
  scoreMiddleLow();
}
  }

}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
