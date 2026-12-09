# IIS3DWB Accelerometer Driver Integration for ArduPilot

### Development of a Custom SPI-Based IIS3DWB Accelerometer Driver and Integration into ArduPilot Firmware on STM32H743 (HWH7)

![Platform](https://img.shields.io/badge/Platform-STM32H743-blue)
![Firmware](https://img.shields.io/badge/Firmware-ArduPilot-orange)
![Interface](https://img.shields.io/badge/Interface-SPI-green)
![Language](https://img.shields.io/badge/Language-C%20%7C%20C%2B%2B-blue)
![Status](https://img.shields.io/badge/Integration-Build%20Verified-success)
![Hardware Testing](https://img.shields.io/badge/Hardware%20Validation-Pending-yellow)

---

## 1. Project Overview

This project focuses on developing a custom device driver for the **STMicroelectronics IIS3DWB high-bandwidth, 3-axis digital accelerometer** and integrating it into the ArduPilot open-source flight-controller firmware.

The primary objective is to extend ArduPilot's existing inertial sensor architecture to support an additional accelerometer through its SPI communication interface.

The development process covers:

- Sensor datasheet and register-level analysis.
- Standalone embedded C driver development.
- STM32 HAL-based SPI communication architecture.
- PC-based driver testing using simulated sensor registers.
- Development of a native ArduPilot C++ sensor backend.
- Integration with ArduPilot's inertial sensor detection mechanism.
- HWH7 hardware configuration.
- Firmware compilation and verification.
- Git-based version control and GitHub publication.

The integration is designed for the HWH7 hardware configuration based on the STM32H743 platform.

**Current achievement:** The IIS3DWB backend has been integrated into the ArduPilot source tree, the HWH7 Copter firmware compiles successfully, and the implementation has been published in this repository.

Physical sensor communication and flight-controller validation remain pending.

---

## 2. Target Sensor

**Sensor:** STMicroelectronics IIS3DWB

The IIS3DWB is a high-bandwidth, low-noise, 3-axis digital MEMS accelerometer designed for vibration monitoring and high-frequency acceleration measurement.

### Sensor specifications

| Parameter | Specification |
|---|---|
| Manufacturer | STMicroelectronics |
| Model | IIS3DWB |
| Sensor type | 3-axis accelerometer |
| Communication | SPI |
| Output data rate | Up to 26.7 kHz |
| Measurement ranges | ±2g, ±4g, ±8g, ±16g |
| Maximum bandwidth | Up to 6 kHz |
| WHO_AM_I register | 0x0F |
| Expected device ID | 0x7B |
| Output registers | 0x28–0x2D |
| Sensor axes | X, Y, Z |

**Note:** The current ArduPilot backend is configured for 1 kHz sample-rate registration. The sensor's maximum output data rate has not been implemented or validated in this integration.

---

## 3. Development Architecture

The project was developed using a layered driver architecture.

```text
                  IIS3DWB SENSOR
                         |
                         |
                    SPI INTERFACE
                         |
                         |
                  STM32H743 MCU
                         |
                         |
                 STM32 HAL INTERFACE
                         |
                         |
                 STANDALONE C DRIVER
                         |
                         |
                 PC-BASED MOCK TESTING
                         |
                         |
                  ARDUPILOT FIRMWARE
                         |
                         |
               AP_InertialSensor MANAGER
                         |
                         |
              IIS3DWB C++ BACKEND
                         |
                         |
                  AP_HAL SPI DEVICE
                         |
                         |
                SENSOR PROBE SYSTEM
                         |
                         |
                   HWH7 HWDEF
                         |
                         |
                ARDUCOPTER FIRMWARE
```

The implementation separates sensor-specific register operations from platform-specific communication and flight-controller integration.

---

## 4. Project Development Stages

### Stage 1 – Sensor Datasheet and Register Analysis

The IIS3DWB datasheet was studied to understand its communication protocol, register map, measurement configuration and output data format.

Important registers identified:

| Register | Address | Function |
|---|---:|---|
| WHO_AM_I | 0x0F | Device identification |
| CTRL1_XL | 0x10 | Accelerometer configuration |
| CTRL3_C | 0x12 | Communication configuration |
| STATUS_REG | 0x1E | Sensor status |
| OUTX_L_A | 0x28 | X-axis output |
| OUTX_H_A | 0x29 | X-axis output |
| OUTY_L_A | 0x2A | Y-axis output |
| OUTY_H_A | 0x2B | Y-axis output |
| OUTZ_L_A | 0x2C | Z-axis output |
| OUTZ_H_A | 0x2D | Z-axis output |

The expected WHO_AM_I response was identified as `0x7B`.

### Stage 2 – Standalone C Driver Development

A standalone C driver was developed independently of ArduPilot.

The driver architecture separates:

- Sensor register definitions.
- Sensor initialization.
- Register read/write operations.
- SPI communication abstraction.
- Platform-specific communication implementation.
- Raw acceleration acquisition.
- Measurement conversion.

The initial implementation targeted STM32H743 using STM32 HAL.

### Stage 3 – PC-Based Driver Testing

Since physical sensor hardware and ST-LINK debugging equipment were unavailable, a simulated testing environment was developed.

The test environment used:

- MSYS2 UCRT64.
- GCC compiler.
- Mock sensor register array.
- Simulated SPI read/write operations.
- PC-specific platform interface.

The WHO_AM_I register was simulated to return `0x7B`.

Test output:

```text
Starting PC-based IIS3DWB driver test

Driver ReadID Status: 0
WHO_AM_I Register: 0x7B

PASS: Driver successfully read simulated sensor ID

PC test execution finished.
```

This verified the standalone driver's simulated register communication and sensor identification logic.

It does not establish physical SPI communication.

### Stage 4 – ArduPilot Architecture Investigation

Existing ArduPilot inertial sensor backends were examined to understand the internal sensor integration architecture.

The following components were investigated:

- AP_InertialSensor.
- AP_HAL.
- SPI device abstraction.
- Sensor probing.
- Accelerometer registration.
- Raw sample processing.
- Sensor rotation and correction.

Important APIs studied and used include:

```cpp
get_accel_instance()
register_accel()
read_registers()
write_register()
_rotate_and_correct_accel()
_notify_new_accel_raw_sample()
update_accel()
```

### Stage 5 – Native ArduPilot Backend Development

A dedicated C++ backend was developed for the IIS3DWB.

The backend handles:

1. SPI device access through AP_HAL.
2. Sensor identification using WHO_AM_I.
3. Sensor initialization.
4. Accelerometer register configuration.
5. Reading six bytes of acceleration output.
6. Converting raw values into physical acceleration units.
7. Applying ArduPilot's accelerometer rotation and correction mechanisms.
8. Registering the accelerometer with AP_InertialSensor.
9. Passing acquired measurements into the existing inertial sensor system.

### Stage 6 – Sensor Detection Integration

The IIS3DWB backend was added to the ArduPilot inertial sensor source architecture.

The main integration point is:

```text
libraries/AP_InertialSensor/AP_InertialSensor.cpp
```

The backend header was included, and the existing sensor probe mechanism was used to register the new driver.

### Stage 7 – HWH7 Hardware Configuration

The HWH7 hardware definition was modified to declare the IIS3DWB SPI device and its sensor probe configuration.

Configuration:

```text
PC4 IIS3DWB_CS CS

SPIDEV iis3dwb SPI1 DEVID3 IIS3DWB_CS MODE3 1*MHZ 10*MHZ

IMU IIS3DWB SPI:iis3dwb ROTATION_NONE
```

Configuration details:

| Parameter | Value |
|---|---|
| MCU platform | STM32H743 |
| Board configuration | HWH7 |
| SPI peripheral | SPI1 |
| Chip-select | PC4 |
| SPI mode | MODE3 |
| Initial SPI frequency | 1 MHz |
| Maximum configured SPI frequency | 10 MHz |
| Sensor rotation | ROTATION_NONE |

These settings are software configuration values and require verification against the actual hardware wiring.

---

## 5. Repository Structure

The integration files are organized within the ArduPilot source tree.

```text
ardupilot/
│
├── libraries/
│   │
│   ├── AP_HAL_ChibiOS/
│   │   └── hwdef/
│   │       └── HWH7/
│   │           └── hwdef.dat
│   │
│   └── AP_InertialSensor/
│       │
│       ├── AP_InertialSensor.cpp
│       │
│       ├── AP_InertialSensor_IIS3DWB.cpp
│       │
│       ├── AP_InertialSensor_IIS3DWB.h
│       │
│       ├── AP_InertialSensor_IIS3DWB_registers.h
│       │
│       └── IIS3DWB/
│           ├── iis3dwb.c
│           └── iis3dwb.h
│
└── build/
    └── HWH7/
```

### Important source files

| File | Description |
|---|---|
| `AP_InertialSensor_IIS3DWB.cpp` | Native IIS3DWB backend implementation |
| `AP_InertialSensor_IIS3DWB.h` | Backend class declarations |
| `AP_InertialSensor_IIS3DWB_registers.h` | Sensor register definitions |
| `IIS3DWB/iis3dwb.c` | Standalone sensor driver source |
| `IIS3DWB/iis3dwb.h` | Standalone driver declarations |
| `AP_InertialSensor.cpp` | Integration into sensor management |
| `hwdef.dat` | HWH7 SPI and sensor configuration |

---

## 6. Software and Development Tools

The following software was used during development.

| Software | Purpose |
|---|---|
| STM32CubeIDE | STM32 embedded firmware development |
| STM32CubeMX | MCU peripheral and pin configuration |
| Visual Studio Code | Source code editing |
| WSL2 Ubuntu | Linux-based ArduPilot development |
| MSYS2 UCRT64 | Windows-native C development and testing |
| GCC | C compiler and PC-based driver testing |
| ARM GCC | Embedded ARM compilation toolchain |
| Git | Source code version control |
| GitHub | Source code hosting |
| ArduPilot Waf | Firmware configuration and build system |

---

## 7. Build Instructions

### Prerequisites

- Ubuntu or WSL2 Ubuntu.
- Git.
- Python development dependencies.
- ArduPilot build dependencies.
- ArduPilot source code.
- Appropriate ARM GCC toolchain.

### Step 1 – Clone ArduPilot

```bash
git clone https://github.com/ArduPilot/ardupilot.git
```

```bash
cd ardupilot
```

### Step 2 – Initialize submodules

```bash
git submodule update --init --recursive
```

### Step 3 – Configure the HWH7 board

```bash
./waf configure --board HWH7
```

### Step 4 – Compile ArduCopter

```bash
./waf copter
```

### Step 5 – Check generated hardware configuration

```bash
grep -n "IIS3DWB" build/HWH7/hwdef.h
```

This can be used to inspect the generated IIS3DWB hardware definitions and probe registration.

---

## 8. Compilation Verification

The HWH7 ArduCopter firmware compilation completed successfully.

Build command:

```bash
./waf copter
```

Build result:

```text
'copter' finished successfully
```

The generated hardware configuration was inspected to verify:

- IIS3DWB SPI device definition.
- Chip-select pin configuration.
- Sensor probe registration.
- Inclusion of the IIS3DWB backend in the generated probe list.

This confirms successful software integration and firmware compilation.

It does not confirm that the physical sensor has been detected or initialized.

---

## 9. Features Implemented

- [x] IIS3DWB datasheet analysis.
- [x] Sensor register definitions.
- [x] Standalone C driver development.
- [x] SPI communication abstraction.
- [x] Sensor identification logic.
- [x] Accelerometer initialization configuration.
- [x] Raw acceleration acquisition implementation.
- [x] Acceleration unit conversion.
- [x] PC-based mock register testing.
- [x] Native ArduPilot C++ backend.
- [x] AP_HAL SPI device integration.
- [x] ArduPilot accelerometer registration.
- [x] Sensor probe integration.
- [x] HWH7 hardware definition changes.
- [x] HWH7 ArduCopter firmware compilation.
- [x] Git branch creation.
- [x] GitHub publication.

---

## 10. Excluded Features and Pending Work

The following features were excluded from the current implementation or remain unverified.

| Feature | Current status |
|---|---|
| Physical IIS3DWB hardware testing | Pending |
| Actual SPI communication verification | Pending |
| Physical WHO_AM_I verification | Pending |
| FIFO-based acquisition | Excluded |
| DMA-based SPI communication | Excluded |
| Data-ready interrupt implementation | Pending |
| High-rate acquisition validation | Pending |
| Real-time vibration measurement validation | Pending |
| Flight-controller testing | Pending |
| Flight testing | Pending |

### FIFO

FIFO-based acquisition was excluded from the current implementation. The current backend uses direct register-based acquisition.

### DMA

DMA-based SPI communication was not implemented. The current integration uses the existing AP_HAL SPI device interface.

### Interrupt-driven acquisition

A complete data-ready interrupt-driven acquisition mechanism was not implemented or validated.

### Physical hardware validation

The integration has not yet been tested with the physical IIS3DWB sensor connected to the target flight-controller hardware.

---

## 11. Future Development

The following improvements are planned for future versions:

1. Validate physical SPI communication with the IIS3DWB.
2. Verify sensor identification and initialization on hardware.
3. Validate X, Y and Z acceleration measurements.
4. Implement data-ready interrupt handling.
5. Investigate FIFO-based acquisition.
6. Investigate DMA-based SPI transfers.
7. Evaluate higher sample-rate acquisition.
8. Perform vibration measurement and noise analysis.
9. Verify sensor orientation and calibration.
10. Conduct flight-controller-level validation.

---

## 12. GitHub Repository and Branch

**Repository:**

[DRIVER_INTEGRATION_IIS3DWB_ARDUPILOT_STM32H7411](https://github.com/harishmaduraimani/DRIVER_INTEGRATION_IIS3DWB_ARDUPILOT_STM32H7411)

**Development branch:**

`iis3dwb-driver`

The integration was published to the personal GitHub repository using Git.

---

## 13. Technical Skills and Concepts Demonstrated

This project involved practical work in:

- Embedded C programming.
- Embedded C++ programming.
- STM32 microcontroller development.
- SPI communication.
- Sensor register-level programming.
- MEMS accelerometer interfacing.
- Hardware Abstraction Layers.
- Sensor data acquisition.
- Physical unit conversion.
- Mock-based software testing.
- Firmware architecture.
- ArduPilot IMU backend development.
- Sensor probing and registration.
- Hardware definition configuration.
- Linux-based embedded development.
- GCC compilation.
- Waf build system.
- Git version control.
- GitHub repository management.

---

## 14. References

- [ST IIS3DWB Official Datasheet](https://www.st.com/resource/en/datasheet/iis3dwb.pdf)
- [ST IIS3DWB Application Note](https://www.st.com/resource/en/application_note/an5444-iis3dwb-ultrawide-bandwidth-lownoise-3axis-digital-vibration-sensor-stmicroelectronics.pdf)
- [ArduPilot Developer Documentation](https://ardupilot.org/dev/)
- [ArduPilot Source Repository](https://github.com/ArduPilot/ardupilot)
- [STM32 Development Tools](https://www.st.com/en/development-tools/stm32cubeide.html)

---

## 15. Project Conclusion

This project demonstrates the development of a custom sensor driver and its integration into an established open-source flight-controller firmware architecture.

Starting from register-level sensor analysis, the work progressed through standalone driver development, simulated testing, native C++ backend implementation, sensor detection integration, hardware configuration and successful firmware compilation.

The result is a build-verified IIS3DWB accelerometer integration for the ArduPilot HWH7 configuration.

The next development milestone is physical hardware validation, followed by improvements to acquisition performance, interrupt handling and FIFO support.

**The project establishes a foundation for integrating additional custom sensors into embedded flight-controller firmware using a structured driver-development approach.**


# ArduPilot Project

[![Discord](https://img.shields.io/discord/674039678562861068.svg)](https://ardupilot.org/discord)

[![Test Copter](https://github.com/ArduPilot/ardupilot/workflows/test%20copter/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_sitl_copter.yml) [![Test Plane](https://github.com/ArduPilot/ardupilot/workflows/test%20plane/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_sitl_plane.yml) [![Test Rover](https://github.com/ArduPilot/ardupilot/workflows/test%20rover/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_sitl_rover.yml) [![Test Sub](https://github.com/ArduPilot/ardupilot/workflows/test%20sub/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_sitl_sub.yml) [![Test Tracker](https://github.com/ArduPilot/ardupilot/workflows/test%20tracker/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_sitl_tracker.yml)

[![Test AP_Periph](https://github.com/ArduPilot/ardupilot/workflows/test%20ap_periph/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_sitl_periph.yml) [![Test Chibios](https://github.com/ArduPilot/ardupilot/workflows/test%20chibios/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_chibios.yml) [![Test Linux SBC](https://github.com/ArduPilot/ardupilot/workflows/test%20Linux%20SBC/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_linux_sbc.yml) [![Test Replay](https://github.com/ArduPilot/ardupilot/workflows/test%20replay/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_replay.yml)

[![Test Unit Tests](https://github.com/ArduPilot/ardupilot/workflows/test%20unit%20tests%20and%20sitl%20building/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_unit_tests.yml)[![test size](https://github.com/ArduPilot/ardupilot/actions/workflows/test_size.yml/badge.svg)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_size.yml)

[![Test Environment Setup](https://github.com/ArduPilot/ardupilot/actions/workflows/test_environment.yml/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_environment.yml)

[![Cygwin Build](https://github.com/ArduPilot/ardupilot/actions/workflows/cygwin_build.yml/badge.svg)](https://github.com/ArduPilot/ardupilot/actions/workflows/cygwin_build.yml) [![Macos Build](https://github.com/ArduPilot/ardupilot/actions/workflows/macos_build.yml/badge.svg)](https://github.com/ArduPilot/ardupilot/actions/workflows/macos_build.yml)

[![Coverity Scan Build Status](https://scan.coverity.com/projects/5331/badge.svg)](https://scan.coverity.com/projects/ardupilot-ardupilot)

[![Test Coverage](https://github.com/ArduPilot/ardupilot/actions/workflows/test_coverage.yml/badge.svg?branch=master)](https://github.com/ArduPilot/ardupilot/actions/workflows/test_coverage.yml)

[![Autotest Status](https://autotest.ardupilot.org/autotest-badge.svg)](https://autotest.ardupilot.org/)

[![OpenSSF Best Practices](https://www.bestpractices.dev/projects/10598/badge)](https://www.bestpractices.dev/projects/10598)

ArduPilot is the most advanced, full-featured, and reliable open source autopilot software available.
It has been under development since 2010 by a diverse team of professional engineers, computer scientists, and community contributors.
Our autopilot software is capable of controlling almost any vehicle system imaginable, from conventional airplanes, quad planes, multi-rotors, and helicopters to rovers, boats, balance bots, and even submarines.
It is continually being expanded to provide support for new emerging vehicle types.

## The ArduPilot project is made up of

- ArduCopter: [code](https://github.com/ArduPilot/ardupilot/tree/master/ArduCopter), [wiki](https://ardupilot.org/copter/index.html)

- ArduPlane: [code](https://github.com/ArduPilot/ardupilot/tree/master/ArduPlane), [wiki](https://ardupilot.org/plane/index.html)

- Rover: [code](https://github.com/ArduPilot/ardupilot/tree/master/Rover), [wiki](https://ardupilot.org/rover/index.html)

- ArduSub : [code](https://github.com/ArduPilot/ardupilot/tree/master/ArduSub), [wiki](http://ardusub.com/)

- Antenna Tracker : [code](https://github.com/ArduPilot/ardupilot/tree/master/AntennaTracker), [wiki](https://ardupilot.org/antennatracker/index.html)

## User Support & Discussion Forums

- Support Forum: <https://discuss.ardupilot.org/>

- Community Site: <https://ardupilot.org>

## Developer Information

- Github repository: <https://github.com/ArduPilot/ardupilot>

- Main developer wiki: <https://ardupilot.org/dev/>

- Developer discussion: <https://discuss.ardupilot.org>

- Developer chat: <https://discord.com/channels/ardupilot>

## Top Contributors

- [Flight code contributors](https://github.com/ArduPilot/ardupilot/graphs/contributors)
- [Wiki contributors](https://github.com/ArduPilot/ardupilot_wiki/graphs/contributors)
- [Most active support forum users](https://discuss.ardupilot.org/u?order=post_count&period=quarterly)
- [Partners who contribute financially](https://ardupilot.org/about/Partners)

## How To Get Involved

- The ArduPilot project is open source and we encourage participation and code contributions: [guidelines for contributors to the ardupilot codebase](https://ardupilot.org/dev/docs/contributing.html)

- We have an active group of Beta Testers to help us improve our code: [release procedures](https://ardupilot.org/dev/docs/release-procedures.html)

- Desired Enhancements and Bugs can be posted to the [issues list](https://github.com/ArduPilot/ardupilot/issues).

- Help other users with log analysis in the [support forums](https://discuss.ardupilot.org/)

- Improve the wiki and chat with other [wiki editors on Discord #documentation](https://discord.com/channels/ardupilot)

- Contact the developers on one of the [communication channels](https://ardupilot.org/copter/docs/common-contact-us.html)

## License

The ArduPilot project is licensed under the GNU General Public
License, version 3 or (at your option) any later version
(SPDX identifier `GPL-3.0-or-later`).

- [Overview of license](https://ardupilot.org/dev/docs/license-gplv3.html)

- [Full Text](https://github.com/ArduPilot/ardupilot/blob/master/COPYING.txt)

## Maintainers

ArduPilot is comprised of several parts, vehicles and boards. The list below
contains the people that regularly contribute to the project and are responsible
for reviewing patches on their specific area.

- [Andrew Tridgell](https://github.com/tridge):
  - ***Vehicle***: Plane, AntennaTracker
  - ***Board***: Pixhawk, Pixhawk2, PixRacer
- [Francisco Ferreira](https://github.com/oxinarf):
  - ***Bug Master***
- [Grant Morphett](https://github.com/gmorph):
  - ***Vehicle***: Rover
- [Willian Galvani](https://github.com/williangalvani):
  - ***Vehicle***: Sub
  - ***Board***: Navigator
- [Michael du Breuil](https://github.com/WickedShell):
  - ***Subsystem***: Batteries
  - ***Subsystem***: GPS
  - ***Subsystem***: Scripting
- [Peter Barker](https://github.com/peterbarker):
  - ***Subsystem***: DataFlash, Tools
- [Randy Mackay](https://github.com/rmackay9):
  - ***Vehicle***: Copter, Rover, AntennaTracker
- [Siddharth Purohit](https://github.com/bugobliterator):
  - ***Subsystem***: CAN, Compass
  - ***Board***: Cube*
- [Tom Pittenger](https://github.com/magicrub):
  - ***Vehicle***: Plane
- [Bill Geyer](https://github.com/bnsgeyer):
  - ***Vehicle***: TradHeli
- [Emile Castelnuovo](https://github.com/emilecastelnuovo):
  - ***Board***: VRBrain
- [Georgii Staroselskii](https://github.com/staroselskii):
  - ***Board***: NavIO
- [Gustavo José de Sousa](https://github.com/guludo):
  - ***Subsystem***: Build system
- [Julien Beraud](https://github.com/jberaud):
  - ***Board***: Bebop & Bebop 2
- [Leonard Hall](https://github.com/lthall):
  - ***Subsystem***: Copter attitude control and navigation
- [Matt Lawrence](https://github.com/Pedals2Paddles):
  - ***Vehicle***: 3DR Solo & Solo based vehicles
- [Matthias Badaire](https://github.com/badzz):
  - ***Subsystem***: FRSky
- [Mirko Denecke](https://github.com/mirkix):
  - ***Board***: BBBmini, BeagleBone Blue, PocketPilot
- [Paul Riseborough](https://github.com/priseborough):
  - ***Subsystem***: AP_NavEKF2
  - ***Subsystem***: AP_NavEKF3
- [Víctor Mayoral Vilches](https://github.com/vmayoral):
  - ***Board***: PXF, Erle-Brain 2, PXFmini
- [Amilcar Lucas](https://github.com/amilcarlucas):
  - ***Subsystem***: Marvelmind
- [Samuel Tabor](https://github.com/samuelctabor):
  - ***Subsystem***: Soaring/Gliding
- [Henry Wurzburg](https://github.com/Hwurzburg):
  - ***Subsystem***: OSD
  - ***Site***: Wiki
- [Peter Hall](https://github.com/IamPete1):
  - ***Vehicle***: Tailsitters
  - ***Vehicle***: Sailboat
  - ***Subsystem***: Scripting
- [Andy Piper](https://github.com/andyp1per):
  - ***Subsystem***: Crossfire
  - ***Subsystem***: ESC
  - ***Subsystem***: OSD
  - ***Subsystem***: SmartAudio
- [Alessandro Apostoli](https://github.com/yaapu):
  - ***Subsystem***: Telemetry
  - ***Subsystem***: OSD
- [Rishabh Singh](https://github.com/rishabsingh3003):
  - ***Subsystem***: Avoidance/Proximity
- [David Bussenschutt](https://github.com/davidbuzz):
  - ***Subsystem***: ESP32,AP_HAL_ESP32
- [Charles Villard](https://github.com/Silvanosky):
  - ***Subsystem***: ESP32,AP_HAL_ESP32
