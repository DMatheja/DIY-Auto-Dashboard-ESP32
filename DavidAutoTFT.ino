//libraries für ESPNOW
#include <WiFi.h>
#include <esp_now.h>
int ackCounter = 0;
bool connected = 0;
typedef struct struct_message {
  bool buttonA;
  bool buttonC;
  int ack;
  char nachricht[16];
} struct_message;

struct_message outgoingData;
struct_message incomingData;
// ─── MAC des Empfängers (ESP2) ───────────────────────────────────────────────
uint8_t peerAddress[] = { 0x24, 0x0A, 0xC4, 0x87, 0x07, 0xB0 };  // MAC von ESP2

// ─── Empfangs-Callback (neue Signatur!) ──────────────────────────────────────
void OnDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  // MAC extrahieren
  const uint8_t* mac = info->src_addr;
  memcpy(&incomingData, data, sizeof(incomingData));
  Serial.print("Empfangen von ");
  Serial.printf("%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.print(" → A=");
  Serial.print(incomingData.buttonA);
  Serial.print(" C=");
  Serial.println(incomingData.buttonC);
  Serial.println(incomingData.ack);
  ackCounter = incomingData.ack;
  Serial.println(incomingData.nachricht);
}



// ─── Sende‑Funktion ───────────────────────────────────────────────────────────
void sendButtons(bool btnA, bool btnC) {
  outgoingData.buttonA = btnA;
  outgoingData.buttonC = btnC;

  if(!btnA && !btnC) outgoingData.ack = ackCounter;
  strcpy(outgoingData.nachricht, "Hello There");
  Serial.print("Gesendet ");

  Serial.print(" → A=");
  Serial.print(outgoingData.buttonA);
  Serial.print(" C=");
  Serial.println(outgoingData.buttonC);
  Serial.print("ACK");
  Serial.println(outgoingData.ack);
  esp_err_t res = esp_now_send(peerAddress, (uint8_t*)&outgoingData, sizeof(outgoingData));  // :contentReference[oaicite:6]{index=6}
}

#include <TFT_eSPI.h>  // Hardware-spezifische Bibliothek

TFT_eSPI tft = TFT_eSPI();  // TFT-Objekt erstellen

// Pin, der die Spannung misst
const int pinVoltage = 34;

// Multiplikationsfaktor basierend auf dem Spannungsteiler
const float multiplier = 5.4167;  // Faktor aus dem Spannungsteiler (47kΩ / 12kΩ)

float lastVoltage = -1.0;  // Letzter ausgegebener Wert zum Vergleich

// --- Puffer für Spannungsverlauf ---
const int graphX = 3, graphY = 90, graphW = 35, graphH = 35;
const int maxPoints = graphW - 4;
uint8_t pointBuffer[maxPoints];

//Buttons
const int pinA = 4;
const int pinB = 16;
const int pinC = 17;

bool btnA = false;
bool btnB = false;
bool btnC = false;
bool menu = false;
//KITT
int animationMode = 0;
unsigned long startTime = 0;
const int startX = 105;
const int startY = 4;  // Y-Position des KITT-Bereichs
const int areaWidth = 52;
const int areaHeight = 20;


int kittDir = 1;

const int kittHeight = 8;
const int kittY = startY + (areaHeight / 2) - (kittHeight / 2);
const int minWidth = 0;
const int maxWidth = 20;
int kittCenter = maxWidth / 2;  // Mittelpunkt des Balkens
unsigned long previousMillis = 0;

const long interval = 20;

//Herzschlag
int graphData[areaWidth] = { 0 };  // Bereich entspricht KITT
unsigned long lastUpdate = 0;
unsigned long lastBeat = 0;
bool beatQueued = false;



// Echte Spike-Form
const int spikeSequence[] = { 0, 6, -6, 2, 0 };
int spikeIndex = -1;  // -1 = keine Sequenz aktiv

