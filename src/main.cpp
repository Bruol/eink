#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <SPI.h>

static const uint8_t onboardLedPin = 27;
static const uint8_t ledOff = HIGH;
static const uint8_t batteryVoltagePin = 6;
static const uint8_t batteryVoltageEnablePin = 26;
static const uint8_t spiSckPin = 8;
static const uint8_t spiMisoPin = 9;
static const uint8_t spiMosiPin = 10;
static const uint8_t einkCsPin = 7;
static const uint8_t einkDcPin = 23;
static const uint8_t einkRstPin = 24;
static const uint8_t einkBusyPin = 12;

GxEPD2_BW<GxEPD2_213_BN, GxEPD2_213_BN::HEIGHT> display(GxEPD2_213_BN(einkCsPin, einkDcPin, einkRstPin, einkBusyPin));

float readBatteryVoltage()
{
  uint32_t millivolts = 0;

  for (uint8_t i = 0; i < 16; i++)
  {
    millivolts += analogReadMilliVolts(batteryVoltagePin);
  }

  return 2.0f * millivolts / 16.0f / 1000.0f;
}

uint8_t batteryPercentage(float voltage)
{
  const float emptyVoltage = 3.0f;
  const float fullVoltage = 4.2f;
  const float percent = (voltage - emptyVoltage) * 100.0f / (fullVoltage - emptyVoltage);

  return constrain(lroundf(percent), 0, 100);
}

void printBatteryStatus()
{
  const float voltage = readBatteryVoltage();
  const uint8_t percent = batteryPercentage(voltage);

  Serial.printf("Battery: %.3f V (%u%%)\n", voltage, percent);
}

void drawHelloWorld()
{
  Serial.println("Drawing Hello world on e-paper");

  display.setRotation(1);
  display.setFont(&FreeMonoBold12pt7b);
  display.setTextColor(GxEPD_BLACK);
  display.setFullWindow();

  display.firstPage();
  do
  {
    display.fillScreen(GxEPD_WHITE);
    display.setCursor(24, 64);
    display.print("Hello world");
  } while (display.nextPage());

  display.hibernate();
  Serial.println("E-paper update complete");
}

void setup()
{
  Serial.begin(115200);
  delay(1000);
  pinMode(onboardLedPin, OUTPUT);
  pinMode(batteryVoltagePin, INPUT);
  pinMode(batteryVoltageEnablePin, OUTPUT);
  digitalWrite(batteryVoltageEnablePin, HIGH);
  digitalWrite(onboardLedPin, ledOff);

  Serial.println("Starting XIAO ESP32-C5 e-paper demo");
  printBatteryStatus();
  SPI.begin(spiSckPin, spiMisoPin, spiMosiPin, einkCsPin);
  display.init(115200);
  drawHelloWorld();
}

void loop()
{
  static unsigned long lastBatteryPrint = 0;
  const unsigned long now = millis();

  if (now - lastBatteryPrint >= 5000)
  {
    lastBatteryPrint = now;
    Serial.printf("Uptime: %lu ms\n", now);
    printBatteryStatus();
  }
}
