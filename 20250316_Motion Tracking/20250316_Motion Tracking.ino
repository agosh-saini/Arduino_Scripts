#include <Wire.h>
#include <SparkFun_BNO08x_Arduino_Library.h>

BNO08x myIMU;

#define BNO08X_ADDR 0x4A
#define TARGET_RATE_HZ 400
#define BAUD_RATE 1000000

uint32_t counter = 0;

void setup() {
  Serial.begin(BAUD_RATE);
  while (!Serial && millis() < 2000);

  Wire.begin();
  Wire.setClock(400000);  // Max I2C speed

  Serial.println("BNO08x Polling Mode");

  // Begin with NO interrupt pin (set last arg to -1)
  if (!myIMU.begin(BNO08X_ADDR, Wire, -1, -1)) {
    Serial.println("BNO08x FAILED!");
    while (1) delay(1000);
  }

  // Enable sensors at desired rate
  uint16_t period_us = 1000000 / TARGET_RATE_HZ;  // 2500 us for 400 Hz
  myIMU.enableAccelerometer(period_us);
  myIMU.enableGyro(period_us);

  Serial.println("Counter,Timestamp,AccelX,AccelY,AccelZ,GyroX,GyroY,GyroZ");
  delay(100);  // Give sensor time to initialize
}

void loop() {
  static float ax, ay, az, gx, gy, gz;
  static bool accelReady = false, gyroReady = false;

  // Poll until you find events
  while (myIMU.getSensorEvent()) {
    int sensorID = myIMU.getSensorEventID();

    if (sensorID == SENSOR_REPORTID_ACCELEROMETER) {
      ax = myIMU.getAccelX();
      ay = myIMU.getAccelY();
      az = myIMU.getAccelZ();
      accelReady = true;
    }
    else if (sensorID == SENSOR_REPORTID_GYROSCOPE_CALIBRATED) {
      gx = myIMU.getGyroX();
      gy = myIMU.getGyroY();
      gz = myIMU.getGyroZ();
      gyroReady = true;
    }

    if (gyroReady) {
      uint32_t now = micros();
      Serial.print(counter++);
      Serial.print(',');
      Serial.print(now);
      Serial.print(',');
      Serial.print(ax, 3);
      Serial.print(',');
      Serial.print(ay, 3);
      Serial.print(',');
      Serial.print(az, 3);
      Serial.print(',');
      Serial.print(gx, 3);
      Serial.print(',');
      Serial.print(gy, 3);
      Serial.print(',');
      Serial.println(gz, 3);

      accelReady = false;
      gyroReady = false;
    }
  }
}
