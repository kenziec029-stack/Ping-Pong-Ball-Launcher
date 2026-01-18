void NotMoving (void) {
  leftSwitchState = digitalRead(leftSwitch); 
  rightSwitchState = digitalRead(rightSwitch);
  //at home
    if  (leftSwitchState == 1){
     AtHome();
    }
  //at reloader 
    else if (counts == 42) {
     AtReloader();
    }
    //at target 
    else if (desiredPosition == counts){
      AtTarget(); 
    }
}

void AtReloader (void) {
  switch (state) {
    case 1: 
    //dispense ball
    //command servo 
    reloaderServo.write(dispenseAngle); 
    Serial.println(F("Dispensing"));
    //change the state, update the time 
    state = 2; 
    stateChangeTime = millis();  
    break; 

    case 2: 
    //delay then stop dispensing
    tslStateChange = millis() - stateChangeTime; 
    if (tslStateChange > dispenseDuration){
      //command the servo 
      reloaderServo.write(holdAngle); 
      Serial.println(F("Holding")); 
      //change the state and update the time 
      state = 3; 
      stateChangeTime = millis(); 
    }
    break; 

    case 3: 
    //delay then set motion variables 
    tslStateChange = millis() - stateChangeTime; 
    if (tslStateChange > 800) {//adjust if needed
      //set motion variables 
      startMotion = 1; 
      headed = 1; 
      target = target + 1;
      Serial.println(F("Ball reloaded - setting motion variables")); 
      //change the state 
      state = 1; 
    }
    break;
  }
}

void AtHome(void){
  switch (state){
    case 1: 
    //turn the LED on 
    //PORTB |=_BV(PB5); 
    digitalWrite(LEDPin, HIGH); 
    Serial.println(F("Starting timer - LED on")); 
    //change the state and update the time
    state = 2; 
    stateChangeTime = millis(); 
    break;

    case 2: 
    //delay then turn the LED off
    tslStateChange = millis() - stateChangeTime; 
    if (tslStateChange > 900) {//adjust if needed
      //turn the LED off
      //PORTB &=~_BV(PB5); 
      digitalWrite(LEDPin, LOW); 
      Serial.println(F("Triggering timer - LED off")); 
      //change the state 
      state = 3; 
    }
    break; 

    case 3: 
    //set the motion variables 
    Serial.println(F("Setting motion variables")); 
    if (target < 5) {
      if((target == 0) && (userInput == 'v')){
        Serial.println(F("Calling ComputeStuff"));
        ComputeStuff();
      }
      startMotion = 1; 
      headed = 1; 
      //change state 
      state = 1;
    }
    else {
      target = 0; 
      state = 0; 
      Serial.println (F("All done")); 
      if (userInput == 'v'){
        Serial.println(F("done"));
      }
      userInput = 'x'; 
    }
    break; 
  }
}

void AtTarget (void){
  if (desiredPosition == counts){
  switch (state){
    case 1: 
    //command launcher servo to firing angle 
    //desiredServoAngle = writeToServo[target]; 
    //launcherServo.write(desiredServoAngle); 
    //Serial.print(F("Commanding launcher servo to ")); 
    //Serial.print(desiredServoAngle); 
    //Serial.print(F(" for target ")); 
    //Serial.println(target); 
    //change the state and update the time
    state = 2; 
    stateChangeTime = millis(); 
    break;

    case 2: 
    //delay then turn on solenoid
    tslStateChange = millis() - stateChangeTime; 
    if (tslStateChange > 800) {//adjust if needed
      //turn solenoid on 
      //PORTD |=_BV(PD6);
      digitalWrite(solenoidPowPin, HIGH); 
      Serial.println(F("Firing")); 
      //change the state and update time 
      state = 3; 
      stateChangeTime = millis(); 
    }
    break; 

    case 3: 
    //delay then turn off solenoid 
    tslStateChange = millis() - stateChangeTime; 
    if (tslStateChange > solenoidActivationTime) {
      //turn solenoid off 
      //PORTD &=~_BV(PD6);
      digitalWrite(solenoidPowPin, LOW); 
      Serial.println(F("Done firing")); 
    //change state 
    state = 4;
    stateChangeTime = millis(); 
    }
    break; 

    case 4: 
    //delay then command servo to reload angle 
    tslStateChange = millis() - stateChangeTime; 
    if (tslStateChange > 800) {//adjust if needed
      //command launcher servo 
      launcherServo.write(92); //60
      Serial.println(F("Commanding launcher servo to reload angle")); 
      //change state 
      state = 5; 
    }
    break; 

    case 5: 
    //set motion variables 
    startMotion = 1; 
    if (target < 5) {
      headed = 2; 
    }
    else {
      headed = 0;
    }
    Serial.println(F("Target actions complete - setting motion variables"));  
    //change the state 
    state = 1;
    break; 
  }
}
}