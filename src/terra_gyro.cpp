#include "terra_gyro.h"

#include <Arduino.h>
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
#if defined(TERRA_ESP32S3) || defined(TERRA_ESP32)

    // ESP32 / ESP32-S3 allow custom I2C pins.
    const int SDA_PIN = 21;
    const int SCL_PIN = 47;

    Wire.begin(SDA_PIN, SCL_PIN);

#else

    // Arduino Nano uses its fixed hardware I2C pins.
    Wire.begin();

#endif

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

    gyro_x = gyro.gyro.x;
    gyro_y = gyro.gyro.y;
    gyro_z = gyro.gyro.z;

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
