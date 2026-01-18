/****************************************************************
Kenzie Coleman
u1490880
ME EN 1010 Lab Section 006
HW11a
Due Date: April 1
*******************************************************************/

/****************************
** #defines and #includes **
****************************/
// You will not typically need anything here for HW assignments.

/***********************
** Global Variables ***
***********************/
// For HW assignments, you should only use global variables if instructed to do so.
int writeToServo[6];
/****************************
** User-Defined Functions **
****************************/
// Write your user-defined functions here.
double Deg2Rad(float angleDeg) {
  float angleRad;
  angleRad = (angleDeg * M_PI) / 180.0;
  return angleRad;
}

double Quadratic(float a, float b, float c, int plusOrMinus) {
  float root;
  root = (((-b) + plusOrMinus * sqrt(b * b - 4 * a * c)) / (2 * a));
  return root;
}

double LandingDistance(float d[], float kappa, float lambda, float thetaL) {
  float xLand;
  float tLand;
  float v0 = kappa + (lambda*thetaL);
  float thetaLRad = Deg2Rad(thetaL); 
  float x0 = d[1] * cos(thetaLRad);
  float y0 = d[0] + d[1] * sin(thetaLRad); 
  float v0x = v0 * cos(thetaLRad);
  float v0y = v0 * sin(thetaLRad);
  tLand = Quadratic(-0.5 * 9.81, v0y, y0, -1);
  xLand = x0 + v0x * tLand;
  return xLand;
}
// Range Angle will return the range angle, which is the launch angle that produces the maximum horizontal distance. It also will calculate the maximum landing distance
float RangeAngle(float d[], float kappa, float lambda) {
  float launchAngle = 0;
  float xLand = LandingDistance(d, kappa, lambda, launchAngle);
  float rangeAngle = launchAngle;
  float range = xLand;

  while (launchAngle <= 90) {
    launchAngle = launchAngle + 0.05;
    xLand = LandingDistance(d, kappa, lambda, launchAngle);

    if (xLand > range) {
      range = xLand; 
      rangeAngle = launchAngle;
    }
  }
  //Serial.print ("The range is ");
  //Serial.print (range, 4);
  //Serial.print (" at an angle of ");
  //Serial.println (rangeAngle);
  return rangeAngle;
}

// Launch Angle will return the launch angle required to hit a target at a specific distance
float LaunchAngle(float d[], float kappa, float lambda, float xTarget) {
  float thetaL = RangeAngle(d, kappa, lambda);
  float xLand = LandingDistance(d, kappa, lambda, thetaL);

  while (xLand > xTarget) {
    thetaL = thetaL + 0.05;
    xLand = LandingDistance(d, kappa, lambda, thetaL);
  }
  //Serial.print ("To hit a target at ");
  //Serial.print (xLand, 4);
  //Serial.print (" m, use a launch angle of ");
  //Serial.println (thetaL);
  return thetaL;
}

double Rad2Deg(float betaRad) {
  float betaDeg;
  betaDeg = (betaRad * 180.0) / M_PI;
  return betaDeg;
}

double ThetaServo(float H[], float thetaL, float alpha, float beta, float thetaL0) {
  float thetaLRad = Deg2Rad(thetaL);
  float alphaRad = Deg2Rad(alpha);
  float thetaL0Rad = Deg2Rad(thetaL0);
  float K1 = H[0] / H[1];
  float K2 = H[0] / H[3];
  float K3 = (H[0] * H[0] + H[1] * H[1] - H[2] * H[2] + H[3] * H[3]) / (2 * H[1] * H[3]);
  float theta2Rad = thetaLRad + thetaL0Rad;
  float A = cos(theta2Rad) - K1 - K2 * cos(theta2Rad) + K3;
  float B = -2 * sin(theta2Rad);
  float C = K1 - (K2 + 1) * cos(theta2Rad) + K3;
  float theta4Rad = 2 * atan(Quadratic(A, B, C, -1));
  float thetaSRad = (theta4Rad + alphaRad) / (1 - beta);
  float thetaSDeg = Rad2Deg(thetaSRad);
  return thetaSDeg;
}

void TargetServoAngles(float d[], float kappa, float lambda, float H[], float alpha, float beta, float thetaL0, float xTargetVec[]) {
  float launchVec[6];
  float servoVec[6];
  for (int i = 0; i <= 5; i++) {
    Serial.print("Computing target "); 
    Serial.println((i-1) + 1); 
    launchVec[i] = LaunchAngle(d, kappa, lambda, xTargetVec[i]); 
    servoVec[i] = ThetaServo(H, launchVec[i], alpha, beta, thetaL0); 
    int roundedServo = int(round(servoVec[i])); 
    writeToServo[i] = roundedServo; 
    Serial.print("xTarget [m] = "); 
    Serial.print(xTargetVec[i]); 
    Serial.print(" --> thetaL [deg] = "); 
    Serial.print(launchVec[i]); 
    Serial.print(" --> thetaS [deg] = "); 
    Serial.print(servoVec[i]); 
    Serial.print(" --> Rounded thetaS [deg] = "); 
    Serial.println(writeToServo[i]); 
  }
}
/********************
** Setup Function **
********************/
void setup(void) {
  // PUT YOUR SETUP CODE HERE, TO RUN ONCE:
  // *** Initialize Serial Communication ***
  Serial.begin(9600);
  // *** Your HW code goes here ***
  float d[2] = {0.0876, 0.1190};
  float kappa = 2.90; 
  float lambda = -0.001; 
  float xTarget = 1.2;
  float rangeAngle = RangeAngle(d, kappa, lambda);
  float range = LandingDistance(d, kappa, lambda, rangeAngle);
  //Serial.print ("The range is ");
  //Serial.print (range, 4);
  //Serial.print (" at an angle of ");
  //Serial.println (rangeAngle);
  float alpha = 15.12;
  float thetaL0 = 28.03;
  float beta = 0.0001;
  float H[4] = {0.0866, 0.0750, 0.1060, 0.0250};
  float xTargetVec[] = {0.5, 0.6, 0.7, 0.8, 0.9, 1.0};
  float thetaL = LaunchAngle(d, kappa, lambda, xTarget);
  double thetaSDeg = ThetaServo(H, thetaL, alpha, beta, thetaL0);

  if (xTarget <= range) {
    Serial.print("The target can be hit at ");
    Serial.println(xTarget);
  } else {
    Serial.print("The target can not be hit at ");
    Serial.println(xTarget);
  }

  Serial.print("For thetaL = ");
  Serial.print(thetaL);
  Serial.print(" deg, use thetaS = ");
  Serial.print(thetaSDeg);
  Serial.println(" deg.");

  Serial.print("To hit a target at ");
  Serial.print(xTarget);
  Serial.print(" m, use a launch angle of ");
  Serial.print(thetaL);
  Serial.println(" degrees.");

  TargetServoAngles(d, kappa, lambda, H, alpha, beta, thetaL0, xTargetVec);
  for (int i = 0; i <= 5; i++){
    Serial.print("To hit a target at "); 
    Serial.print(xTargetVec[i]); 
    Serial.print(" m, command the servo to "); 
    Serial.print(writeToServo[i]); 
    Serial.println(" deg.");
  }
}  //end setup() function

/*******************
** Loop Function **
*******************/
void loop(void) {
}
// PUT YOUR MAIN CODE HERE, TO RUN REPEATEDLY
// For HW assignments, you probably won't put any code here.
// end loop() function
