// --- Spannung lesen ---
float readVoltage() {
  int adcValue = analogRead(pinVoltage);
  float voltageOut = (adcValue / 4095.0) * 3.3;
  return voltageOut * multiplier;
}


void updateAutopilotAnim() {
  static unsigned long lastUpdate = 0; 
  static int currentIndex = 0;         

  if (millis() - lastUpdate > 2000) {
    lastUpdate = millis();

    // Berechnung:
    // Start X = 2
    // Text "AUTOPILOT:" = 10 Zeichen * 12px = 120px
    // Neuer Startpunkt = 122
    
    int xPos = 122;
    int yPos = 58;
    int w = 38; // 3 Zeichen * 12px = 36 (sicherheitshalber 38 zum Löschen)
    int h = 16; 

    // Löschen
    tft.fillRect(xPos, yPos, w, h, TFT_BLACK);

    // Schreiben
    tft.setTextSize(2);
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.setCursor(xPos, yPos);
    tft.print(pilotCodes[currentIndex]);

    // Index weiterdrehen
    currentIndex++;
    if (currentIndex >= pilotCodeCount) {
      currentIndex = 0;
    }
    
    tft.setTextSize(1); // Reset
  }
}
