/****************************
 ** User-Defined Functions **
 ****************************/
// create custom headers as necessary to clearly organize your function
void ReadButtons(void) {
  //keep track of the previous button number 
  int prevButtonNumber = buttonNumber; 

  //read the button value 
  int buttonValue = analogRead (buttonPin);

  //determine the button number that corresponds to the button value 
  if (buttonValue < 5) { 
    buttonNumber = 1; 
  }
    else if ((buttonValue > 115) && (buttonValue < 175)){ 
    buttonNumber = 2; 
  }
   else if ((buttonValue > 305) && (buttonValue < 365)){ 
    buttonNumber = 3; 
  }
  else if ((buttonValue > 480) && (buttonValue < 540)){ 
    buttonNumber = 4; 
  }
  else if ((buttonValue > 715) && (buttonValue < 775)){ 
    buttonNumber = 5; 
  }
  else if (buttonValue > 1015){ 
    buttonNumber = 0; 
  }
  else {
    buttonNumber = -1;
  }
  //determine if the button number is an acutal button pressed or a bounce
  if (buttonNumber == prevButtonNumber) { 
    cibn = cibn + 1; 
      if (cibn > 100) { 
        buttonPressed = buttonNumber; 
      }
  }
  else { //button number has a new value 
    cibn = 0;
  }    
}

void TurnMotorOn(void) {
  if  (motorOn == 0){
    digitalWrite(motorPinDirec, motorRight);
    analogWrite(motorPinPow, motorPower);
    motorOn = 1;
  }
}

void TurnMotorOff(int reverseTime) {
  //if the motor is on this turns the motor off, turns the motor on in the opposite direction, turns the motor off again, and sets motor on flag to 0
  if  (motorOn == 1){
    analogWrite(motorPinPow, 0);
    delay(1);
    digitalWrite(motorPinDirec,!motorRight);
    analogWrite(motorPinPow, motorPower);
    delay(reverseTime);
    analogWrite(motorPinPow, 0);
    motorOn = 0;

  }

}

bool GetEncoderBoolean (void) {
  irSensorValue = analogRead (pinIR); 
  if ((black == 1) && (irSensorValue < 38)) {
    return 0; 
  }
  else if ((black == 0) && (irSensorValue > 430)) {
    return 1; 
  }
  return black; 
}

void CountStripes(void) {
bool prevBlack = black;
black = GetEncoderBoolean();
tslStripeChange = millis() - stripeChangeTime;
  if(black != prevBlack){
    stripeChangeTime = millis();
      if(motorRight){
        counts = counts + 1;
      }
      else {
        counts = counts - 1;
      }
  Serial.print(F("The time since last Stripe Change is "));
  Serial.print(tslStripeChange);
  Serial.print(F(" and the count is "));
  Serial.println(counts);
  }
}