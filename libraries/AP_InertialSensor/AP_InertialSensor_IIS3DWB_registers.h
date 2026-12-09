#ifndef AP_INERTIALSENSOR_IIS3DWB_REGISTERS_H
#define AP_INERTIALSENSOR_IIS3DWB_REGISTERS_H

#include <stdint.h>

/*==========================================================
 * IIS3DWB REGISTER MAP
 *==========================================================*/

/* Device configuration registers */

#define IIS3DWB_REG_PIN_CTRL              0x02

/* FIFO configuration registers */

#define IIS3DWB_REG_FIFO_CTRL1            0x07
#define IIS3DWB_REG_FIFO_CTRL2            0x08
#define IIS3DWB_REG_FIFO_CTRL3            0x09
#define IIS3DWB_REG_FIFO_CTRL4            0x0A

#define IIS3DWB_REG_COUNTER_BDR_REG1      0x0B
#define IIS3DWB_REG_COUNTER_BDR_REG2      0x0C

/* Interrupt configuration registers */

#define IIS3DWB_REG_INT1_CTRL             0x0D
#define IIS3DWB_REG_INT2_CTRL             0x0E

/* Identification register */

#define IIS3DWB_REG_WHO_AM_I              0x0F

/* Accelerometer control registers */

#define IIS3DWB_REG_CTRL1_XL              0x10
#define IIS3DWB_REG_CTRL3_C               0x12
#define IIS3DWB_REG_CTRL4_C               0x13
#define IIS3DWB_REG_CTRL5_C               0x14
#define IIS3DWB_REG_CTRL6_C               0x15
#define IIS3DWB_REG_CTRL7_C               0x16
#define IIS3DWB_REG_CTRL8_XL              0x17
#define IIS3DWB_REG_CTRL10_C              0x19

/* Interrupt source registers */

#define IIS3DWB_REG_ALL_INT_SRC           0x1A
#define IIS3DWB_REG_WAKE_UP_SRC           0x1B

/* Status register */

#define IIS3DWB_REG_STATUS_REG            0x1E

/* Temperature output registers */

#define IIS3DWB_REG_OUT_TEMP_L            0x20
#define IIS3DWB_REG_OUT_TEMP_H            0x21

/* Accelerometer output registers */

#define IIS3DWB_REG_OUTX_L_A              0x28
#define IIS3DWB_REG_OUTX_H_A              0x29

#define IIS3DWB_REG_OUTY_L_A              0x2A
#define IIS3DWB_REG_OUTY_H_A              0x2B

#define IIS3DWB_REG_OUTZ_L_A              0x2C
#define IIS3DWB_REG_OUTZ_H_A              0x2D

/* FIFO status registers */

#define IIS3DWB_REG_FIFO_STATUS1          0x3A
#define IIS3DWB_REG_FIFO_STATUS2          0x3B

/* Timestamp registers */

#define IIS3DWB_REG_TIMESTAMP0            0x40
#define IIS3DWB_REG_TIMESTAMP1            0x41
#define IIS3DWB_REG_TIMESTAMP2            0x42
#define IIS3DWB_REG_TIMESTAMP3            0x43

/* Embedded interrupt configuration */

#define IIS3DWB_REG_SLOPE_EN              0x56
#define IIS3DWB_REG_INTERRUPTS_EN         0x58

#define IIS3DWB_REG_WAKE_UP_THS            0x5B
#define IIS3DWB_REG_WAKE_UP_DUR            0x5C

#define IIS3DWB_REG_MD1_CFG                0x5E
#define IIS3DWB_REG_MD2_CFG                0x5F

/* Internal frequency register */

#define IIS3DWB_REG_INTERNAL_FREQ_FINE     0x63

/* User offset registers */

#define IIS3DWB_REG_X_OFS_USR              0x73
#define IIS3DWB_REG_Y_OFS_USR              0x74
#define IIS3DWB_REG_Z_OFS_USR              0x75

/* FIFO data output registers */

#define IIS3DWB_REG_FIFO_DATA_OUT_TAG      0x78

#define IIS3DWB_REG_FIFO_DATA_OUT_X_L      0x79
#define IIS3DWB_REG_FIFO_DATA_OUT_X_H      0x7A

#define IIS3DWB_REG_FIFO_DATA_OUT_Y_L      0x7B
#define IIS3DWB_REG_FIFO_DATA_OUT_Y_H      0x7C

#define IIS3DWB_REG_FIFO_DATA_OUT_Z_L      0x7D
#define IIS3DWB_REG_FIFO_DATA_OUT_Z_H      0x7E


/*==========================================================
 * DEVICE IDENTIFICATION
 *==========================================================*/

#define IIS3DWB_DEVICE_ID_VALUE            0x7B


/*==========================================================
 * CTRL1_XL REGISTER (0x10)
 *
 * Bits 7:5 = XL_EN
 * Bits 4   = Reserved
 * Bits 3:2 = FS_XL
 * Bits 1:0 = Reserved
 *==========================================================*/

/* Accelerometer enable field */

#define IIS3DWB_CTRL1_XL_EN_POS            5U
#define IIS3DWB_CTRL1_XL_EN_MASK           0xE0U

#define IIS3DWB_XL_ODR_POWER_DOWN          0x00U
#define IIS3DWB_XL_ODR_26K7_HZ             0x05U

/* Full-scale selection */

#define IIS3DWB_CTRL1_FS_XL_POS            2U
#define IIS3DWB_CTRL1_FS_XL_MASK           0x0CU

