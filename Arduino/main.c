 // ============================================================

// Arduino — Contrôle relais via HC-05

// Relais : pin 4 et 7 | Boutons override : pin 11 et 12

// Note: Pins 8 and 9 are now reserved for Bluetooth

// ============================================================


#include <SoftwareSerial.h>


// -- New Bluetooth Pins --

const int BT_RX  = 9;   // Arduino receives from HC-05 TXD

const int BT_TX  = 8;   // Arduino sends to HC-05 RXD (REQUIRES VOLTAGE DIVIDER)


// -- Shifted Other Pins to avoid conflict with D8/D9 --

const int RELAY1 = 4;

const int RELAY2 = 7;

const int BTN1   = 2;

const int BTN2   = 3;


SoftwareSerial btSerial(BT_RX, BT_TX);


bool relay1State = false;

bool relay2State = false;


unsigned long lastDebounce1 = 0;

unsigned long lastDebounce2 = 0;

const unsigned long DEBOUNCE_MS = 50;


bool lastBtn1 = HIGH;

bool lastBtn2 = HIGH;


// ---- Helpers ----


void setRelay(int pin, bool state) {

  // Relais actif bas (modules relay standard)

  digitalWrite(pin, state ? LOW : HIGH);

}


void broadcastState() {

  btSerial.print(F("{\"r1\":"));

  btSerial.print(relay1State ? 1 : 0);

  btSerial.print(F(",\"r2\":"));

  btSerial.print(relay2State ? 1 : 0);

  btSerial.println(F("}"));

}


// ---- Setup ----


void setup() {

  Serial.begin(9600);

  btSerial.begin(9600); // Default HC-05 baud is usually 9600


  pinMode(RELAY1, OUTPUT);

  pinMode(RELAY2, OUTPUT);

  pinMode(BTN1, INPUT_PULLUP);

  pinMode(BTN2, INPUT_PULLUP);


  setRelay(RELAY1, false);

  setRelay(RELAY2, false);


  Serial.println(F("Arduino HC-05 Ready."));

  broadcastState();

}


// ---- Loop ----


void loop() {

  handleBluetooth();

  handleButtons();

}


void handleBluetooth() {

  if (!btSerial.available()) return;


  char cmd = btSerial.read();

  bool changed = true;


  switch (cmd) {

    case '1': relay1State = true;  setRelay(RELAY1, true);  break;

    case '2': relay1State = false; setRelay(RELAY1, false); break;

    case '3': relay2State = true;  setRelay(RELAY2, true);  break;

    case '4': relay2State = false; setRelay(RELAY2, false); break;

    default:  changed = false; break;

  }


  if (changed) {

    Serial.print(F("BT cmd: ")); Serial.println(cmd);

    broadcastState();

  }

}


void handleButtons() {

  bool btn1 = digitalRead(BTN1);

  bool btn2 = digitalRead(BTN2);

  unsigned long now = millis();


  if (btn1 == LOW && lastBtn1 == HIGH && (now - lastDebounce1) > DEBOUNCE_MS) {

    lastDebounce1 = now;

    relay1State = !relay1State;

    setRelay(RELAY1, relay1State);

    broadcastState();

  }


  if (btn2 == LOW && lastBtn2 == HIGH && (now - lastDebounce2) > DEBOUNCE_MS) {

    lastDebounce2 = now;

    relay2State = !relay2State;

    setRelay(RELAY2, relay2State);

    broadcastState();

  }


  lastBtn1 = btn1;

  lastBtn2 = btn2;

} 