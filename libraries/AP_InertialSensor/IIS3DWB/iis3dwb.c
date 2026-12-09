#include "iis3dwb.h"

/*==========================================================
 * READ ONE SENSOR REGISTER
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadRegister(
    IIS3DWB_t *dev,
    uint8_t reg,
    uint8_t *data)
{
    HAL_StatusTypeDef status;

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (data == NULL))
    {
        return IIS3DWB_ERROR;
    }

    status = IIS3DWB_Port_Read(
        dev->port,
        reg,
        data,
        1
    );

    if (status != HAL_OK)
    {
        return IIS3DWB_ERROR;
    }

    return IIS3DWB_OK;
}


/*==========================================================
 * WRITE ONE SENSOR REGISTER
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_WriteRegister(
    IIS3DWB_t *dev,
    uint8_t reg,
    uint8_t data)
{
    HAL_StatusTypeDef status;

    if ((dev == NULL) ||
        (dev->port == NULL))
    {
        return IIS3DWB_ERROR;
    }

    status = IIS3DWB_Port_Write(
        dev->port,
        reg,
        &data,
        1
    );

    if (status != HAL_OK)
    {
        return IIS3DWB_ERROR;
    }

    return IIS3DWB_OK;
}

/*==========================================================
 * READ MULTIPLE SENSOR REGISTERS
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadRegisters(
    IIS3DWB_t *dev,
    uint8_t reg,
    uint8_t *data,
    uint16_t len)
{
    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (data == NULL) ||
        (len == 0U))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_Port_Read(
            dev->port,
            reg,
            data,
            len) != HAL_OK)
    {
        return IIS3DWB_ERROR;
    }

    return IIS3DWB_OK;
}


/*==========================================================
 * WRITE MULTIPLE SENSOR REGISTERS
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_WriteRegisters(
    IIS3DWB_t *dev,
    uint8_t reg,
    const uint8_t *data,
    uint16_t len)
{
    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (data == NULL) ||
        (len == 0U))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_Port_Write(
            dev->port,
            reg,
            data,
            len) != HAL_OK)
    {
        return IIS3DWB_ERROR;
    }

    return IIS3DWB_OK;
}


/*==========================================================
 * READ SENSOR STATUS REGISTER
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadStatus(
    IIS3DWB_t *dev,
    uint8_t *status)
{
    return IIS3DWB_ReadRegister(
        dev,
        IIS3DWB_REG_STATUS_REG,
        status
    );
}


/*==========================================================
 * READ WHO_AM_I REGISTER
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadID(
    IIS3DWB_t *dev,
    uint8_t *id)
{
    return IIS3DWB_ReadRegister(
        dev,
        IIS3DWB_REG_WHO_AM_I,
        id
    );
}


/*==========================================================
 * VERIFY CONNECTED SENSOR
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_CheckDevice(
    IIS3DWB_t *dev)
{
    uint8_t id = 0;

    if ((dev == NULL) || (dev->port == NULL))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_ReadID(dev, &id) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    dev->device_id = id;

    if (id != IIS3DWB_DEVICE_ID_VALUE)
    {
        return IIS3DWB_ID_ERROR;
    }

    return IIS3DWB_OK;
}


/*==========================================================
 * INITIALIZE IIS3DWB SENSOR
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_Init(
    IIS3DWB_t *dev,
    IIS3DWB_Range_t range)
{
    uint8_t ctrl_value;

    if ((dev == NULL) ||
        (dev->port == NULL))
    {
        return IIS3DWB_ERROR;
    }

    if ((range != IIS3DWB_2G) &&
        (range != IIS3DWB_16G) &&
        (range != IIS3DWB_4G) &&
        (range != IIS3DWB_8G))
    {
        return IIS3DWB_ERROR;
    }

    /* Verify sensor identity */

    if (IIS3DWB_CheckDevice(dev) != IIS3DWB_OK)
    {
        return IIS3DWB_ID_ERROR;
    }

    /* Enable BDU and register auto-increment */

    if (IIS3DWB_WriteRegister(
            dev,
            IIS3DWB_REG_CTRL3_C,
            IIS3DWB_CTRL3_DEFAULT_CONFIG) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    /* Configure accelerometer ODR and full scale */

    ctrl_value =
        (IIS3DWB_XL_ODR_26K7_HZ << IIS3DWB_CTRL1_XL_EN_POS) |
        ((uint8_t)range << IIS3DWB_CTRL1_FS_XL_POS);

    if (IIS3DWB_WriteRegister(
            dev,
            IIS3DWB_REG_CTRL1_XL,
            ctrl_value) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    dev->range = range;

    /* Configure sensitivity */

    switch (range)
    {
        case IIS3DWB_2G:
            dev->sensitivity = IIS3DWB_SENSITIVITY_2G;
            break;

        case IIS3DWB_16G:
            dev->sensitivity = IIS3DWB_SENSITIVITY_16G;
            break;

        case IIS3DWB_4G:
            dev->sensitivity = IIS3DWB_SENSITIVITY_4G;
            break;

        case IIS3DWB_8G:
            dev->sensitivity = IIS3DWB_SENSITIVITY_8G;
            break;

        default:
            return IIS3DWB_ERROR;
    }

    IIS3DWB_Port_Delay(10);

    return IIS3DWB_OK;
}


/*==========================================================
 * READ RAW ACCELERATION DATA
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadRaw(
    IIS3DWB_t *dev,
    IIS3DWB_RawData_t *data)
{
    uint8_t buffer[6];

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (data == NULL))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_Port_Read(
            dev->port,
            IIS3DWB_REG_OUTX_L_A,
            buffer,
            6) != HAL_OK)
    {
        return IIS3DWB_ERROR;
    }

    /* Convert received bytes into signed 16-bit values */

    data->x = (int16_t)(
        ((uint16_t)buffer[1] << 8) | buffer[0]
    );

    data->y = (int16_t)(
        ((uint16_t)buffer[3] << 8) | buffer[2]
    );

    data->z = (int16_t)(
        ((uint16_t)buffer[5] << 8) | buffer[4]
    );

    return IIS3DWB_OK;
}


