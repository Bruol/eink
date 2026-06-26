#include <Arduino.h>

static const uint8_t onboardLedPin = 27;
static const uint8_t ledOn = LOW;
static const uint8_t ledOff = HIGH;

void setup()
{
  Serial.begin(115200);
  delay(1000);
  pinMode(onboardLedPin, OUTPUT);
  digitalWrite(onboardLedPin, ledOff);
  Serial.printf("Blinking onboard yellow LED on GPIO %u\n", onboardLedPin);
}

void loop()
{
  static unsigned long cycle = 0;
  cycle++;

  Serial.printf("Cycle %lu: LED on\n", cycle);
  digitalWrite(onboardLedPin, ledOn);
  delay(1000);

  Serial.printf("Cycle %lu: LED off\n", cycle);
  digitalWrite(onboardLedPin, ledOff);
  delay(1000);
}
