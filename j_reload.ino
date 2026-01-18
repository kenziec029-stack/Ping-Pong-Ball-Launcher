void TestReloader() {
  // moves the reloader link rod to the dispense angle and then back to the hold angle when the select button is pressed
    int prevButtonPressed = buttonPressed;
    ReadButtons();

    switch (buttonPressed) {
        case 5: // SELECT button pressed
            if (buttonPressed != prevButtonPressed) {
                if (state > 0) {
                    Serial.println(F("Previous reload event still in progress."));
                } 
                else {
                    state = 1;
                }
            }
            break;
    }

    switch (state) {
        case 1:  // Move servo to dispense position
            reloaderServo.write(dispenseAngle);
            Serial.println(F("Dispensing"));
            state = 2;
            stateChangeTime = millis();
            break;

        case 2:  // Wait, then move servo back to hold position
            tslStateChange = millis() - stateChangeTime;
            if (tslStateChange > dispenseDuration) {
                reloaderServo.write(holdAngle);
                Serial.println(F("Holding"));
                state = 0;
            }
            break;
    }
}