#define IIS3DWB_FS_2G                      0x00U
#define IIS3DWB_FS_16G                     0x01U
#define IIS3DWB_FS_4G                      0x02U
#define IIS3DWB_FS_8G                      0x03U


/*==========================================================
 * CTRL3_C REGISTER (0x12)
 *==========================================================*/

#define IIS3DWB_CTRL3_BOOT                 (1U << 7)
#define IIS3DWB_CTRL3_BDU                  (1U << 6)
#define IIS3DWB_CTRL3_H_LACTIVE            (1U << 5)
#define IIS3DWB_CTRL3_PP_OD                (1U << 4)
#define IIS3DWB_CTRL3_SIM                  (1U << 3)
#define IIS3DWB_CTRL3_IF_INC               (1U << 2)
#define IIS3DWB_CTRL3_SW_RESET             (1U << 0)

/* Common configuration */

#define IIS3DWB_CTRL3_BDU_ENABLE           IIS3DWB_CTRL3_BDU
#define IIS3DWB_CTRL3_IF_INC_ENABLE        IIS3DWB_CTRL3_IF_INC

#define IIS3DWB_CTRL3_DEFAULT_CONFIG       \
    (IIS3DWB_CTRL3_BDU | IIS3DWB_CTRL3_IF_INC)


/*==========================================================
 * CTRL6_C REGISTER (0x15)
 *==========================================================*/

#define IIS3DWB_CTRL6_USR_OFF_W_POS        4U
#define IIS3DWB_CTRL6_USR_OFF_W_MASK       (1U << 4)

#define IIS3DWB_CTRL6_XL_AXIS_SEL_MASK     0x03U


/*==========================================================
 * CTRL7_C REGISTER (0x16)
 *==========================================================*/

#define IIS3DWB_CTRL7_USR_OFF_ON_OUT       (1U << 4)


/*==========================================================
 * CTRL10_C REGISTER (0x19)
 *==========================================================*/

#define IIS3DWB_CTRL10_TIMESTAMP_EN        (1U << 5)


/*==========================================================
 * STATUS_REG REGISTER (0x1E)
 *==========================================================*/

#define IIS3DWB_STATUS_XLDA                (1U << 0)
#define IIS3DWB_STATUS_TDA                 (1U << 2)


/*==========================================================
 * FIFO_STATUS1 REGISTER (0x3A)
 *==========================================================*/

#define IIS3DWB_FIFO_STATUS1_DIFF_FIFO_MASK 0xFFU


/*==========================================================
 * FIFO_STATUS2 REGISTER (0x3B)
 *==========================================================*/

#define IIS3DWB_FIFO_STATUS2_DIFF_FIFO_MASK 0x0FU
#define IIS3DWB_FIFO_STATUS2_FIFO_WTM      (1U << 7)
#define IIS3DWB_FIFO_STATUS2_FIFO_OVR      (1U << 6)
#define IIS3DWB_FIFO_STATUS2_FIFO_FULL     (1U << 5)
#define IIS3DWB_FIFO_STATUS2_FIFO_EMPTY    (1U << 4)


/*==========================================================
 * FIFO CONTROL DEFINITIONS
 *==========================================================*/

#define IIS3DWB_FIFO_CTRL1_WTM_MASK        0xFFU
#define IIS3DWB_FIFO_CTRL2_WTM_MASK        0x0FU


/*==========================================================
 * SPI COMMUNICATION DEFINITIONS
 *==========================================================*/

#define IIS3DWB_SPI_READ                   0x80U
#define IIS3DWB_SPI_WRITE                  0x00U

#define IIS3DWB_SPI_AUTO_INCREMENT         0x40U


/*==========================================================
 * ACCELERATION SENSITIVITY
 *
 * Values expressed in g/LSB
 *==========================================================*/

#define IIS3DWB_SENSITIVITY_2G             0.000061f
#define IIS3DWB_SENSITIVITY_4G             0.000122f
#define IIS3DWB_SENSITIVITY_8G             0.000244f
#define IIS3DWB_SENSITIVITY_16G            0.000488f


/*==========================================================
 * TEMPERATURE CONVERSION
 *==========================================================*/

#define IIS3DWB_TEMP_SENSITIVITY           256.0f
#define IIS3DWB_TEMP_OFFSET                25.0f
#define IIS3DWB_FIFO_MODE_BYPASS       0x00U
#define IIS3DWB_FIFO_MODE_FIFO         0x01U
#define IIS3DWB_FIFO_MODE_CONTINUOUS   0x06U

#define IIS3DWB_FIFO_XL_BATCH_26667HZ  0x0AU

#define IIS3DWB_FIFO_WATERMARK_DEFAULT 32U

/* FIFO STATUS FLAGS */

#define IIS3DWB_FIFO_WTM_FLAG          (1U << 7)
#define IIS3DWB_FIFO_OVR_FLAG          (1U << 6)
#define IIS3DWB_FIFO_FULL_FLAG         (1U << 5)
#define IIS3DWB_FIFO_OVR_LATCHED       (1U << 3)

#define IIS3DWB_FIFO_DIFF_HIGH_MASK    0x03U

/* INT1 FIFO interrupt configuration */

#define IIS3DWB_INT1_FIFO_TH       (1U << 3)
#define IIS3DWB_INT1_FIFO_FULL     (1U << 5)
#define IIS3DWB_INT1_FIFO_OVR      (1U << 4)


#endif /* AP_INERTIALSENSOR_IIS3DWB_REGISTERS_H */
