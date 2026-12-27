/* RepTempo — IMU bench test, 27 Dec 2026.
 * Board: Seeed Studio XIAO MG24 (Sense), protocol stack: None.
 * Library: Seeed Arduino LSM6DS3. Connect the bare board over USB.
 * No motor or battery is needed for this test.
 * CSV: elapsed time (ms), gyroscope axes (degrees/s), accelerometer axes (g).
 */
#include <Wire.h>
#include <LSM6DS3.h>

LSM6DS3 imu(I2C_MODE, 0x6A);
constexpr unsigned long INTERVAL_MS = 20;
unsigned long t0, lastSample, lastBlink;
bool ledOn = false;

void setup() {
  pinMode(D0, OUTPUT);
  pinMode(D1, OUTPUT);
  digitalWrite(D0, LOW); // Keep the motor driver inactive.
  digitalWrite(D1, LOW); // External recording LED stays off.
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // Onboard LED is active-low.
  Serial.begin(115200);
  pinMode(PD5, OUTPUT);
  digitalWrite(PD5, HIGH);
  delay(100);
  if (imu.begin() != 0) {
    while (true) {
      Serial.println("ERROR: IMU initialization failed");
      delay(1000);
    }
  }
  Serial.println("t_ms,gx_dps,gy_dps,gz_dps,ax_g,ay_g,az_g");
  t0 = lastSample = lastBlink = millis();
}

void loop() {
  const unsigned long now = millis();
  if (now - lastBlink >= 500) {
    lastBlink = now;
    ledOn = !ledOn;
    digitalWrite(LED_BUILTIN, ledOn ? LOW : HIGH);
  }
  if (now - lastSample < INTERVAL_MS) return;
  lastSample = now;
  Serial.print(now - t0); Serial.print(',');
  Serial.print(imu.readFloatGyroX(), 3); Serial.print(',');
  Serial.print(imu.readFloatGyroY(), 3); Serial.print(',');
  Serial.print(imu.readFloatGyroZ(), 3); Serial.print(',');
  Serial.print(imu.readFloatAccelX(), 3); Serial.print(',');
  Serial.print(imu.readFloatAccelY(), 3); Serial.print(',');
  Serial.println(imu.readFloatAccelZ(), 3);
}
