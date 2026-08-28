#include "Optical.h"

// Using digital pin 10 for chip select
OpticalSensor sensor(34);
OpticalData data(0,0);

#ifdef DUEUSB
  #define Serial SerialUSB
#endif

void setup() {
  Serial.begin(115200);

  while (!Serial) {}
  
  Serial.println("Serial Initailized!");

  sensor.Init();

  Serial.println("Optical Initailized!");
//   if (!flow.begin()) {
//     Serial.println("Initialization of the flow sensor failed");
//     while(1) { }
//   }
}

int16_t deltaX,deltaY;
long int xpos, ypos = 0;

void loop() {
  // Get motion count since last call
//   flow.readMotionCount(&deltaX, &deltaY);
  data = sensor.GetData();
  xpos += data.deltaX;
  ypos += data.deltaY;

  Serial.print("X: ");
  Serial.print(data.deltaX);
  Serial.print(", Y: ");
  Serial.print(data.deltaY);
  Serial.print(" ----  X: ");
  Serial.print(xpos);
  Serial.print(", Y: ");
  Serial.print(ypos);
  Serial.print("\n");

  delay(100);
}