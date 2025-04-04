#include <Arduino.h>
#include "Autonomy.h"
//#include "Average.h"
//#include "Lidar.h"
#include "ColorSensor.h"
#include "TankDrive.h"
#include "Localization.h"

#ifdef DUE
RingBuffer rx_buffer5;
RingBuffer tx_buffer5;
USARTClass Serial4(USART2, USART2_IRQn, ID_USART2, &rx_buffer5, &tx_buffer5);

void USART2_Handler(void)
{
    Serial4.IrqHandler();
}
#endif

#ifdef DUEUSB
  #define Serial SerialUSB
#endif


Autonomy controller;

Lidar frLidar;
Lidar flLidar;
Lidar blLidar;
Lidar brLidar;

//Average<AVERAGE_SIZE> frAverage;
//Average<AVERAGE_SIZE> flAverage;
//Average<AVERAGE_SIZE> brAverage;
//Average<AVERAGE_SIZE> blAverage;


ColorSensor frColor(A0);
ColorSensor flColor(A1);
ColorSensor brColor(A2);
ColorSensor blColor(A3);

IMU imuSensor;

OpticalSensor opticalSensor(34);

Localization localization;

TankDrive motors(3, 4, 1, 2);

void setup() {
#ifdef DUE
    PIO_Configure(PIOB, PIO_PERIPH_A, PIO_PB20A_TXD2 | PIO_PB21A_RXD2, PIO_DEFAULT);
#endif

    Serial.begin(115200);

    // while (!Serial) {}
    
    Serial.println("Serial Initailized!");

    frLidar.Init(Serial1);
    flLidar.Init(Serial3);
    brLidar.Init(Serial4);
    blLidar.Init(Serial2);

    Serial.println("Lidars Initailized!");


    frColor.Init();
    flColor.Init();
    brColor.Init();
    blColor.Init();

    Serial.println("Color Sensors Initailized!");

    // imuSensor.Init();

    Serial.println("IMU Initialized!");

    opticalSensor.Init();

    Serial.println("Optical Sensor Initialized!");

    localization.Init(&flColor, &frColor, &blColor, &brColor, &imuSensor, &opticalSensor);

    Serial.println("Locailzation Initialized!");

    canInit();
    motors.Init();
    motors.StopAll();

    Serial.println("Motors Initailized!");


    //controller.Init(&flAverage, &frAverage, &blAverage, &brAverage,
    //                                &flColor, &frColor, &blColor, &brColor,
    //                                &motors);

    controller.Init(&flLidar, &frLidar, &blLidar, &brLidar,
                    &flColor, &frColor, &blColor, &brColor,
                    &motors, &localization);

    Serial.println("Autonomy Init");
}

void loop() {
    static long long int last = millis();
    if (millis() - last > 100)
    {
        last = millis();
        motors.KeepAlive(); 
        // motors.SetMotors(0, 0.1);
        
        // Serial.println(flColor.GetDigital());
        // Serial.println(frColor.GetDigital());
    }

    // static long long int lidarLast = millis();
    // if (millis() - lidarLast > 50)
    // {
    //     //int frVal = analogRead(A4);
    //     //frVal = frVal > 720 ? 720 : frVal;
    //     //frAverage.AddNumber(map(frVal, 0, 720, 0, 255));
    //     //int flVal = analogRead(A5);
    //     //flVal = flVal > 720 ? 720 : flVal;
    //     //flAverage.AddNumber(map(flVal, 0, 720, 0, 255));

    //     Serial.print(frLidar.ReadDistance());
    //     Serial.print(" ");
    //     Serial.print(flLidar.ReadDistance());
    //     Serial.print(" ");
    //     Serial.print(brLidar.ReadDistance());
    //     Serial.print(" ");
    //     Serial.println(blLidar.ReadDistance());

    //     lidarLast = millis();
    // }
    
    
    static long long int lastController = millis();
    if (millis() - lastController > 10)
    {
        lastController = millis();
        controller.Loop();
    }
}