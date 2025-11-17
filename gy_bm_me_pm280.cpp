#include <Wire.h>
#include <Adafruit_BME280.h>

// I2C address of the BME280 (usually 0x76 or 0x77)
#define BME280_ADDRESS 0x76

Adafruit_BME280 bme;

void setup()
{
    Serial.begin(115200);

    // Initialize I2C bus
    // On Raspberry Pi Pico, default I2C pins are:
    //   SDA = GPIO4 (Pin 6)  <-- input/output data line
    //   SCL = GPIO5 (Pin 7)  <-- input clock line
    Wire.begin(4, 5);   // declare SDA and SCL pins

    // Initialize the BME280 sensor
    if (!bme.begin(BME280_ADDRESS, &Wire))
    {
        Serial.println("Could not find a valid BME280 sensor, check wiring!");
        while (1); // halt if sensor not found
    }
}

void loop()
{

    float temperature = bme.readTemperature();   // C
    float humidity    = bme.readHumidity();      // %RH
    float pressure    = bme.readPressure() / 100.0F; // hPa

    Serial.printf("Temperature: %.2f °C | Humidity: %.2f %% | Pressure: %.2f hPa\n",
                  temperature, humidity, pressure);

    delay(1000); //delay
}
//update for github