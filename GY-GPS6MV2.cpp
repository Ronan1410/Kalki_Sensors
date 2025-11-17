void setup()
{
    Serial.begin(115200);   // USB serial for debugging
    Serial1.begin(9600);    // GPS UART, default baud rate 9600

    Serial.println("GPS test start");
}

void loop()
{
    // Read GPS data from Serial1 (GPIO1 RX)
    while (Serial1.available())
    {
        char c = Serial1.read();
        Serial.write(c);  // Echo raw NMEA sentences to Serial Monitor
    }
}
//update for github