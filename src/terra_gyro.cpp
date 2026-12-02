#include "terra_gyro.h"

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

static Adafruit_MPU6050 mpu;

static float gyro_x = 0.0f;
static float gyro_y = 0.0f;
static float gyro_z = 0.0f;

static float accel_x = 0.0f;
static float accel_y = 0.0f;
static float accel_z = 0.0f;

bool terraGyroBegin()
{
    // Change these pins if your ESP32-S3 board uses different I2C pins.
    const int SDA_PIN = 21;
    const int SCL_PIN = 47;

    Wire.begin(SDA_PIN, SCL_PIN);

    if (!mpu.begin())
    {
        Serial.println("MPU6050 not detected!");
        return false;
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    Serial.println("MPU6050 gyro sensor ready!");

    return true;
}

void terraGyroUpdate()
{
    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t temp;

    mpu.getEvent(&accel, &gyro, &temp);

    // Gyroscope values are radians/second.
    gyro_x = gyro.gyro.x;
    gyro_y = gyro.gyro.y;
    gyro_z = gyro.gyro.z;

    // Accelerometer values are m/s².
    accel_x = accel.acceleration.x;
    accel_y = accel.acceleration.y;
    accel_z = accel.acceleration.z;
}

float terraGyroX()
{
    return gyro_x;
}

float terraGyroY()
{
    return gyro_y;
}

float terraGyroZ()
{
    return gyro_z;
}

float terraAccelX()
{
    return accel_x;
}

float terraAccelY()
{
    return accel_y;
}

float terraAccelZ()
{
    return accel_z;
}
