void PrintMenu(void) {
  // update this every time you add a new case
  // to the switch on userInput
  Serial.println(F("a = test IR LED"));
  Serial.println(F("b = test switches"));
  Serial.println(F("c = test buttons"));
  Serial.println(F("d = test motor"));
  Serial.println(F("e = test motor and sensor"));
  Serial.println(F("f = test motor and encoder"));
  Serial.println(F("g = test motor modification"));
  Serial.println(F("i = test Aim Fire"));
  Serial.println(F("j = test reloader"));
  Serial.println(F("h = test move launcher"));
  Serial.println(F("k = demo 1"));
  Serial.println(F("s = serial communication")); 
  Serial.println(F("t = targeting")); 
  Serial.println(F("v = Demo 4")); 
  Serial.println(F("z = print menu"));
  //Serial.println(F("done"))
}
