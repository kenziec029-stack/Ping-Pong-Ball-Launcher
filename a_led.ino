void TestIRLED(void) {
  // write code here to blink the LED
tslBlink = millis() - blinkTime;
  if (ledOn == 0){
    if (tslBlink > ledOffDuration){
    //PORTB |=_BV(PB5);
    digitalWrite(LEDPin, HIGH);
    ledOn = 1;
    blinkTime = millis();
    Serial.println(F("LED is on "));}
  }
  else{// ledOn == 1
    if (tslBlink > ledOnDuration){
      //PORTB &=~_BV(PB5); 
      digitalWrite(LEDPin, LOW);
      ledOn = 0;
      blinkTime = millis();
      Serial.println(F("LED is off"));}
  }
}
