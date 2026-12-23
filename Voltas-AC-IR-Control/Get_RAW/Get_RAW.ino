#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Voltas.h>
#include <IRrecv.h>
#include <IRutils.h>

#define IR_RECEIVE_PIN 15

#define IR_LED_PIN 4

IRsend irsend(IR_LED_PIN);
IRVoltas ac(IR_LED_PIN);
IRrecv irrecv(IR_RECEIVE_PIN);
decode_results results;




void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();
  irsend.begin();
  ac.begin();

  // Initial known-good state
  ac.on();
  ac.setMode(kVoltasCool);
  ac.setFan(kVoltasFanHigh);
  ac.setTurbo(true);
  ac.setLight(true);
  ac.setSwingV(true);
  ac.setTemp(22);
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
}

void loop() {
  {
    delay(5000);
    ac.send();
  }
  {if (irrecv.decode(&results)) {
    Serial.println(resultToHumanReadableBasic(&results));
    Serial.println(resultToSourceCode(&results));
    Serial.println();
    irrecv.resume();
  }}
  

}
