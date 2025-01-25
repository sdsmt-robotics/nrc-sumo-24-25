/* File Name: TFMP_example.ino
 * Developer: Bud Ryerson
 * Inception: 29JAN2019
 * Last work: 10SEP2021

 * Description: Arduino sketch to test the Benewake TFMini Plus
 * time-of-flight Lidar ranging sensor using the TFMPlus Library.

 * Default settings for the TFMini Plus are a 115200 serial baud rate
 * and a 100Hz measurement frame rate. The device will begin returning
 * measurement data right away:
 *   Distance in centimeters,
 *   Signal strength in arbitrary units,
 *   and an encoded number for Temperature in degrees centigrade.

 * Use the 'sendCommand()' to send commands and return a status code.
 * Commands are selected from the library's list of defined commands.
 * Parameters can be entered directly (115200, 250, etc) but for
 * safety, they should be chosen from the library's defined lists.
 */
#include "Lidar.h"  // Include TFMini Plus Library v1.5.0
         // Create a TFMini Plus object

  // Modified to support Intel based Arduino
                      // devices such as the Galileo. Download from:
                      // https://github.com/spaniakos/AES/blob/master/Serial.println.h

// The Software Serial library is an alternative for devices that
// have only one hardware serial port. Delete the comment slashes
// on lines 37 and 38 to invoke the library, and be sure to choose
// the correct RX and TX pins: pins 10 and 11 in this example. Then
// in the 'setup' section, change the name of the hardware 'Serial2'
// port to match the name of your software serial port, such as:
// 'mySerial.begin(115200); etc.

//#include <SoftwareSerial.h>       
//SoftwareSerial mySerial( 10, 11);   


Lidar::Lidar()
{
}

#ifndef ESP32
void Lidar::Init(int txPin, int rxPin)
{
    //Serial.begin( 115200);   // Intialize terminal serial port
    //delay(20);               // Give port time to initalize
    
    SoftwareSerial softSerail = SoftwareSerial(rxPin, txPin);

    softSerail.begin( 115200);  // Initialize TFMPLus device serial port.
    delay(20);               // Give port time to initalize
    tfmP.begin(&softSerail);   // Initialize device library object and...
                             // pass device serial port to the object.
    // Send some example commands to the TFMini-Plus
    // - - Perform a system reset - - - - - - - - - - -
    // Serial.println( "Soft reset: ");
    // if(tfmP.sendCommand(SOFT_RESET, 0))
    // {
    //     Serial.println( "passed.");
    // }
    // else tfmP.printReply();
  
    // delay(500);  // added to allow the System Rest enough time to complete

  // - - Display the firmware version - - - - - - - - -
    //Serial.println( "Firmware version: ");
    //if( tfmP.sendCommand( GET_FIRMWARE_VERSION, 0))
    //{
    //    Serial.print(  tfmP.version[ 0]); // print three single numbers
    //    Serial.print(  tfmP.version[ 1]); // each separated by a dot
    //    Serial.println(  tfmP.version[ 2]);
    //}
    //else tfmP.printReply();
    // - - Set the data frame-rate to 20Hz - - - - - - - -
    //Serial.println( "Data-Frame rate: ");
    //if(tfmP.sendCommand(SET_FRAME_RATE, FRAME_20))
    //{
    //    Serial.println(  FRAME_20);
    //}
    //else tfmP.printReply();
    // - - - - - - - - - - - - - - - - - - - - - - - -

/*  // - - - - - - - - - - - - - - - - - - - - - - - -  
    // The next two commands may be used to switch the device 
    // into I2C mode.  This sketch will no longer receive UART
    // (serial) data.  The 'TFMPI2C_example' sketch in the 
    // TFMPI2C Library can be used to switch the device back
    // to UART mode.
    // Don't forget to switch the cables, too.
    // - - - - - - - - - - - - - - - - - - - - - - - -
    Serial.println( "Set I2C Mode: ");
    if( tfmP.sendCommand( SET_I2C_MODE, 0))
    {
        Serial.println( "mode set.");
    }
    else tfmP.printReply();
    Serial.println( "Save settings: ");
    if( tfmP.sendCommand( SAVE_SETTINGS, 0))
    {
        Serial.println( "saved.");
    }
    else tfmP.printReply();
    // - - - - - - - - - - - - - - - - - - - - - - - -    
*/

  //delay(500);            // And wait for half a second.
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
    //delay(250);   // Loop delay to match the 20Hz data frame rate

    if(tfmP.getData(tfDist, tfFlux, tfTemp)) // Get data from the device.
    {
        //Serial.print("Dist: ");
        //Serial.println( tfDist);   // display distance,
        //Serial.print("Flux: ");
        //Serial.println( tfFlux);   // display signal strength/quality,
        //Serial.println( "");                   // end-of-line.
        lastVal = tfDist;
        return tfDist;
    }
    else                  // If the command fails...
    {
        //tfmP.printReply();
        //Serial.println("no");  // display the error and HEX dataa
        //return -1;
    }
    return lastVal;
}