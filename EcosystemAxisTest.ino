// miaou miaou : contrôleur pédale + pompe à hélice pour la borne axis

// --- réglages ---
// true = test avec le traceur série de l'ide ; doit rester à false pour jouer sur la borne
const bool PLOTTER = false;
const long BAUD_RATE = 115200;
const char* CONTROLLER_NAME = "miaoumiaou";
const unsigned long INTERVAL = 50;  // un envoi toutes les 50 ms
const int PEDAL_PIN = A0;  // curseur de la pédale
const int PUMP_PIN = A1;   // moteur de l'hélice, via la résistance R2
String incomingLine = "";
unsigned long lastSend = 0;

// --- dire bonjour à la borne ---
void sendReady() {
  Serial.print("type:ready__controller:");
  Serial.println(CONTROLLER_NAME);
}

// --- écouter la borne ---
void readSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      incomingLine.trim();
      if (incomingLine == "type:ping") sendReady();
      incomingLine = "";
    } else {
      incomingLine += c;
    }
  }
}

// --- envoyer une valeur à la borne ---
// exemple : type:alternative__key:pedal__value:512
void sendValue(const char* key, int value) {
  Serial.print("type:alternative__key:");
  Serial.print(key);
  Serial.print("__value:");
  Serial.println(value);
}

// --- lire les capteurs et envoyer ---
void sendData() {
  int pedal = analogRead(PEDAL_PIN);
  int pump = analogRead(PUMP_PIN);
  if (PLOTTER) {
    Serial.print("min:0 max:1023 pedal:");
    Serial.print(pedal);
    Serial.print(" pump:");
    Serial.println(pump);
  } else {
    sendValue("pedal", pedal);
    sendValue("pump", pump);
  }
}

// --- au démarrage ---
void setup() {
  pinMode(PEDAL_PIN, INPUT);
  pinMode(PUMP_PIN, INPUT);
  Serial.begin(BAUD_RATE);
  while (!Serial && millis() < 2000) {}
  if (!PLOTTER) sendReady();
}

// --- en boucle ---
void loop() {
  readSerial();
  if (millis() - lastSend >= INTERVAL) {
    lastSend = millis();
    sendData();
  }
}
