#ifndef IIS3DWB_H
#define IIS3DWB_H

#include <stdint.h>
#include <stddef.h>

#include "iis3dwb_port.h"
#include "iis3dwb_reg.h"

/*==========================================================
 * DRIVER STATUS
 *==========================================================*/

typedef enum
{
    IIS3DWB_OK = 0,
    IIS3DWB_ERROR,
    IIS3DWB_INVALID_ID,
    IIS3DWB_ID_ERROR,
    IIS3DWB_TIMEOUT

} IIS3DWB_Status_t;


/*==========================================================
 * ACCELEROMETER FULL-SCALE RANGE
 *==========================================================*/

typedef enum
{
    IIS3DWB_2G = 0,
    IIS3DWB_16G = 1,
    IIS3DWB_4G = 2,
    IIS3DWB_8G = 3

} IIS3DWB_Range_t;


typedef struct
{
    uint8_t tag;
    int16_t x;
    int16_t y;
    int16_t z;
} IIS3DWB_FIFO_Sample_t;

/*==========================================================
 * DEVICE HANDLE
 *==========================================================*/

typedef struct
{
    IIS3DWB_Port_t *port;

    uint8_t device_id;

    IIS3DWB_Range_t range;

    float sensitivity;

} IIS3DWB_t;


/*==========================================================
 * RAW ACCELERATION DATA
 *==========================================================*/

typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;

} IIS3DWB_RawData_t;


/*==========================================================
 * CONVERTED ACCELERATION DATA (g)
 *==========================================================*/

typedef struct
{
    float x;
    float y;
    float z;

} IIS3DWB_Acceleration_t;


/*==========================================================
 * SINGLE REGISTER OPERATIONS
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadRegister(
    IIS3DWB_t *dev,
    uint8_t reg,
    uint8_t *data
);

IIS3DWB_Status_t IIS3DWB_WriteRegister(
    IIS3DWB_t *dev,
    uint8_t reg,
    uint8_t data
);


/*==========================================================
 * MULTIPLE REGISTER OPERATIONS
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadRegisters(
    IIS3DWB_t *dev,
    uint8_t reg,
    uint8_t *data,
    uint16_t len
);

IIS3DWB_Status_t IIS3DWB_WriteRegisters(
    IIS3DWB_t *dev,
    uint8_t reg,
    const uint8_t *data,
    uint16_t len
);


/*==========================================================
 * DEVICE IDENTIFICATION
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadID(
    IIS3DWB_t *dev,
    uint8_t *id
);

IIS3DWB_Status_t IIS3DWB_CheckDevice(
    IIS3DWB_t *dev
);


/*==========================================================
 * SENSOR INITIALIZATION
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_Init(
    IIS3DWB_t *dev,
    IIS3DWB_Range_t range
);


/*==========================================================
 * SENSOR STATUS
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadStatus(
    IIS3DWB_t *dev,
    uint8_t *status
);

IIS3DWB_Status_t IIS3DWB_IsDataReady(
    IIS3DWB_t *dev,
    uint8_t *ready
);


/*==========================================================
 * ACCELERATION DATA ACQUISITION
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadRaw(
    IIS3DWB_t *dev,
    IIS3DWB_RawData_t *data
);

IIS3DWB_Status_t IIS3DWB_ReadAcceleration(
    IIS3DWB_t *dev,
    IIS3DWB_Acceleration_t *data
);

IIS3DWB_Status_t IIS3DWB_ReadTemperature(
    IIS3DWB_t *dev,
    float *temperature
);

/* FIFO functions */

IIS3DWB_Status_t IIS3DWB_FIFO_Init(
    IIS3DWB_t *dev,
    uint16_t watermark
);

IIS3DWB_Status_t IIS3DWB_FIFO_GetSampleCount(
    IIS3DWB_t *dev,
    uint16_t *count
);

IIS3DWB_Status_t IIS3DWB_FIFO_ReadSample(
    IIS3DWB_t *dev,
    IIS3DWB_FIFO_Sample_t *sample
);

IIS3DWB_Status_t IIS3DWB_FIFO_Stop(
    IIS3DWB_t *dev
);
IIS3DWB_Status_t IIS3DWB_FIFO_EnableWatermarkInterrupt(
    IIS3DWB_t *dev
);

IIS3DWB_Status_t IIS3DWB_FIFO_DisableInterrupt(
    IIS3DWB_t *dev
);
#endif /* IIS3DWB_H */
