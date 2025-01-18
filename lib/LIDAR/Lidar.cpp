#include "Lidar.h" 


Lidar::Lidar()
{
}

#ifndef ESP32
void Lidar::Init(int txPin, int rxPin)
{
    SoftwareSerial softSerail = SoftwareSerial(rxPin, txPin);

    softSerail.begin( 115200);  // Initialize TFMPLus device serial port.
    delay(20);               // Give port time to initalize
    tfmP.begin(&softSerail);   // Initialize device library object and...
                             // pass device serial port to the object.
   
}
#endif
void Lidar::Init(HardwareSerial &serial)
{
    serial.begin(115200);
    delay(20);               // Give port time to initalize
    tfmP.begin(&serial);   
}

// Use the 'getData' function to pass back device data.


int Lidar::ReadDistance()
{
    int dist = tfmP.getDistance();
    Serial.println(dist);
    return dist;
}