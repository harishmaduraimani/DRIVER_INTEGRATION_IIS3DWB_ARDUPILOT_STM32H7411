#pragma once

#include <AP_HAL/AP_HAL.h>
#include <AP_HAL/SPIDevice.h>

#include "AP_InertialSensor.h"
#include "AP_InertialSensor_Backend.h"

class AP_InertialSensor_IIS3DWB : public AP_InertialSensor_Backend {
public:

    static AP_InertialSensor_Backend *probe(
        AP_InertialSensor &imu,
        AP_HAL::OwnPtr<AP_HAL::SPIDevice> dev,
        enum Rotation rotation = ROTATION_NONE
    );

    void start() override;
    bool update() override;

private:

    AP_InertialSensor_IIS3DWB(
        AP_InertialSensor &imu,
        AP_HAL::OwnPtr<AP_HAL::SPIDevice> dev,
        enum Rotation rotation
    );

    bool init();
    bool hardware_init();

    bool read_registers(uint8_t reg, uint8_t *data, uint8_t len);
    bool write_register(uint8_t reg, uint8_t value);
    bool read_accel(Vector3f &accel);

    AP_HAL::OwnPtr<AP_HAL::SPIDevice> _dev;

    enum Rotation _rotation;

    float _accel_scale;
    uint16_t _sample_rate;
    uint32_t _dev_id;

    uint8_t accel_instance;
};