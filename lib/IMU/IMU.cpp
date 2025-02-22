#include "IMU.h"

IMU::IMU(/* args */)
{
}

void IMU::Init(){
    while(!this->bno.begin()){
        Serial.println("Umm... no BNO055 detected... bummer");
        delay(1000);
    }
    this->bno.setExtCrystalUse(true);

    sensor_t sensor;
    this->bno.getSensor(&sensor);
#ifdef PRINT_DEBUG
    Serial.println("------------------------------------");
    Serial.print  ("Sensor:       "); Serial.println(sensor.name);
    Serial.print  ("Driver Ver:   "); Serial.println(sensor.version);
    Serial.print  ("Unique ID:    "); Serial.println(sensor.sensor_id);
    Serial.print  ("Max Value:    "); Serial.print(sensor.max_value); Serial.println(" xxx");
    Serial.print  ("Min Value:    "); Serial.print(sensor.min_value); Serial.println(" xxx");
    Serial.print  ("Resolution:   "); Serial.print(sensor.resolution); Serial.println(" xxx");
    Serial.println("------------------------------------");
    Serial.println("");
#endif
    delay(500);
}

XYZ IMU::GetAcceleration(){
    bool res = bno.getEvent(&imu_event, Adafruit_BNO055::VECTOR_ACCELEROMETER);

    float pos_x = imu_event.acceleration.x;
    float pos_y = imu_event.acceleration.y;
    float pos_z = imu_event.acceleration.z;

#ifdef PRINT_DEBUG
    /* Display the floating point data */
    Serial.print("X: ");
    Serial.print(pos_x, 4);
    Serial.print("\tY: ");
    Serial.print(pos_y, 4);
    Serial.print("\tZ: ");
    Serial.print(pos_z, 4);
    Serial.println("");
#endif

    return XYZ(pos_x, pos_y, pos_z);
}


XYZ IMU::GetOrientation(){
    bool res = bno.getEvent(&imu_event, Adafruit_BNO055::VECTOR_GYROSCOPE);

    float pos_x = imu_event.gyro.x;
    float pos_y = imu_event.gyro.y;
    float pos_z = imu_event.gyro.z;

#ifdef PRINT_DEBUG
    /* Display the floating point data */
    Serial.print("X: ");
    Serial.print(pos_x, 4);
    Serial.print("\tY: ");
    Serial.print(pos_y, 4);
    Serial.print("\tZ: ");
    Serial.print(pos_z, 4);
    Serial.println("");
#endif

    return XYZ(pos_x, pos_y, pos_z);
}

