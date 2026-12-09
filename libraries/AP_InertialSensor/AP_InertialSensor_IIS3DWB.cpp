#include "AP_InertialSensor_IIS3DWB.h"
#include "AP_InertialSensor_IIS3DWB_registers.h"

bool AP_InertialSensor_IIS3DWB::read_registers(
    uint8_t reg,
    uint8_t *data,
    uint8_t len)
{
    if (!_dev || data == nullptr || len == 0) {
        return false;
    }

    // Enable register address auto-increment for burst reads
    if (len > 1) {
        reg |= 0x40;
    }

    WITH_SEMAPHORE(_dev->get_semaphore());

    return _dev->read_registers(reg, data, len);
}


bool AP_InertialSensor_IIS3DWB::write_register(
    uint8_t reg,
    uint8_t value)
{
    if (!_dev) {
        return false;
    }

    WITH_SEMAPHORE(_dev->get_semaphore());

    return _dev->write_register(reg, value);
}
AP_InertialSensor_IIS3DWB::AP_InertialSensor_IIS3DWB(
    AP_InertialSensor &imu,
    AP_HAL::OwnPtr<AP_HAL::SPIDevice> dev,
    enum Rotation rotation)
    : AP_InertialSensor_Backend(imu),
      _dev(std::move(dev)),
      _rotation(rotation)
{
    _dev->set_read_flag(0x80);
}
AP_InertialSensor_Backend *AP_InertialSensor_IIS3DWB::probe(
    AP_InertialSensor &imu,
    AP_HAL::OwnPtr<AP_HAL::SPIDevice> dev,
    enum Rotation rotation)
{
    if (!dev) {
        return nullptr;
    }

    AP_InertialSensor_IIS3DWB *sensor =
        NEW_NOTHROW AP_InertialSensor_IIS3DWB(
            imu, std::move(dev), rotation);

    if (sensor == nullptr) {
        return nullptr;
    }

    if (!sensor->init()) {
        delete sensor;
        return nullptr;
    }

    return sensor;
}

bool AP_InertialSensor_IIS3DWB::init()
{
    uint8_t who_am_i = 0;

    // Verify sensor identity
    if (!read_registers(IIS3DWB_REG_WHO_AM_I, &who_am_i, 1)) {
        return false;
    }

    if (who_am_i != IIS3DWB_DEVICE_ID_VALUE) {
        return false;
    }

    // Configure IIS3DWB hardware
    if (!hardware_init()) {
        return false;
    }

    return true;
}
bool AP_InertialSensor_IIS3DWB::hardware_init()
{
    // Enable Block Data Update and register auto-increment
    if (!write_register(IIS3DWB_REG_CTRL3_C, 0x44)) {
        return false;
    }

    // Configure IIS3DWB:
    // ODR = 26.7 kHz
    // Full scale = +/- 2g
    if (!write_register(IIS3DWB_REG_CTRL1_XL, 0xA0)) {
        return false;
    }

    return true;
}
bool AP_InertialSensor_IIS3DWB::read_accel(Vector3f &accel)
{
    uint8_t buffer[6];

    // Read X, Y and Z acceleration registers
    if (!read_registers(IIS3DWB_REG_OUTX_L_A, buffer, 6)) {
        return false;
    }

    // Combine low and high bytes into signed 16-bit values
    int16_t raw_x = (int16_t)((buffer[1] << 8) | buffer[0]);
    int16_t raw_y = (int16_t)((buffer[3] << 8) | buffer[2]);
    int16_t raw_z = (int16_t)((buffer[5] << 8) | buffer[4]);

    // Convert raw values into m/s²
    accel.x = raw_x * IIS3DWB_SENSITIVITY_2G * GRAVITY_MSS;
    accel.y = raw_y * IIS3DWB_SENSITIVITY_2G * GRAVITY_MSS;
    accel.z = raw_z * IIS3DWB_SENSITIVITY_2G * GRAVITY_MSS;

    return true;
}
void AP_InertialSensor_IIS3DWB::start()
{
    // Get an available accelerometer instance
    if (!_imu.get_accel_instance(accel_instance)) {
        return;
    }

    // Initial polling backend rate
    _sample_rate = 1000;

    // Register IIS3DWB accelerometer
    if (!_imu.register_accel(
            accel_instance,
            _sample_rate,
            _dev->get_bus_id())) {
        return;
    }
}

bool AP_InertialSensor_IIS3DWB::update()
{
    Vector3f accel;

    if (!read_accel(accel)) {
        return false;
    }

    _notify_new_accel_raw_sample(
        accel_instance,
        accel,
        AP_HAL::micros64()
    );

    update_accel(accel_instance);

    return true;
}