// --- Puffer für den kleinen Graphen (unten) ---
void shiftAndAddPoint(uint8_t newY) {
  for (int i = 0; i < maxPoints - 1; i++) {
    pointBuffer[i] = pointBuffer[i + 1];
  }
  pointBuffer[maxPoints - 1] = newY;
}

// --- Zeichne kleinen Spannungspunktverlauf (unten) ---
void drawVoltageGraph() {
  tft.fillRect(graphX, graphY, graphW, graphH, TFT_BLACK);  // Bereich löschen
  tft.drawRect(graphX, graphY, graphW, graphH, TFT_WHITE);  // Rahmen zeichnen

  for (int i = 0; i < maxPoints; i++) {
    int px = graphX + 2 + i;
    int py = graphY + 2 + pointBuffer[i];
    if (py >= graphY + 2 && py < graphY + graphH - 2) {
      tft.drawPixel(px, py, TFT_GREEN);
    }
    int yScreen = graphY + 2 + 7;  // = 90 + 2 + 7 = 99
    tft.drawFastHLine(graphX + 2, yScreen, graphW - 4, TFT_DARKGREY);
  }
}

// ============================================================
// NEU: Großer Graph für den Boot-Vorgang
// ============================================================

const int bigGraphX = 2;
const int bigGraphY = 25; // Dort wo vorher "Systemdiagnose" stand
const int bigGraphW = 156;
const int bigGraphH = 60; // Höhe bis fast zum kleinen Graphen
const int bigMaxPoints = bigGraphW - 4;
uint8_t bigPointBuffer[bigMaxPoints];

// Muss im Setup einmal aufgerufen werden, um Buffer zu nullen (optional, da global 0)
void initBigGraph() {
    for(int i=0; i<bigMaxPoints; i++) bigPointBuffer[i] = bigGraphH - 4; // Start unten
}

void shiftAndAddBigPoint(float voltage) {
    // 1. Skalierung anpassen: Fokus auf 7V bis 15V
    int vVal = voltage * 100;

    // Alles unter 7V wird als Minimum behandelt (Graph unten)
    if (vVal < 700) vVal = 700; 
    // Alles über 15V wird als Maximum behandelt (Graph oben)
    if (vVal > 1500) vVal = 1500;

    // Mapping: 7V (700) bis 15V (1500) auf die Höhe des Graphen
    // 0 = Oben im Array (höchster Punkt), bigGraphH = Unten im Array
    int mapY = map(vVal, 700, 1500, bigGraphH - 4, 0); 
    
    // Sicherheits-Begrenzung (falls map doch mal springt)
    if(mapY < 0) mapY = 0;
    if(mapY > bigGraphH - 4) mapY = bigGraphH - 4;

    for (int i = 0; i < bigMaxPoints - 1; i++) {
        bigPointBuffer[i] = bigPointBuffer[i + 1];
    }
    bigPointBuffer[bigMaxPoints - 1] = mapY;
}

void drawBigBootGraph() {
    // Bereich löschen (nur Inhalt, Rahmen lassen wir stehen um Flackern zu minimieren)
    tft.fillRect(bigGraphX + 1, bigGraphY + 1, bigGraphW - 2, bigGraphH - 2, TFT_BLACK);
    
    // Rahmen zeichnen
    tft.drawRect(bigGraphX, bigGraphY, bigGraphW, bigGraphH, TFT_WHITE);

    // Gitterlinien für Orientierung
    // WICHTIG: Auch hier die neue Skala (700-1500) nutzen!
    int y12V = map(1200, 700, 1500, bigGraphH - 4, 0) + bigGraphY + 2;
    
    // Nur zeichnen wenn innerhalb des Rahmens
    if(y12V > bigGraphY && y12V < bigGraphY + bigGraphH)
        tft.drawFastHLine(bigGraphX + 1, y12V, bigGraphW - 2, TFT_DARKGREY); // 12V Linie
    
    for (int i = 0; i < bigMaxPoints; i++) {
        int px = bigGraphX + 2 + i;
        int py = bigGraphY + 2 + bigPointBuffer[i]; // +2 für Rahmenabstand
        
        // Farbe Grün
        tft.drawPixel(px, py, TFT_GREEN); 
    }
}