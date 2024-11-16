// simple test with four HC-SR04 ultrasonic sensors running at the same time
// output values are low pass filtered


#include <Arduino.h>
#include "HCSR04Manager.h"
#include "ColorSensor.h"


constexpr int echoCount = 6;
constexpr int echoGroupSize = 2;
uint8_t echoPins[echoGroupSize] = { 12, 14 };
constexpr int triggerPinCount = 3;
uint8_t triggerPins[triggerPinCount] = { 15, 16, 17 };

constexpr int analogColorPin = 34;
constexpr int digitalColorPin = 35;
ColorSensor colorSensor = ColorSensor(analogColorPin, digitalColorPin);

constexpr int BAR_LENGTH = 100;

//declare global manager
HCSR04Manager<triggerPinCount, echoCount> manager;

FilterOnePole filters[echoCount]; //lowpass filtering

void setup() {
    //setup the manager
    manager.begin( triggerPins, echoPins );
    colorSensor.Init();

    //create filters to smooth the output values (one for each echo)
    constexpr float filterCutoffFreq = 1;
    constexpr float initialValue = 0;
    for ( int i = 0; i < echoCount; i++ )
        filters[i].setFilter( LOWPASS, filterCutoffFreq, initialValue );

    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(115200);
}


// useful for visualizing sensor values in a console
void printBar(float value) {
    char buf[BAR_LENGTH];

    for (int i = 0; i < BAR_LENGTH; i++)
    {
        if (i < value)
        {
            buf[i] = '=';
        }
        else
        {
            buf[i] = ' ';
        }
    }

    Serial.write(buf, BAR_LENGTH);
}


void loop() {
    float* distances = manager.getDistances();

    // filter the distances to make them less jittery
    for ( int echo = 0; echo < manager.getEchoCount(); echo++ ) {
        //loop through all echo's in a group and filter them
        filters[echo].input(distances[echo]);
        distances[echo] = filters[echo].Y;
    }

    //print out the distances
    for ( int i = 0; i < manager.getEchoCount(); i++) {
        Serial.print(distances[i]);
        Serial.print("\t");
    }

    Serial.println();


    Serial.print("Digital: ");
    Serial.println(colorSensor.GetDigital());

    Serial.print("Analog: ");
    Serial.println(colorSensor.GetAnalog());
}