void MoveLauncher(void) {
  //depending on flag variables, motorOn and startMotion, calls functions to manage launcher motion and prepare the launcher for motion
  //DebugPrint("Calling MoveLauncher function; startMotion = ", startMotion);
  if (motorOn == 1) {
    Moving();
  } else {
    if (startMotion == 1) {
      PreparingToMove();
    } else {
      NotMoving();
    }
  }
}

void PreparingToMove(void) {
  //set desired position
  if ((userInput == 'k') || (userInput == 'v')) {
    leftSwitchState = digitalRead(leftSwitch);
    switch (headed) {
      case 0:
        leftSwitchState = digitalRead(leftSwitch);
        if (leftSwitchState == 1) {
          Serial.println(F("Already home!"));
          counts = 5;
          desiredPosition = 5;
          startMotion = 0;
          headed = 1;
        } 
        else {
          Serial.println(F("Headed home!"));
          desiredPosition = -50;
        }
        break;
      case 1:
        desiredServoAngle = writeToServo[target]; 
        launcherServo.write(desiredServoAngle); 
        Serial.print(F("Commanding launcher servo to ")); 
        Serial.print(desiredServoAngle); 
        Serial.print(F(" for target ")); 
        Serial.println(target); 
        desiredPosition = driveTo[target];
        break;
      case 2:
        desiredPosition = 100;
        break;
    }
  }

  //set motor Right
  if (desiredPosition > counts) {
    motorRight = 1;  //need to move right
  } else {
    motorRight = 0;  //need to move left
  }
  //turn motor on
  if (counts != desiredPosition) {
    TurnMotorOn();
    startMotion = 0;
  }
}

void Moving(void) {
  //count stripes
  CountStripes();
  //stop at target
  if (counts == desiredPosition) {
    TurnMotorOff(40);
    CountStripes();
    Serial.print(F("Launcher at stripe "));
    Serial.println(counts);
  }
  //read switches
  leftSwitchState = digitalRead(leftSwitch);
  rightSwitchState = digitalRead(rightSwitch);
  //stop at home moving left, left switch tripped
  if ((motorRight == 0) && (leftSwitchState == 1)) {
    TurnMotorOff(40);
    CountStripes();
    counts = 5;
    Serial.println(F("Launcher at home - counts set to 5"));
  }
  //stop at reloader, moving right
  if ((motorRight == 1) && (counts == 42)) {
    TurnMotorOff(40);
    CountStripes(); 
    //counts = 43;
    Serial.println(F("Launcher at reloader"));
  }
}