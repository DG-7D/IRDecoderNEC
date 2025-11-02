#include <Arduino.h>
#include <main.h>

constexpr uint8_t INPUT_PIN = 2;
constexpr uint16_t BUFFER_SIZE = 256;
constexpr float LENGTH_SECONDS = 0.5; // 最初の信号を受信してから送信するまでの時間

volatile float tMicros = 562;
volatile unsigned long interrputTimeList[BUFFER_SIZE];
volatile uint8_t interrputTimeIndex = 0;

void setup() {
    Serial.begin(9600);
    pinMode(INPUT_PIN, INPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    attachInterrupt(digitalPinToInterrupt(INPUT_PIN), onPulse, FALLING);
    Serial.println("Ready");
}

void onPulse() {
    unsigned long interruptTime = micros();
    if (interrputTimeIndex == BUFFER_SIZE) {
        return;
    }
    if (interrputTimeIndex == 1) {
        tMicros = (interruptTime - interrputTimeList[0]) / 24.0; // リーダーコードからTを計算
    }
    interrputTimeList[interrputTimeIndex] = interruptTime;
    interrputTimeIndex++;
}

void sendBuffer() {
    for (uint8_t i = 1; i < interrputTimeIndex; i++) {
        unsigned long timeDiff = interrputTimeList[i] - interrputTimeList[i - 1];
        if (4.5 * tMicros < timeDiff) {
            Serial.print("S");
        } else if (3 * tMicros < timeDiff) {
            Serial.print("1");
        } else {
            Serial.print("0");
        }
    }
    Serial.println();
    interrputTimeIndex = 0;
}

void loop() {
    if (interrputTimeIndex != 0) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(LENGTH_SECONDS * 1000);
        digitalWrite(LED_BUILTIN, LOW);
        sendBuffer();
    }
}