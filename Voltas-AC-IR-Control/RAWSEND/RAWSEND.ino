#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Voltas.h>

#define IR_LED_PIN 4
#define BUTTON_PIN_OFF 15
#define PWM_CHANNEL 0
#define PWM_FREQ 38000
#define PWM_RES 8

#define BIT_MARK    1026
#define ONE_SPACE   2553
#define ZERO_SPACE  554

IRsend irsend(IR_LED_PIN);
IRVoltas ac(IR_LED_PIN);

bool last15 = HIGH;


void handleSwingButton() {
  Serial.println("Button 15 pressed → RAW 2");
  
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
  ac.setLight(true);
  ac.setSwingV(true);
  ac.setTemp(23);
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