//100ms
unsigned long lastmillis = 0;
unsigned long onlinemillis = 0;
// --- Setup ---
void setup() {
  Serial.begin(115200);

  //ESPNOW
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // ── ESP-NOW initialisieren ────────────────────────────────────────────────
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init fehlgeschlagen");
    return;
  }

  // ── Peer hinzufügen (sonst kein Senden möglich) ────────────────────────────
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);  // :contentReference[oaicite:7]{index=7}

  // ── Callbacks registrieren ─────────────────────────────────────────────────
  esp_now_register_recv_cb(OnDataRecv);  // neue Signatur :contentReference[oaicite:8]{index=8}



  //Buttons
  pinMode(pinA, INPUT_PULLUP);
  pinMode(pinB, INPUT_PULLUP);
  pinMode(pinC, INPUT_PULLUP);


  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);

  // Überschrift
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  //nur wenn der knopf nicht eingedrückt ist
  if ((digitalRead(pinB) == HIGH)) {
    tft.setTextSize(1);
    tft.setCursor(5, 3);
    tft.print("Position:  ");
    tft.setTextColor(TFT_GREEN, TFT_BLACK);

    delay(300);

    tft.print("ERDE");
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    delay(500);
    tft.setCursor(5, 13);
    tft.println("Universum: C-137");
    tft.setCursor(5, 25);
    delay(1000);
    tft.println("-----Systemdiagnose-----");

    tft.setCursor(5, 35);
    delay(1000);
    tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.println("Waffensysteme: STAND-BY");

    tft.setCursor(5, 45);
    tft.setTextColor(TFT_RED, TFT_BLACK);
    delay(400);
    tft.drawRect(0, 0, tft.width(), tft.height(), TFT_CYAN);
    tft.setTextColor(TFT_CYAN, TFT_BLACK);  // Neon-Grün
    tft.println("Schilde:       ONLINE");

    tft.setCursor(5, 55);
    tft.setTextColor(TFT_RED, TFT_BLACK);
    delay(1000);
    tft.drawRect(0, 0, tft.width(), tft.height(), TFT_RED);
    tft.println("Autopilot:     DEFEKT");

    tft.setCursor(5, 65);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    delay(700);
    tft.print("Radar: STILL. ");
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.println(" ZU STILL?");
    tft.drawRect(0, 0, tft.width(), tft.height(), TFT_WHITE);
    delay(1000);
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
    delay(600);
  }
  tft.setTextSize(4);  // Größere Schrift für Spannung
  tft.fillRect(startX, startY, areaWidth, areaHeight, TFT_RED);
  // Punktverlauf initialisieren
  for (int i = 0; i < maxPoints; i++) {
    pointBuffer[i] = graphH / 2;
  }
}

// --- Zeichne Spannungspunktverlauf ---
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

// --- Puffer aktualisieren ---
void shiftAndAddPoint(uint8_t newY) {
  for (int i = 0; i < maxPoints - 1; i++) {
    pointBuffer[i] = pointBuffer[i + 1];
  }
  pointBuffer[maxPoints - 1] = newY;
}

