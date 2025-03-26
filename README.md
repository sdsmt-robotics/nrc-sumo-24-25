# Controlls_Code

## Robot Startup
Plug in battery (Placeholder for type of battery) 
Robot will wait for five seconds before becomeing alive

## Robot Parts
Brains - Arduino Due https://store.arduino.cc/products/arduino-due
Lidar - TFmini https://www.adafruit.com/product/3978
Motors - NEO https://www.revrobotics.com/rev-21-1650/
Motor Controlers - Spark Max https://www.revrobotics.com/rev-11-2158/
Line Sensor - KY-033 https://arduinomodules.info/ky-033-line-tracking-sensor-module/
IMU - BNO055 https://learn.adafruit.com/adafruit-bno055-absolute-orientation-sensor/overview
Optical Sensor - CJMCU-3901 PMW3901 https://store.siqma.com/CJMCU-PMW3901-Module.html

## Algorithum
### Overview
The robot will wait five seconds before it comes alive. After that, it enters search mode in order to hunt down the opposing bot. If it finds the opposing bot, it will move towards them and attack. If the robot ever sees a white line, it will move away from the white line and begin searching.

### Searching
Searching is simple, it spins in a circle until our bot sees the opponent with the lidars, then it will attack. 

### Attacking
When attacking, our bot uses two sensors to keep the opponent directly in front of us while moving forwards. If it ever sees the opponent with only one lidar, it will turn until both see the opponent and then move forwards.

### Running away from a white line like a coward
If our robot ever sees a line, it will move in the other direction for a short distence and then start searching.

## In Development
### Arena Mapping
A rudimentry mapping of the arena, meant for localization from the white lines.

### Controler Support
Controler Support for controler reasons. Should still allow the sensors to recive information.

### Traction Control
Stop the wheels from slipping.