void GetDataFromMATLAB(void) {
  Serial.println(F("Ready for data")); 
  for (int target = 0; target <= 5; ++target){
  String dataString1 = Serial.readStringUntil('\n');
  String dataString2 = Serial.readStringUntil('\n');
  int stripeNum = dataString1.toInt();
  driveTo[target] = stripeNum;  
  float xTargetm = dataString2.toFloat();
  xTargetVec[target] = xTargetm; 
  Serial.print(F("For target "));
  Serial.print(target);
  Serial.print(F(", drive to stripe "));
  Serial.print(driveTo[target]);
  Serial.print(F(" and aim for "));
  Serial.print(xTargetVec[target], 3); 
  Serial.println(F(" m.")); 
  }
  target = 0; 
}