
#include <ESP8266WiFi.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <KiwisIoT.h>
#include <math.h>

// WiFi Configuration
const char* ssid = "wifiname";
const char* password = "wifi password";

// KiwisIoT Dashboard
const char* topic = "dash_ID";

KiwisIoT kiwis(ssid, password, topic);

// MPU6050
Adafruit_MPU6050 mpu;

// LED Pins
#define GREEN_LED D0
#define RED_LED D7

// Detection Thresholds
#define IMPACT_THRESHOLD 24.0
#define TILT_THRESHOLD 60.0

bool accidentDetected = false;

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 2500;

void setup() {

  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // I2C
  Wire.begin(D2, D1);
  Wire.setClock(100000);

  Serial.println("Smart Accident Detection");

  // MPU6050 Detection
  if (!mpu.begin(0x68, &Wire)) {

    if (!mpu.begin(0x69, &Wire)) {

      Serial.println("MPU6050 NOT DETECTED!");

      while (true) {
        digitalWrite(RED_LED, HIGH);
        delay(300);
        digitalWrite(RED_LED, LOW);
        delay(300);
      }
    }
  }

  Serial.println("MPU6050 Connected!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // KiwisIoT
  kiwis.begin();

  digitalWrite(GREEN_LED, HIGH);

  Serial.println("System Started");
}

void loop() {

  kiwis.run();

  // Read MPU6050
  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;

  mpu.getEvent(&accel, &gyro, &temp);

  float x = accel.acceleration.x;
  float y = accel.acceleration.y;
  float z = accel.acceleration.z;

  // Calculate acceleration magnitude
  float acceleration = sqrt(
    x * x + y * y + z * z
  );

  // Calculate tilt angle
  float tilt = atan2(
    sqrt(x * x + y * y),
    fabs(z)
  ) * 180.0 / PI;

  // Accident detection
  if (
    acceleration > IMPACT_THRESHOLD ||
    tilt > TILT_THRESHOLD
  ) {
    accidentDetected = true;
  }

  // LED indication
  if (accidentDetected) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

  }
  else {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

  }

  // Serial Monitor
  Serial.println("--------------------");

  Serial.print("Acceleration: ");
  Serial.print(acceleration);
  Serial.println(" m/s2");

  Serial.print("Tilt: ");
  Serial.print(tilt);
  Serial.println(" degrees");

  Serial.print("Status: ");

  Serial.println(
    accidentDetected ? "ACCIDENT ALERT" : "NORMAL"
  );

  // KiwisIoT Upload
  if (millis() - lastSendTime >= sendInterval) {

    lastSendTime = millis();

    kiwis.send(
      "0",
      accidentDetected ? "1" : "0"
    );

    kiwis.send(
      "1",
      String(acceleration, 2)
    );

    kiwis.send(
      "2",
      String(tilt, 2)
    );
  }

  delay(100);
}