/*==========================================================
 * CONVERT RAW DATA INTO ACCELERATION (g)
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadAcceleration(
    IIS3DWB_t *dev,
    IIS3DWB_Acceleration_t *data)
{
    IIS3DWB_RawData_t raw;

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (data == NULL))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_ReadRaw(dev, &raw) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    data->x = raw.x * dev->sensitivity;
    data->y = raw.y * dev->sensitivity;
    data->z = raw.z * dev->sensitivity;

    return IIS3DWB_OK;
}
/*==========================================================
 * READ SENSOR TEMPERATURE
 * Output unit: degrees Celsius
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_ReadTemperature(
    IIS3DWB_t *dev,
    float *temperature)
{
    uint8_t buffer[2];
    uint8_t status;
    int16_t raw_temperature;

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (temperature == NULL))
    {
        return IIS3DWB_ERROR;
    }

    /* Check temperature data availability */

    if (IIS3DWB_ReadStatus(dev, &status) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    if ((status & IIS3DWB_STATUS_TDA) == 0)
    {
        return IIS3DWB_TIMEOUT;
    }

    /* Read temperature output registers */
    /* Enable FIFO watermark interrupt on INT1 */

    IIS3DWB_Status_t IIS3DWB_FIFO_EnableWatermarkInterrupt(
        IIS3DWB_t *dev)
    {
        if ((dev == NULL) || (dev->port == NULL))
        {
            return IIS3DWB_ERROR;
        }

        return IIS3DWB_WriteRegister(
            dev,
            IIS3DWB_REG_INT1_CTRL,
            IIS3DWB_INT1_FIFO_TH
        );
    }


    /* Disable FIFO interrupts on INT1 */

    IIS3DWB_Status_t IIS3DWB_FIFO_DisableInterrupt(
        IIS3DWB_t *dev)
    {
        if ((dev == NULL) || (dev->port == NULL))
        {
            return IIS3DWB_ERROR;
        }

        return IIS3DWB_WriteRegister(
            dev,
            IIS3DWB_REG_INT1_CTRL,
            0x00U
        );
    }

    if (IIS3DWB_ReadRegisters(
            dev,
            IIS3DWB_REG_OUT_TEMP_L,
            buffer,
            2) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    /* Combine low and high bytes */

    raw_temperature = (int16_t)(
        ((uint16_t)buffer[1] << 8) | buffer[0]
    );

    /* Convert raw temperature to Celsius */

    *temperature =
        ((float)raw_temperature / IIS3DWB_TEMP_SENSITIVITY)
        + IIS3DWB_TEMP_OFFSET;

    return IIS3DWB_OK;
}
/*==========================================================
 * INITIALIZE FIFO
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_FIFO_Init(
    IIS3DWB_t *dev,
    uint16_t watermark)
{
    uint8_t ctrl2;

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (watermark == 0U) ||
        (watermark > 511U))
    {
        return IIS3DWB_ERROR;
    }

    /* Enter bypass mode to reset FIFO */

    if (IIS3DWB_WriteRegister(
            dev,
            IIS3DWB_REG_FIFO_CTRL4,
			0x00U) != IIS3DWB_OK)
            {
        return IIS3DWB_ERROR;
    }

    /* Configure watermark low 8 bits */

        if (IIS3DWB_WriteRegister(
                dev,
                IIS3DWB_REG_FIFO_CTRL1,
                (uint8_t)(watermark & 0xFFU)) != IIS3DWB_OK)
        {
            return IIS3DWB_ERROR;
        }

        /* Configure watermark ninth bit; STOP_ON_WTM remains disabled */

        ctrl2 = (uint8_t)((watermark >> 8U) & 0x01U);

        if (IIS3DWB_WriteRegister(
                dev,
                IIS3DWB_REG_FIFO_CTRL2,
                ctrl2) != IIS3DWB_OK)
        {
            return IIS3DWB_ERROR;
        }

        /* Accelerometer batching at 26.667 kHz */

        if (IIS3DWB_WriteRegister(
                dev,
                IIS3DWB_REG_FIFO_CTRL3,
                0x0AU) != IIS3DWB_OK)
        {
            return IIS3DWB_ERROR;
        }

        /* Continuous FIFO mode */

        if (IIS3DWB_WriteRegister(
                dev,
                IIS3DWB_REG_FIFO_CTRL4,
                0x06U) != IIS3DWB_OK)
        {
            return IIS3DWB_ERROR;
        }

        return IIS3DWB_OK;
    }

