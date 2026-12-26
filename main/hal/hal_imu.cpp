/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */
#include "hal.h"
#include <mooncake_log.h>
#include <bmi270_bmm150.h>
#include <array>

#ifndef BMI2_I2C_PRIM_ADDR
#define BMI2_I2C_PRIM_ADDR 0x68
#endif

static const std::string_view _tag        = "HAL-IMU";
static bmi270_bmm150_handle_t _imu_sensor = NULL;
static i2c_bus_device_handle_t _imu_device = NULL;  // For the values: they are read often.

// Both senses lie one after the other. The driver reads each of them with all else that it knows, after asking whether
// there is a new value, and at a quarter of this speed: 5 ms on the bus that the touch panel needs too, not 0.4.
constexpr uint8_t FirstValue       = 0x0C;  // BMI2_ACC_X_LSB_ADDR
constexpr uint32_t FastClock       = 400000;
constexpr float ValuesPerG         = 8192.0f;  // As the driver sets the ranges: 4 g and 2000 degrees per second.
constexpr float ValuesPerDegree    = 16.384f;

void Hal::imu_init()
{
    mclog::tagInfo(_tag, "init");

    bmi270_bmm150_config_t sensor_conf = {
        .i2c_addr        = BMI2_I2C_PRIM_ADDR,
        .config_file_ptr = NULL,
        // .mode            = BOSCH_ACCEL_AND_MAGN,
        .mode = BOSCH_ACCELEROMETER_ONLY,
    };

    if (bmi270_bmm150_sensor_create(_i2c_bus, &_imu_sensor, &sensor_conf) != ESP_OK) {
        mclog::tagError(_tag, "init failed");
        _imu_sensor = NULL;
        return;
    }
    _imu_device = i2c_bus_device_create(_i2c_bus, BMI2_I2C_PRIM_ADDR, FastClock);
}

void Hal::sample_imu()
{
    if (!_imu_device) return;

    std::array<uint8_t, 12> bytes;
    if (i2c_bus_read_bytes(_imu_device, FirstValue, bytes.size(), bytes.data()) != ESP_OK) return;
    const auto value = [&](int at) { return float(int16_t(bytes[2 * at] | bytes[2 * at + 1] << 8)); };

    // The sensor is turned by a quarter on the board.
    ImuData values;
    values.accelY = value(0) / ValuesPerG;
    values.accelX = value(1) / ValuesPerG;
    values.accelZ = value(2) / ValuesPerG;
    values.gyroY  = value(3) / ValuesPerDegree;
    values.gyroX  = value(4) / ValuesPerDegree;
    values.gyroZ  = value(5) / ValuesPerDegree;

    portENTER_CRITICAL(&_input_lock);
    _imu_data = values;
    portEXIT_CRITICAL(&_input_lock);
}
