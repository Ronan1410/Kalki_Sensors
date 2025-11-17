#include <Wire.h>

#define MPU6050_ADDR 0x68

void setup()
{
    Serial.begin(115200);

    // Explicitly set SDA/SCL pins
    Wire.setSDA(4);   // input pin for data
    Wire.setSCL(5);   // input pin for clock
    Wire.begin();

    // Wake up MPU6050
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(0x6B);   // Power management register
    Wire.write(0);      // Wake up
    Wire.endTransmission(true);
}

void loop()
{
    int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;

    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(0x3B); // starting register
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_ADDR, 14, true);

    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();
    AcZ = Wire.read() << 8 | Wire.read();
    Tmp = Wire.read() << 8 | Wire.read();
    GyX = Wire.read() << 8 | Wire.read();
    GyY = Wire.read() << 8 | Wire.read();
    GyZ = Wire.read() << 8 | Wire.read();

    float tempC = Tmp / 340.0 + 36.53;

    Serial.printf("AcX=%d AcY=%d AcZ=%d | GyX=%d GyY=%d GyZ=%d | Temp=%.2f °C\n",
                  AcX, AcY, AcZ, GyX, GyY, GyZ, tempC);

    delay(500);
}
//update for github