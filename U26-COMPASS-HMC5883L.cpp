#include <Wire.h>

#define HMC5883L_ADDR 0x1E

void setup()
{
    Serial.begin(115200);
    Wire.begin(); // defaults to GPIO4 SDA, GPIO5 SCL on Pico

    Wire.beginTransmission(HMC5883L_ADDR);
    Wire.write(0x02);
    Wire.write(0x00);
    Wire.endTransmission();
}

void loop()
{
    int16_t x, y, z;

    Wire.beginTransmission(HMC5883L_ADDR);
    Wire.write(0x03);
    Wire.endTransmission();

    Wire.requestFrom(HMC5883L_ADDR, 6);
    if (Wire.available() == 6)
    {
        x = (Wire.read() << 8) | Wire.read();
        z = (Wire.read() << 8) | Wire.read();
        y = (Wire.read() << 8) | Wire.read();
    }

    // Calculate heading in degrees
    float heading = atan2((float)y, (float)x) * 180.0 / PI;
    if (heading < 0) heading += 360.0;

    Serial.printf("X=%d Y=%d Z=%d | Heading=%.2f°\n", x, y, z, heading);
    delay(500);
}
//update for github