// --- Hauptloop ---
void loop() {
  if (millis() > lastmillis + 100) {
    lastmillis = millis();

    /*  Serial.print("A: ");
  Serial.print(btnA);
  Serial.print(" | B: ");
  Serial.print(btnB);
  Serial.print(" | C: ");
  Serial.println(btnC);
  */


    if (menu) {
      if (btnA) {

        tft.drawRect(5, 54, 70, 32, TFT_RED);
      } else if (btnC) {
        tft.drawRect(84, 54, 70, 32, TFT_RED);
      }


      if (millis() > onlinemillis + 1000) {
        tft.fillRect(2, 50, 156, 45, TFT_BLACK);
        onlinemillis = millis();
        if (btnA) {
          sendButtons(true, false);
        } else if (btnC) {
          sendButtons(false, true);
        }





        if (incomingData.buttonA) {
          tft.setTextSize(1);
          tft.drawRect(5, 54, 70, 32, TFT_WHITE);
          tft.setCursor(8, 60);
          tft.setTextColor(TFT_GREEN, TFT_BLACK);
          tft.print("RAKETE: ");
          tft.setTextSize(3);

          tft.print(incomingData.buttonA);
        } else {
          tft.setTextSize(1);
          tft.drawRect(5, 54, 70, 32, TFT_PURPLE);
          tft.setCursor(8, 60);
          tft.setTextColor(TFT_WHITE, TFT_BLACK);
          tft.print("RAKETE: ");
          tft.setTextSize(3);

          tft.print(incomingData.buttonA);
        }

        if (incomingData.buttonC) {
          tft.setTextSize(1);
          tft.drawRect(84, 54, 70, 32, TFT_WHITE);
          tft.setCursor(87, 60);
          tft.setTextColor(TFT_GREEN, TFT_BLACK);
          tft.print("FLARES: ");
          tft.setTextSize(3);

          tft.print(incomingData.buttonC);
        } else {
          tft.setTextSize(1);
          tft.drawRect(84, 54, 70, 32, TFT_PURPLE);
          tft.setCursor(87, 60);
          tft.setTextColor(TFT_WHITE, TFT_BLACK);
          tft.print("FLARES: ");
          tft.setTextSize(3);

          tft.print(incomingData.buttonC);
        }




        //große millis innerhalb kleine millis um effizienter zu arbeiten

        if (outgoingData.ack < incomingData.ack) {

          tft.setTextColor(TFT_WHITE, TFT_BLACK);
          drawNiceCheckmark(148, 26);
                      tft.setCursor(5, 26);
            tft.setTextColor(TFT_GREEN, TFT_BLACK);
            tft.setTextSize(1);
  tft.println(">>DATENLINK VERBUNDEN<<");
          animationMode = 1;
          connected = true;
        } else {
          tft.setTextColor(TFT_RED, TFT_BLACK);
          drawRedCross(148, 26);
            tft.setCursor(5, 26);
            tft.setTextColor(TFT_WHITE, TFT_BLACK);
            tft.setTextSize(1);
  tft.println("---VERBINDUNGSAUFBAU--- ");
          animationMode = 0;
          connected = false;
        }
        tft.setTextSize(1);
        tft.fillRect(1, 38,160,15, TFT_BLACK);
        tft.setCursor(3, 38);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.print("ID-");
        tft.print(ackCounter);
        tft.print(" - ");
        tft.print(incomingData.nachricht);
        if(ackCounter == 0){tft.print("Achtung, David!");}
        sendButtons(0, 0);
      }
    }






    float voltage = readVoltage();
    if (voltage > 15) voltage = 15;


    // Rahmenfarbe je nach Spannung
    if (voltage > 12.5) {
      tft.drawRect(0, 0, tft.width(), tft.height(), TFT_GREEN);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
    } else if (voltage > 12) {
      tft.drawRect(0, 0, tft.width(), tft.height(), TFT_YELLOW);
      tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    } else if (voltage > 11.5) {
      tft.drawRect(0, 0, tft.width(), tft.height(), TFT_ORANGE);
      tft.setTextColor(TFT_RED, TFT_BLACK);
    } else {
      tft.drawRect(0, 0, tft.width(), tft.height(), TFT_RED);
      tft.setTextColor(TFT_RED, TFT_WHITE);
    }
    // Nur anzeigen, wenn sich etwas ändert
    if (lastVoltage < 0 || fabs(voltage - lastVoltage) > 0.1) {
      tft.fillRect(10, 95, 148, 28, TFT_BLACK);
      tft.setCursor(38, 95);  //Text Spannung
      tft.setTextSize(4);
      if (voltage < 10.0) tft.print(' ');
      tft.print(voltage, 1);
      tft.print("V");
      lastVoltage = voltage;
    }
    tft.setTextColor(TFT_WHITE, TFT_BLACK);



    // --- Punkteverlauf berechnen & zeichnen ---
    float maxVoltage = 15.0;  // Max. erwartete Spannung
    int plotY = map(voltage * 100, 0, maxVoltage * 100, graphH - 5, 0);
    shiftAndAddPoint(plotY);
    drawVoltageGraph();

    //updateScanner(115, 4);

  }  //100ms zone
  // Wechsel nach 10 Sekunden
  if (millis() - startTime > 10000 && millis() - startTime < 10100) {  //einmalig
    animationMode = 1;
  }

  if (animationMode == 0) {
    drawKITT();
  } else if (animationMode == 1) {
    drawHeartbeat();
  }

  // GND = gedrückt → bool = true
  btnA = (digitalRead(pinA) == LOW);
  btnB = (digitalRead(pinB) == LOW);
  btnC = (digitalRead(pinC) == LOW);
  // Testausgabe


  if (btnB & !menu) {
    menu = true;
    menuSetup();
    Serial.print("Menu");
  }
  if (!btnB & menu) {
    menu = false;
    animationMode = 1;
    systemDiagnose();
  }
}


// --- Spannung lesen ---
float readVoltage() {
  int adcValue = analogRead(pinVoltage);
  float voltageOut = (adcValue / 4095.0) * 3.3;
  return voltageOut * multiplier;
}
