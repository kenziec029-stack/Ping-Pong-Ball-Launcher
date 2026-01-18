void TestMotor(void) {
  int prevButtonPressed = buttonPressed;

  ReadButtons();
  switch (buttonPressed) {
    case 3:  //Up
    case 1:
    tslIncrement = millis() - incrementTime;
      if((buttonPressed != prevButtonPressed)||(tslIncrement > 250)){
        incrementTime = millis();
          if(buttonPressed == 3){
            counts = counts + 1;
          }
          else{
            counts = counts - 1;
          }
          Serial.print(F("Counts equals "));
          Serial.println(counts);
      }
      break;

    case 4:  //Left
      motorRight = 0;
      TurnMotorOn();
      break;

    case 2:  //Right
      motorRight = 1;
      TurnMotorOn();
      break;

    case 5:  //Select
    if(counts != 24){
      counts = 24;
      Serial.print(F("Counts equals "));
      Serial.println(counts);
    }
             //Doing nothing
      break;

    case 0:  //None
      TurnMotorOff(40);
      //Come back and change to be faster?
      if(userInput == 'g'){
      CountStripes();
    }
      break;

    default:
      break;
  }

  if (motorOn == 1) {
    switch (userInput) {
      case 'd':
        PrintLeftRight();
        break;

      case 'e':
        PrintSensorValue();
        break;

      case 'f':
        PrintBlackWhite();
        break;

      case 'g':
        CountStripes();
        //nothing yet
        break;
    }
  }
}

void PrintLeftRight(void) {
  tslPrint = millis() - printTime;
  if (tslPrint > printInterval) {
    printTime = millis();
    Serial.print(F("Launcher is moving "));
    if (motorRight == 1) {
      Serial.println(F("right."));
    } else {
      Serial.println(F("left."));
    }
  }
}

void PrintSensorValue(void) {
  irSensorValue = analogRead(pinIR);
  tslPrint = millis() - printTime;
  if (tslPrint > 50) {
    printTime = millis();
    Serial.print(F("The IR Sensor Value is "));
    Serial.println(irSensorValue);
  }
}

void PrintBlackWhite(void) {
  bool prevBlack = black;
  black = GetEncoderBoolean();
  if (black != prevBlack) {
    if (black == 0) {
      Serial.println(F("Over white."));
    } else {
      Serial.println(F("Over black."));
    }
  }
}