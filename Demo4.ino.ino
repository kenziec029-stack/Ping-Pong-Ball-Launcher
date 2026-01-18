/****************************************************************
  Author Names: Emma Weber & Kenzie Coleman
Lab section: 006
Team number: 6.08
Date:  02/14/25
  Sketch Description: this sketch will test all of the hardware required for our robot to launch ping pong balls

  Button Usage: Up/Down   S3/S1
              Left/Right S4/S2
              Select     S5

  Pin Usage:    Pin type/number     Hardware
              Pin 13 digital        IRLED
              Pin 11 digital        Left Contact Switch
              Pin 12 digital        Right Contact Switch
              Pin A7 analog         Buttons 
              Pin 4 digital         Motor Direction
              Pin 5 digital         Motor Power
              Pin A5 analog         IR Sensor
              Pin 9 digital         Laucher Servo
              Pin 6 digital         Solenoid Screw Terminal 
              Pin 10 digital        Reloader Servo  

*******************************************************************/
/****************************
 ** #defines and #includes **
 ****************************/
/***********************
 ** Global Variables ***
 ***********************/
                                                                     // *** Declare & Initialize Pins ***
//LED Pins
const int LEDPin = 13;

//Switch Pins
const int leftSwitch = 11; 
const int rightSwitch = 12; 

//button pins
const int buttonPin = A7; 

//debug blink pin
const int debugLedPin = 13;   //onboard LED

//Motor pins
const int motorPinDirec = 4;
const int motorPinPow = 5;

//IR sensor pin 
const int pinIR = A5;

//Launcher Servo
const int launcherServoPin = 9;
const int solenoidPowPin = 6;

//reloader pin
const int reloaderServoPin = 10;  // Reloader servo connected to digital pin 10


                                                                   // *** Create Servo Objects ***
#include <Servo.h>
//Laucher Servo
Servo launcherServo;

//reloader servo
Servo reloaderServo;        // Servo object

                                                            // *** Declare & Initialize Program Variables ***
char userInput = 'z';
bool newUserInput = 1; // 1 means user entered a letter this time through loop function
                       // 0 means user did not enter a letter this time through loop function

//LED variables
int ledOnDuration = 1000;//led is on DO NOT ALTER THIS
int ledOffDuration = 2000;// led is off DO NOT ALTER THIS
unsigned long blinkTime = 0;// time the led last turned on or off returned by millis function
unsigned long tslBlink = 0;// time since last led turned on or off
bool ledOn = 0;//flag variable on or off use 0 and 1

//Switch Variables
int leftSwitchState = 0; //stores state 0 or 1
int rightSwitchState = 0; //stores state 0 or 1
unsigned long printTime = 0; //time since switch states were last printed
unsigned long tslPrint = 0; //length of time elapsed since last message print
int printInterval = 250; //desired length of time between printed messages

//debouncing switch variables 
unsigned long leftSwitchChangeTime = 0; //time that left switch last changed states
unsigned long rightSwitchChangeTime = 0; //time that right switch last changed states
unsigned long tslLeftSwitchChange = 0; //length of time since last switch changed state
unsigned long tslRightSwitchChange = 0; //length of time since last switch changed state
int switchDebounceInterval = 20; //time to wait for the switches to stop bouncing

//button variables
int buttonNumber = 0; //stores the number of the button that corresponds to the 0-1023 value
unsigned long cibn = 0; //stands for consecutive identical button numbers. keeps track of how many times in a row the button number is the same
int buttonPressed = 0; //stores the number of the button that has actually been pressed

//debug variable
unsigned long debugPrintTime = 0;
unsigned long tslDebugPrint = 0;  // time since last debug print
int debugPrintInterval = 200;     // you can choose this time

//debug blink variables
unsigned long debugBlinkTime = 0;
unsigned long tslDebugBlink = 0;  // time since last debug blink
int debugLedHiLo = 0;

//IR sensor variables
int irSensorValue = 0;
bool black = 1; // 1 means over black and 0 means over white

//Motor variables
unsigned long incrementTime = 0;//variables will be used to control the speed at which a variables value is incremented by a button press
unsigned long tslIncrement = 0;
bool startMotion = 0; //when true, this flag variable indicates that the launcher should start moving somewhere when the motor is turned on and the launcher starts moving, start motion should be set to false
int desiredPosition = 24; 
bool motorOn = 0;
bool motorRight = 0;
const int motorPower = 255; //DO NOT ALTER THIS

//Count Stripes
unsigned long stripeChangeTime = 0;// variable used to keep track of the time at which the IR reflectance sensor moves from a black stripe to a white stripe or vise versa
unsigned long tslStripeChange = 0;// variable used to store the time that has elapsed since the IR reflectance sensor moves from a black stripe to a white stripe or vise versa
int counts = 24; // counter variable used to store the stripe number

//Aim Fire
int desiredServoAngle = 90;
int servoAngleIncrement = 5;
int state = 0;  //Variable used to control what action is taken
unsigned long stateChangeTime = 0; //Variable used to keep track of the time that state changed value
unsigned long tslStateChange = 0; //Variable used to store the time that has elapsed since state changed value
int solenoidActivationTime = 31;

//reloader variables
int holdAngle = 40;         // Adjust as needed
int dispenseAngle = 0;      // Adjust as needed
int dispenseDuration = 200; // Adjust timing as needed

//Motion control (Demo 3)
int target = 0; // keep track of which target you are on, 6 total targets 0-5
int headed = 0; //specifies where launcher needs to go next 0 = home stripe 5, 1 = target, 2 = reloader strip 43
int driveTo[6] = {19, 35, 33, 31, 32, 34}; //stripe locations for demo 3
float xTargetVec[6] = {0.5, 0.6, 0.7, 0.8, 0.9, 1}; 

//at target variables 
int writeToServo[6] = {140, 110, 130, 90, 120, 80}; //servo angles that will produce launch angles to hit the demo1 targets 
float alpha = 26.93; 
float beta = 0.0368; 
float thetaL0 = 28.30; 
float kappa = 3.12; 
float lambda = -0.0047; 

/********************
 ** Setup Function **
 ********************/
void setup(void) {
  // PUT YOUR SETUP CODE HERE, TO RUN ONCE:
  // *** Initialize Serial Communication ***
  digitalWrite(solenoidPowPin, LOW);  // Ensure solenoid is off at startup
  //PORTD &=_BV(PD6); 
  Serial.begin(9600);
  Serial.println("");
  Serial.println(F("TestHardwareSketch menu"));
  // Because userInput was initialized to 'z' and
  // newUserInput was initialized to 1, the menu
  // will print when you upload the sketch - 
  // see case 'z' in loop()

  // *** Configure Digital Pins & Attach Servos ***
pinMode(LEDPin, OUTPUT);
pinMode(leftSwitch, INPUT_PULLUP);
pinMode(rightSwitch, INPUT_PULLUP);
pinMode(motorPinDirec,OUTPUT);
pinMode(motorPinPow,OUTPUT);
pinMode(launcherServoPin,OUTPUT);
pinMode(solenoidPowPin, OUTPUT);
reloaderServo.attach(reloaderServoPin);
launcherServo.attach(launcherServoPin);
  // *** Take Initial Readings ***
black = GetEncoderBoolean(); 

  // *** Move Hardware to Desired Initial Positions ***
reloaderServo.write(holdAngle); 
}// end setup() function
