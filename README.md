# Water Level Indicator

A water level monitoring system for tanks that provides real-time water level readings and alerts.

## Features

- Real-time ultrasonic water level monitoring
- ESP32 DevKit V1 controller
- Visual level indicators from 10% through 100%
- LCD status display
- Buzzer and low/high water-level alerts
- Arduino IoT Cloud integration
- PlatformIO firmware build and GitHub Actions CI/CD

## Current Release

- Release: [v1.0.0](https://github.com/Hossam-Mamdouh/Water_Level_Indicator/releases/tag/v1.0.0)
- Firmware: `firmware.bin`
- ESP32 ELF: `firmware.elf`
- Bootloader: `bootloader.bin`
- Partition table: `partitions.bin`

## Hardware Requirements

- ESP32 DevKit V1
- Ultrasonic distance sensor
- LED indicators
- Buzzer
- I2C LCD display
- Power supply
- Optional I2C and indicator components shown in the PCB photos

## Installation

1. Connect the hardware components according to the circuit diagram
2. Install PlatformIO Core
3. Open the project and build the `esp32dev` environment:
   ```bash
   pio run -e esp32dev
   ```
4. Upload the firmware to the ESP32:
   ```bash
   pio run -e esp32dev -t upload
   ```
5. Power on the system
6. Calibrate the sensor if needed

## Usage

1. Place the sensor in the water container
2. Monitor the LED indicators for water level status
3. Check for alerts when water levels are critical

## PCB Views

### Top View

![Top PCB view](PCB_Photos/Top_View.png)

### Bottom View

![Bottom PCB view](PCB_Photos/Bottom_View.png)

## Author

Hossam Mamdouh

## Contributing

Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.

## License

This project is open source and available under the [MIT License](LICENSE).