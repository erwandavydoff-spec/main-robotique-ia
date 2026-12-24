// ESP32-WROOM-32E, cœur Arduino-ESP32 3.x, 115200 bauds. NON TESTÉ sur matériel.
#include <SPI.h>
#include <Preferences.h>
#include "parser.h"
const int SERVO[5] = {13, 14, 25, 26, 27};      // S1..S5 (S1 = pouce, à confirmer)
const int EMG[5]   = {32, 33, 34, 35, 36};      // ADC1, sortie ENV MyoWare
const int CS_FLEX  = 4;                         // MCP3208 : SCK18, MISO19, MOSI23
int target[5] = {0,0,0,0,0}, mn[5], mx[5];
float cur[5] = {0,0,0,0,0};
bool active = false;                            // pas de mouvement avant la 1re trame
char line[64]; size_t n = 0; bool overflow = false;
Preferences prefs;

int readFlex(int ch) {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS_FLEX, LOW);
  SPI.transfer(0x06 | (ch >> 2));
  int hi = SPI.transfer(ch << 6), lo = SPI.transfer(0);
  digitalWrite(CS_FLEX, HIGH); SPI.endTransaction();
  return ((hi & 0x0F) << 8) | lo;
}
void writeServo(int i, float a) {
  a = constrain(a, (float)mn[i], (float)mx[i]);
  uint32_t us = 500 + (uint32_t)(a * 1900 / 180);   // 500-2400 µs
  ledcWrite(SERVO[i], (us * 16383UL) / 20000);
}
void handle(const char *s) {
  int i, lo, hi;
  if (!strcmp(s, "?")) {
    Serial.print("EMG"); for (int k=0;k<5;k++) Serial.printf(",%d", analogRead(EMG[k]));
    Serial.print(";FLEX"); for (int k=0;k<5;k++) Serial.printf(",%d", readFlex(k));
    Serial.println();
  } else if (!strcmp(s, "STOP")) {
    for (int k=0;k<5;k++) ledcWrite(SERVO[k], 0); active = false; Serial.println("OK");
  } else if (sscanf(s, "CAL %d %d %d", &i, &lo, &hi) == 3 && i>=1 && i<=5 && lo>=0 && hi<=180 && lo<hi) {
    mn[i-1]=lo; mx[i-1]=hi;
    prefs.putBytes("mn", mn, sizeof mn); prefs.putBytes("mx", mx, sizeof mx);
    Serial.println("OK");
  } else if (parseFrame(s, target)) {
    if (!active) for (int k=0;k<5;k++) cur[k] = target[k];
    active = true;
  } else Serial.println("ERR");
}
void setup() {
  Serial.begin(115200);
  for (int k=0;k<5;k++) { mn[k]=0; mx[k]=180; ledcAttach(SERVO[k], 50, 14); }
  prefs.begin("main", false);
  if (prefs.getBytesLength("mn") == sizeof mn) prefs.getBytes("mn", mn, sizeof mn);
  if (prefs.getBytesLength("mx") == sizeof mx) prefs.getBytes("mx", mx, sizeof mx);
  pinMode(CS_FLEX, OUTPUT); digitalWrite(CS_FLEX, HIGH); SPI.begin(18, 19, 23);
}
void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') { line[n]=0; if (!overflow && n) handle(line); else if (overflow) Serial.println("ERR"); n=0; overflow=false; }
    else if (c != '\r') { if (n < sizeof line - 1) line[n++]=c; else overflow=true; }
  }
  static uint32_t t = 0;
  if (active && millis() - t >= 20) {           // rampe : 6°/20 ms
    t = millis();
    for (int k=0;k<5;k++) { cur[k] += constrain(target[k]-cur[k], -6.0f, 6.0f); writeServo(k, cur[k]); }
  }
}
