void TestMoveLauncher(void){
  int prevButtonPressed = buttonPressed; 
  ReadButtons(); 
  switch (buttonPressed){
    case 3: 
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

    case 4: 
    case 2:
    tslIncrement = millis() - incrementTime;
      if((buttonPressed != prevButtonPressed)||(tslIncrement > 250)){
        incrementTime = millis();
          if(buttonPressed == 2){
            desiredPosition = desiredPosition + 1;
          }
          else{
            desiredPosition = desiredPosition - 1;
          }
          Serial.print(F("Desired position is "));
          Serial.println(desiredPosition);
      }
      break;

    case 5: 
    startMotion = 1; 
    break; 
    
    case 0: 
    MoveLauncher(); 
    break; 
    
    default:
    //nothing
    break; 
  }
}