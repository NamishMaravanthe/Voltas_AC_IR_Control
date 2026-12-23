#include <Arduino.h>

#define IR_PIN 4
#define PWM_CHANNEL 0
#define PWM_FREQ 38000
#define PWM_RES 8   // 8-bit resolution

// Captured raw timings (MARK, SPACE, MARK, SPACE...)
uint16_t rawData[99] = {
  1074, 546, 1032, 526, 1088, 2488, 1090, 2496, 1050, 532,
  1082, 502, 1066, 2514, 1056, 2528, 1086, 502, 1034, 568,
  1056, 2506, 1090, 468, 1108, 2500, 1094, 488, 1072, 512,
  1072, 510, 1068, 2540, 1038, 524, 1072, 2512, 1022, 560,
  1046, 536, 1074, 2508, 1066, 2516, 1082, 2478, 1072, 534,
  1020, 560, 1070, 536, 1034, 2502, 1094, 496, 1106, 2502,
  1084, 2498, 1050, 534, 1070, 510, 1090, 496, 1092, 2464,
  1122, 2484, 1084, 2498, 1026, 558, 1086, 2492, 1088, 2474,
  1074, 556, 1068, 494, 1034, 2550, 1094, 2464, 1096, 2514,
  1046, 536, 1070, 2512, 1024, 2558, 1070, 512, 1068
};

void pwmOn() {
  ledcWrite(PWM_CHANNEL, 128);  // 50% duty cycle
}

void pwmOff() {
  ledcWrite(PWM_CHANNEL, 0);
}

void sendRaw() {
  for (int i = 0; i < 99; i++) {
    if (i % 2 == 0) {
      // MARK
      pwmOn();
    } else {
      // SPACE
      pwmOff();
    }
    delayMicroseconds(rawData[i]);
  }
  pwmOff();
}

void setup() {
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RES);
  ledcAttachPin(IR_PIN, PWM_CHANNEL);

  delay(2000);   // Give time to open Serial Monitor
  sendRaw();     // Send once
}

void loop() {
}