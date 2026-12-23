#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Voltas.h>

#define IR_LED_PIN 4
#define BUTTON_PIN_OFF 15

IRsend irsend(IR_LED_PIN);
IRVoltas ac(IR_LED_PIN);

bool last15 = HIGH;


void handleSwingButton() {
  Serial.println("Button 15 pressed → AC OFF");
  ac.setSwingV(false);
  uint8_t* raw = ac.getRaw();

  Serial.println("---- VOLTAS STATE BYTES ----");

  for (int i = 0; i < kVoltasStateLength; i++) {
  Serial.print("0x");
  if (raw[i] < 0x10) Serial.print("0");
  Serial.print(raw[i], HEX);
  Serial.print(", ");
  }

  Serial.println();
  ac.send();
  Serial.println(ac.toString());
  delay(300);
}


void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN_OFF, INPUT_PULLUP);

  irsend.begin();
  ac.begin();

  // Initial known-good state
  ac.on();
  ac.setMode(kVoltasCool);
  ac.setFan(kVoltasFanHigh);
  ac.setTurbo(true);
  ac.setSwingV(true);
  ac.setTemp(16);
  Serial.println();
  ac.send();
  Serial.println(ac.toString());
}

void loop() {
  bool now15 = digitalRead(BUTTON_PIN_OFF);

  if (last15 == HIGH && now15 == LOW) {
    handleSwingButton();
  }

  last15 = now15;

}
