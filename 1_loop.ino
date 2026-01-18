/*******************
 ** Loop Function **
 *******************/
void loop(void) {
  //PUT YOUR MAIN CODE HERE, TO RUN REPEATEDLY

  if (Serial.available() > 0) {
    userInput = Serial.read();
    Serial.print(F("User entered "));
    Serial.println(userInput);
    newUserInput = 1;
  }

  switch (userInput) {

    // TEMPLATE
    //    case 'x':
    //      // do something once
    //      if (newUserInput == 1) {
    //        // *** REPLACE THIS COMMENT WITH "ONCE" CODE ***
    //        newUserInput = 0;  // DO NOT DELETE!!
    //      }
    //      // do something over and over
    //      // *** REPLACE THIS COMMENT WITH "OVER AND OVER" CODE ***
    //      break;

    case 'a':
      // print instructions once
      if (newUserInput == 1) {
        Serial.println(F("Test a: Check that IR LED is blinking"));
        newUserInput = 0;  // DO NOT DELETE!!
      }
      // call testing function over and over
      TestIRLED();
      break;

    case 'b':
      // print instructions once
      if (newUserInput == 1) {
        Serial.println(F("Test b: Press the switches to test"));
        newUserInput = 0;  // DO NOT DELETE!!
      }
      // call testing function over and over
      TestSwitches();
      break;

    case 'c':
      // print instructions once
      if (newUserInput == 1) {
        Serial.println(F("Test c: Press the buttons to test"));
        newUserInput = 0;  // DO NOT DELETE!!
      }
      // call testing function over and over
      TestButtons();
      break;

    case 'd':
       if (newUserInput == 1) {
          Serial.println(F("Press the Left and Right Buttons to test the Motor."));
          newUserInput = 0;  // DO NOT DELETE!!
        }
        TestMotor();
        break;

    case 'e':
       if (newUserInput == 1) {
          Serial.println(F("Press the Left and Right Buttons to test the Motor and Sensor."));
          newUserInput = 0;  // DO NOT DELETE!!
        }
        TestMotor();
        break;    

    case 'f':
       if (newUserInput == 1) {
          Serial.println(F("Press the Left and Right Buttons to test the Motor and Encoder."));
          newUserInput = 0;  // DO NOT DELETE!!
        }
        TestMotor();
        break; 

    case 'g':
       if (newUserInput == 1) {
          Serial.println(F("Press the Left and Right Buttons to count stripes."));
          Serial.println(F("Press the Up and Down Buttons to increment counts."));
          Serial.println(F("Press the Select Button to set counts to 24."));
          newUserInput = 0;  // DO NOT DELETE!!
        }
        TestMotor();
        break; 

    case 'h':
       if (newUserInput == 1) {
        startMotion = 0; 
          Serial.println(F("Press the Left and Right Buttons to increment desired position."));
          Serial.println(F("Press the Up and Down Buttons to increment counts."));
          Serial.println(F("Press the Select Button to send the launcher to the desired postion."));
          newUserInput = 0;  // DO NOT DELETE!!
        }
        TestMoveLauncher();
        break; 

    case 'i':
       if (newUserInput == 1) {
          Serial.println(F("Press the Left and Right and Up and Down Buttons to increment desiredServoAngle."));
          Serial.println(F("Press the Select Button to command the servo and fire the solenoid."));
          newUserInput = 0;  // DO NOT DELETE!!
        }
        TestAimFire();
        break; 

    case 'j':
    if (newUserInput == 1) {
     Serial.println(F("Press SELECT to reload a ball."));
     newUserInput = 0;  // DO NOT DELETE!!
    }
    TestReloader();
    break;

    case 'k':
       if (newUserInput == 1) { 
          Serial.println(F("Press the Left and Right Buttons to increment headed."));
          Serial.println(F("Press the Up and Down Buttons to increment target."));
          Serial.println(F("Press the Select Button to start demo 1."));
          startMotion = 0;
          newUserInput = 0;  // DO NOT DELETE!!
        }
        Demo1();
        break; 

    case 's':
      // get data from MATLAB
      Serial.println(F("Getting data from MATLAB"));
      GetDataFromMATLAB();
      userInput = 'x';
      Serial.println(F("Done")); 
      break;

    case 't':
      GetDataFromMATLAB();
      ComputeStuff();
      userInput = 'x';
      Serial.println(F("Done"));
      break;

    case 'v':
       if (newUserInput == 1) { 
          Serial.println(F("Running Dem 4/competition code"));
          newUserInput = 0;  // DO NOT DELETE!!
          GetDataFromMATLAB();
          startMotion = 1;
          state = 1;
        }
        //do someting over and over
        Demo1();
        break; 

    case 'z':
      // print menu once
      if (newUserInput == 1) {
        PrintMenu();
        newUserInput = 0;  // DO NOT DELETE!!
      }
      // no need to do anything over and over
      break;

    default:
      // print message once
      if (newUserInput == 1) {
        Serial.println(F("Waiting for a valid user input."));
        Serial.println(F("Enter z to print menu"));
        newUserInput = 0; // DO NOT DELETE
        TurnMotorOff(40); 
        Serial.println(F("Aborting!"));
        startMotion = 0; 
        headed = 0; 
        target = 0; 
        state = 0; 
        //PORTD &=~_BV(PD6);
        digitalWrite(solenoidPowPin, LOW); 
      }
      // no need to do anything over and over
      break;
  }

} // end loop() function
