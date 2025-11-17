#include <Wire.h>

#define SHT20_ADDR 0x40
#define CMD_MEASURE_TEMP_HOLD 0xE3
#define CMD_MEASURE_HUMD_HOLD 0xE5

uint16_t sht20_read_raw(uint8_t command)
{
    Wire.beginTransmission(SHT20_ADDR);
    Wire.write(command);
    Wire.endTransmission();
    delay(100);

    Wire.requestFrom(SHT20_ADDR, 2);
    uint16_t raw = (Wire.read() << 8) | Wire.read();
    return raw;
}

float sht20_read_temperature()
{
    uint16_t raw = sht20_read_raw(CMD_MEASURE_TEMP_HOLD);
    return -46.85 + 175.72 * (raw / 65536.0);
}

float sht20_read_humidity()
{
    uint16_t raw = sht20_read_raw(CMD_MEASURE_HUMD_HOLD);
    return -6.0 + 125.0 * (raw / 65536.0);
}

void setup()
{
    Serial.begin(115200);
    Wire.begin();
}

void loop()
{
    float temp = sht20_read_temperature();
    float humd = sht20_read_humidity();
    Serial.printf("Temperature: %.2f °C | Humidity: %.2f %%\n", temp, humd);
    delay(1000);
}
//update for github