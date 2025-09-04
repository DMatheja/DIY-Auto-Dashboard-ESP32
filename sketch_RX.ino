#include <WiFi.h>
#include <esp_now.h>
unsigned long lastmillis = 0;
unsigned long buttonTimer = 0;

typedef struct struct_message {
  bool buttonA;
  bool buttonC;
  int ack;
  char nachricht[16];
} struct_message;
#include <ESP32Servo.h>
// Pin Definitionen
#define A_LED 12
#define B_LED 13
#define PWM_PIN 19
#define PWM_CHANNEL 0      // PWM-Kanal
#define PWM_FREQUENCY 50   // Frequenz in Hz für Servo
#define PWM_RESOLUTION 16  // 16-Bit-Auflösung

// Servo-Werte
#define SERVO_MIN 4096   // Entspricht 0 Grad
#define SERVO_MAX 32768  // Entspricht 180 Grad
#define SERVO_MID 18432  // Entspricht 90 Grad

bool btnA = true;
bool btnC = true;

Servo myservo;
int pos = 0;
// Funktion, um Servo-Winkel in PWM-Werte zu konvertieren
int angleToPWM(int angle) {
  return map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
}
int ackCounter;
struct_message outgoingData = { 1, 1, 0 ,"hallo"};
struct_message incomingData = { 0, 0, 0 };

// MAC-Adresse des anderen ESP32 (hier ESP1)
uint8_t peerAddress[] = { 0xEC, 0x62, 0x60, 0x83, 0xD8, 0x40 };

// Empfangs-Callback (neue Signatur!)
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingDataBytes, int len) {
  // Daten kopieren
  memcpy(&incomingData, incomingDataBytes, sizeof(incomingData));

  // Debug-Ausgabe
  Serial.print("Empfangen von ");
  char macStr[18];
  snprintf(macStr, sizeof(macStr),
           "%02X:%02X:%02X:%02X:%02X:%02X",
           info->src_addr[0], info->src_addr[1], info->src_addr[2],
           info->src_addr[3], info->src_addr[4], info->src_addr[5]);
  Serial.print(macStr);
  Serial.print(" → A=");
  Serial.print(incomingData.buttonA);
  Serial.print(" C=");
  Serial.println(incomingData.buttonC);
  lastmillis = millis();
  // Bereite Antwort vor (hier einfach invertieren)
  if (incomingData.buttonA) outgoingData.buttonA = false;
  else if (incomingData.buttonC) outgoingData.buttonC = false;

  outgoingData.ack = incomingData.ack + 1;
  // Antwort an denselben Peer zurücksenden
  esp_err_t result = esp_now_send(info->src_addr, (uint8_t *)&outgoingData, sizeof(outgoingData));
  if (result != ESP_OK) {
    Serial.println("Fehler beim Senden der Antwort");
  }
  if (incomingData.buttonA) {
    Serial.print("A");
    strcpy(outgoingData.nachricht, "Rakete unterwegs!");
    buttonTimer = millis();
    // Servo auf 180 Grad bewegen
    digitalWrite(A_LED, HIGH);
    myservo.write(180);
    delay(50);
    digitalWrite(A_LED, LOW);
    
    
    // Servo zurück auf 90 Grad
  } else if (incomingData.buttonC) {
    Serial.print("B/C");
    strcpy(outgoingData.nachricht, "Flares benutzt!");
    buttonTimer = millis();
    // Servo auf 0 Grad bewegen
    digitalWrite(B_LED, HIGH);
    myservo.write(0);
    delay(50);
    digitalWrite(B_LED, LOW);


    // Servo zurück auf 90 Grad
  } else {
    strcpy(outgoingData.nachricht, "Bereit, David!");
    Serial.print("Nichts");
    for (int i = 0; i < 1; i++) {

      digitalWrite(A_LED, HIGH);
      digitalWrite(B_LED, HIGH);
      delay(50);
      digitalWrite(A_LED, LOW);
      digitalWrite(B_LED, LOW);
      delay(50);
    }
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(A_LED, OUTPUT);
  pinMode(B_LED, OUTPUT);
  digitalWrite(A_LED, HIGH);
  digitalWrite(B_LED, HIGH);
  delay(50);
  digitalWrite(A_LED, LOW);
  digitalWrite(B_LED, LOW);
  delay(50);
  // WLAN-Station-Modus (erforderlich für ESP-NOW)
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // ESP-NOW initialisieren
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init fehlgeschlagen");
    return;
  }

  // Callback für eingehende Nachrichten registrieren
  esp_now_register_recv_cb(OnDataRecv);

  // Peer-Info für Antworten hinterlegen
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;      // Standard-Kanal
  peerInfo.encrypt = false;  // keine Verschlüsselung

  if (!esp_now_is_peer_exist(peerAddress)) {
    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
      Serial.println("Peer hinzufügen fehlgeschlagen");
      return;
    }
  }

  Serial.println("Empfänger bereit");
}

void loop() {
  // Hier passiert nichts weiter – OnDataRecv reagiert automatisch
  if (millis() > lastmillis + 10000) {
    lastmillis = millis();
    outgoingData.buttonA = true;
  }
  if (incomingData.buttonA && incomingData.buttonC) { outgoingData.buttonC = true; }
  if (millis() > buttonTimer + 2500) { myservo.write(90); }
  
}
