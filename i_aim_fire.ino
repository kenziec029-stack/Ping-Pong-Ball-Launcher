void TestAimFire(void) {
  //Uses UP/DOWN to increment/decrement desiredServoAngle variable by 5 degrees
  //Uses LEFT/RIGHT to decrement/increment desiredServoAngle variable by 1 degree
  int prevButtonPressed = buttonPressed;
  ReadButtons();
  switch (buttonPressed) {
    case 3:  // UP
    case 1:  // DOWN
    case 4:  // LEFT
    case 2:  // RIGHT
      // Nested switch statement for button-specific increments
      switch (buttonPressed) {
        case 3:
          servoAngleIncrement = 5;
          break;  // UP
        case 1:
          servoAngleIncrement = -5;
          break;  // DOWN
        case 4:
          servoAngleIncrement = -1;
          break;  // LEFT
        case 2:
          servoAngleIncrement = 1;
          break;  // RIGHT
      }
      tslIncrement = millis() - incrementTime;
      if ((prevButtonPressed != buttonPressed) || (tslIncrement > 250)) {
        incrementTime = millis();
        desiredServoAngle = desiredServoAngle + servoAngleIncrement;
        desiredServoAngle = constrain(desiredServoAngle, 0, 180);
        Serial.print(F("The desired servo angle is "));
        Serial.println(desiredServoAngle);
      }
      break;

    case 5:
      if (buttonPressed != prevButtonPressed) {
        if (state > 0) {
          Serial.println(F("Previous aim/fire sequence still in progress."));
        } 
        else {
          state = 1;
          stateChangeTime = millis();
        }
      }
      break;

    case 0:  //nothing
      break;

    default:  //nothing
      break;
  }

  // Handle servo and solenoid actions based on state
  switch (state) {
    case 1:  // Delay, then command the servo
      tslStateChange = millis() - stateChangeTime;
      if (tslStateChange > 700) {
        launcherServo.write(desiredServoAngle);  // Command servo
        Serial.print(F("Launcher servo commanded to "));
        Serial.println(desiredServoAngle);
        state = 2;  // Reset state
        stateChangeTime = millis();
      }
      break;

    case 2:  // Delay, then turn the solenoid on
      tslStateChange = millis() - stateChangeTime;
      if (tslStateChange > 700) {
        // turn the solenoid on
        //PORTD |=_BV(PD6);
        digitalWrite(solenoidPowPin, HIGH);  // Activate solenoid
        Serial.println(F("Firing!"));
        // Move to next state: Turn solenoid off
        state = 3;
        stateChangeTime = millis();
      }
      break;

    case 3:  // Delay, then turn the solenoid off
    tslStateChange = millis() - stateChangeTime; 
      if (tslStateChange > solenoidActivationTime) {
        //PORTD &=~_BV(PD6);
        digitalWrite(solenoidPowPin, LOW);  // Deactivate solenoid
        Serial.println(F("Done firing"));
        // Reset state machine
        state = 0;
      }
      break;
  }
}