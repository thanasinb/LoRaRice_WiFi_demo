#define BLYNK_TEMPLATE_ID "TMPL6TdJHiUps"
#define BLYNK_TEMPLATE_NAME "LoRaRiceCopyCopy"
#define BLYNK_AUTH_TOKEN "LXtWlaaw4DLHM4mUKKIH-TbPgGJ3S6uw"

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Adafruit_BME280.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_INA219.h>
#include "Adafruit_VL53L1X.h"

Adafruit_VL53L1X vl53 = Adafruit_VL53L1X();
Adafruit_BME280 bme;
Adafruit_INA219 ina219;

char ssid[] = "TP-Link_A287";
char pass[] = "66845355";

BlynkTimer timer;

float temp = 0;
float hum = 0;
float distance = 0;
float adjustedDistance = 0;
float shuntvoltage = 0;
float busvoltage = 0;
float current_mA = 0;
float power_mW = 0;
float loadvoltage = 0;
bool statusNode = true;


void updateSensors(){
    temp = bme.readTemperature();
    hum = bme.readHumidity();

    distance = vl53.distance() / 10.0;
    adjustedDistance = 50.0 - distance;

    shuntvoltage = ina219.getShuntVoltage_mV();
    busvoltage = ina219.getBusVoltage_V();
    current_mA = ina219.getCurrent_mA();
    power_mW = ina219.getPower_mW();
    loadvoltage = busvoltage + (shuntvoltage / 1000.0);

    Serial.print("Temp: "); Serial.print(temp);
    Serial.print(" °C | Hum: "); Serial.print(hum);
    Serial.print(" % | Distance: "); Serial.print(adjustedDistance);
    Serial.print(" cm | Voltage: "); Serial.println(busvoltage);


    Blynk.virtualWrite(V5, statusNode);         // Node status (0 = offline, 1 = online)
    Blynk.virtualWrite(V1, adjustedDistance);   // Water level
    Blynk.virtualWrite(V4, busvoltage);         // Battery voltage
    Blynk.virtualWrite(V2, temp);               // Temperature
    Blynk.virtualWrite(V3, hum);                // Humidity
}


void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Wire.begin();
  if (!vl53.begin(0x29, &Wire)) {
    Serial.print(F("Error on init of VL sensor: "));
    Serial.println(vl53.vl_status);
    while (1) delay(10);
  }
  Serial.println(F("VL53L1X sensor OK!"));
  Serial.print(F("Sensor ID: 0x"));
  Serial.println(vl53.sensorID(), HEX);

  if (!vl53.startRanging()) {
    Serial.print(F("Couldn't start ranging: "));
    Serial.println(vl53.vl_status);
    while (1) delay(10);
  }
  Serial.println(F("Ranging started"));

  vl53.setTimingBudget(500);
  Serial.print(F("Timing budget (ms): "));
  Serial.println(vl53.getTimingBudget());
  vl53.VL53L1X_SetOffset(25); 
  vl53.VL53L1X_SetXtalk(0); 
  vl53.VL53L1X_SetDistanceMode(2); 
  vl53.VL53L1X_SetROI(5,5);

if (!bme.begin(0x76)) {
  Serial.println("Could not find BME280 sensor!");
}

if (!ina219.begin()) {
  Serial.println("Could not find INA219 sensor!");
}

  timer.setInterval(60000L, updateSensors);
}

void loop(){
  Blynk.run();
  timer.run();
}