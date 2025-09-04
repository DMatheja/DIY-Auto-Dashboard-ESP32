void drawHeartbeat() {
  unsigned long now = millis();

  // Daten aktualisieren
  if (now - lastUpdate >= 33) {
    lastUpdate = now;

    // Werte verschieben
    for (int i = 0; i < areaWidth - 1; i++) {
      graphData[i] = graphData[i + 1];
    }

    // Neuen Wert anhängen
    int newY = 0;
    if (spikeIndex >= 0) {
      newY = spikeSequence[spikeIndex];
      spikeIndex++;
      if (spikeIndex >= sizeof(spikeSequence) / sizeof(spikeSequence[0])) {
        spikeIndex = -1;  // Ende der Sequenz
      }
    } else {
      newY = random(-1, 2);  // nur leichtes Flimmern
    }
    graphData[areaWidth - 1] = newY;

    // Bereich löschen
    tft.fillRect(startX + 1, startY + 1, areaWidth - 2, areaHeight - 2, TFT_BLACK);

    // Zeichnen der Linie
    for (int i = 0; i < areaWidth - 1; i++) {
      int x1 = startX + i;
      int y1 = startY + areaHeight / 2 - graphData[i];  // Umkehr für Bildschirm-Koordinaten
      int x2 = startX + i + 1;
      int y2 = startY + areaHeight / 2 - graphData[i + 1];
      tft.drawLine(x1, y1, x2, y2, TFT_RED);
    }
  }

  // Herzschlag alle 1000 ms
  if (now - lastBeat >= 1000 && spikeIndex == -1) {
    lastBeat = now;
    spikeIndex = 0;
  }
}

void drawKITT() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Hintergrund löschen
    tft.fillRect(startX + 1, startY + 1, areaWidth - 2, areaHeight - 2, TFT_BLACK);

    // Balkenbreite abhängig von Position zur Mitte
    int centerX = areaWidth / 2;
    int distance = abs(kittCenter - centerX);
    int kittWidth = map(distance, 0, centerX, maxWidth, minWidth);

    // Berechne linke Zeichenposition
    int drawX = kittCenter - (kittWidth / 2);

    // Zeichne Balken
    tft.fillRect(startX + drawX, kittY, kittWidth, kittHeight, TFT_RED);

    // Neue Begrenzungen basierend auf halber Breite
    int minCenter = (kittWidth / 2) + 1;
    int maxCenter = areaWidth - (kittWidth / 2) - 1;

    // Bewegung nur, wenn innerhalb erlaubtem Bereich
    kittCenter += kittDir;

    if (kittCenter <= minCenter || kittCenter >= maxCenter) {
      kittDir *= -1;
      kittCenter += kittDir;  // Direkt umkehren, um Flackern zu vermeiden
    }
  }
}

void systemDiagnose() {
  tft.fillRect(2, 25, 156, 70, TFT_BLACK);
  // Überschrift
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 3);
  tft.print("Position:  ");
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  //delay(300);

  tft.print("ERDE");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  // delay(500);
  tft.setCursor(5, 13);
  tft.println("Universum: C-137");
  tft.setCursor(5, 25);
  //delay(1500);
  tft.println("-----Systemdiagnose-----");

  tft.setCursor(5, 35);
  //delay(1500);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println("Waffensysteme: STAND-BY");

  tft.setCursor(5, 45);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  //delay(400);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_CYAN);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);  // Neon-Grün
  tft.println("Schilde:       ONLINE");

  tft.setCursor(5, 55);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  //delay(1000);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_RED);
  tft.println("Autopilot:     DEFEKT");

  tft.setCursor(5, 65);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  //delay(700);
  tft.print("Radar: STILL. ");
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.println(" ZU STILL?");
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_WHITE);
  // delay(1500);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);
  tft.setCursor(5, 75);
  int unfallWahrscheinlichkeit = random(0, 10);
  if (unfallWahrscheinlichkeit > 6) tft.setTextColor(TFT_RED, TFT_BLACK);
  else if (unfallWahrscheinlichkeit > 3) tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  else if (unfallWahrscheinlichkeit > 0) tft.setTextColor(TFT_WHITE, TFT_BLACK);
  else tft.setTextColor(TFT_GREEN, TFT_BLACK);

  tft.print("Explosionsgefahr: ");
  tft.print(unfallWahrscheinlichkeit);
  tft.println("%");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  //  delay(600);
  tft.setTextSize(4);  // Größere Schrift für Spannung
}

void menuSetup() {

  startTime = millis() - 15000;
  tft.fillRect(2, 25, 156, 70, TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 26);
  tft.println("---VERBINDUNGSAUFBAU--- ");


  // Position des Hakens an (10, 10)


  tft.drawRect(5, 54, 70, 32, TFT_WHITE);
  tft.setCursor(8, 60);



  if (incomingData.buttonA) {
    tft.drawRect(5, 54, 70, 32, TFT_WHITE);
    tft.setCursor(8, 60);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.print("RAKETE: ");
    tft.setTextSize(3);

    tft.print(incomingData.buttonA);
  } else tft.print("?");
  tft.setTextSize(1);


  tft.drawRect(84, 54, 70, 32, TFT_WHITE);
  tft.setCursor(87, 60);


  if (incomingData.buttonC) {
      tft.drawRect(84, 54, 70, 32, TFT_WHITE);
  tft.setCursor(87, 60);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.print("FLARES: ");
    tft.setTextSize(3);

    tft.print(incomingData.buttonC);
  } else tft.print("?");
  tft.setTextSize(1);
}



void drawNiceCheckmark(int x, int y) {
  tft.fillRect(x, y, 8, 11, TFT_BLACK);
  // Zeichne den Haken mit Linien (kleiner und detaillierter)
  tft.drawLine(x, y + 5, x + 2, y + 10, TFT_GREEN);  // Erste Linie des Haken
  tft.drawLine(x + 2, y + 10, x + 7, y, TFT_GREEN);  // Zweite Linie des Haken
}

void drawRedCross(int x, int y) {
  tft.fillRect(x, y,8, 11, TFT_BLACK);
  // Zeichne das rote Kreuz mit Linien
  tft.drawLine(x, y, x + 7, y + 10, TFT_RED);  // Erste diagonale Linie des Kreuzes
  tft.drawLine(x + 7, y, x, y + 10, TFT_RED);  // Zweite diagonale Linie des Kreuzes
}