#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

int ledPin = 2;
String voice;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_VOICE_LED"); 
  pinMode(ledPin, OUTPUT);
}

void loop() {

  while (SerialBT.available()) {
    char c = SerialBT.read();
    voice += c;
  }

  if (voice.length() > 0) {
    Serial.println(voice);

    voice.toLowerCase();

    if (voice.indexOf("light on") >= 0 || voice.indexOf("led on") >= 0) {
      digitalWrite(ledPin, HIGH);
      SerialBT.println("LED ON");
    }

    if (voice.indexOf("light off") >= 0 || voice.indexOf("led off") >= 0) {
      digitalWrite(ledPin, LOW);
      SerialBT.println("LED OFF");
    }

    voice = "";
  }
}