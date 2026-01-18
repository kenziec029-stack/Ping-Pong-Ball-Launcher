void TestButtons(void){
  // write code here to test the buttons
//keep track of the previously pressed button 
int prevButtonPressed = buttonPressed; 

//check what button is currently pressed 
ReadButtons(); 

//if appropriate, print a new message 
tslPrint = millis() - printTime; 
if ((tslPrint > printInterval) || (buttonPressed != prevButtonPressed)) { 
 printTime = millis();
  switch (buttonPressed) { 
    case 3: 
    Serial.println(F("UP button pressed")); 
    break; 

    case 1: 
    Serial.println(F("DOWN button pressed")); 
    break; 

    case 4: 
    Serial.println(F("LEFT button pressed")); 
    break; 

    case 2: 
    Serial.println(F("RIGHT button pressed")); 
    break; 

    case 5: 
    Serial.println(F("SELECT button pressed")); 
    break; 

    case 0: 
    Serial.println(F("NO button pressed")); 
    break; 

    default: 
    Serial.println(F("Something went wrong."));
    break;
  }
}
}