/*==========================================================
 * GET FIFO SAMPLE COUNT
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_FIFO_GetSampleCount(
    IIS3DWB_t *dev,
    uint16_t *count)
{
    uint8_t status[2];

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (count == NULL))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_ReadRegisters(
            dev,
            IIS3DWB_REG_FIFO_STATUS1,
            status,
            2U) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    *count = (uint16_t)status[0] |
             ((uint16_t)(status[1] & 0x03U) << 8);

    return IIS3DWB_OK;
}


/*==========================================================
 * READ ONE FIFO SAMPLE
 *==========================================================*/
IIS3DWB_Status_t IIS3DWB_FIFO_ReadSample(
    IIS3DWB_t *dev,
    IIS3DWB_FIFO_Sample_t *sample)
{
    uint8_t buffer[7];
    uint16_t count;

    if ((dev == NULL) ||
        (dev->port == NULL) ||
        (sample == NULL))
    {
        return IIS3DWB_ERROR;
    }

    if (IIS3DWB_FIFO_GetSampleCount(dev, &count) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    if (count == 0U)
    {
        return IIS3DWB_TIMEOUT;
    }

    if (IIS3DWB_ReadRegisters(
            dev,
            IIS3DWB_REG_FIFO_DATA_OUT_TAG,
            buffer,
            7U) != IIS3DWB_OK)
    {
        return IIS3DWB_ERROR;
    }

    sample->tag = buffer[0];

    sample->x = (int16_t)(
        ((uint16_t)buffer[2] << 8U) | buffer[1]);

    sample->y = (int16_t)(
        ((uint16_t)buffer[4] << 8U) | buffer[3]);

    sample->z = (int16_t)(
        ((uint16_t)buffer[6] << 8U) | buffer[5]);

    return IIS3DWB_OK;
}
/*==========================================================
 * STOP FIFO
 *==========================================================*/

IIS3DWB_Status_t IIS3DWB_FIFO_Stop(IIS3DWB_t *dev)
{
    if ((dev == NULL) || (dev->port == NULL))
    {
        return IIS3DWB_ERROR;
    }

    return IIS3DWB_WriteRegister(
        dev,
        IIS3DWB_REG_FIFO_CTRL4,
        IIS3DWB_FIFO_MODE_BYPASS
    );
}
