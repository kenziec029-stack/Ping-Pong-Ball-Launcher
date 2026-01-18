void TestSwitches(void) {
  // write code here to test the switches
//Keep track of previous switch states for comparison
int prevLeftSwitchState = leftSwitchState;
int prevRightSwitchState = rightSwitchState;
int tempLeftSwitchState = 0; 
int tempRightSwitchState = 0;

//update the switch state variables
tempLeftSwitchState = digitalRead (leftSwitch);
tempRightSwitchState = digitalRead (rightSwitch);

//left switch state debounce code 
  if (tempLeftSwitchState != prevLeftSwitchState) {
    tslLeftSwitchChange = millis () - leftSwitchChangeTime; 
      if (tslLeftSwitchChange > switchDebounceInterval) { 
        leftSwitchChangeTime = millis (); 
        leftSwitchState = tempLeftSwitchState; 
      }
  }

//right switch state debounce code 
if (tempRightSwitchState != prevRightSwitchState) {
    tslRightSwitchChange = millis () - rightSwitchChangeTime; 
      if (tslRightSwitchChange > switchDebounceInterval) { 
        rightSwitchChangeTime = millis (); 
        rightSwitchState = tempRightSwitchState; 
      }
  }

//if appropriate, print a new message
tslPrint = millis() - printTime; 
  if ((prevLeftSwitchState != leftSwitchState) || (prevRightSwitchState != rightSwitchState) || (tslPrint > printInterval)) {
    printTime = millis (); 
    Serial.print(F("The left switch state is "));
    Serial.print(leftSwitchState);
    Serial.print(F(". The right switch state is "));
    Serial.println(rightSwitchState); 
  }
}
