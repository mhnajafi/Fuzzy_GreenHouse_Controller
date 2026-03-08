# Fuzzy Greenhouse Controller

This project implements an intelligent environmental control system for a greenhouse using Fuzzy Logic. It runs on an STM32 microcontroller and regulates parameters like temperature and humidity to maintain optimal growing conditions.

## Project Structure

The project is organized efficiently to separate documentation, libraries, and the main firmware.

- **MCU Code/**: Contains the firmware and logic implementation.
  - **1/Fuzzy_Controller/**: The main STM32CubeIDE project.
    - **Core/Src/main.c**: The entry point and main loop of the application.
  - **Fuzzy Lib/**: A custom C library implementing Fuzzy Logic operations.
    - `fuzzy.c`: Implementation of fuzzy operators like intersection (MIN/Product), union, etc.
    - `fuzzy.h`: Header file redefining types and function prototypes.
  - **Sht85 Lib/**: Driver code for the SHT85 temperature and humidity sensor.

- **Documents/**:
  - `MembershipFunctions.xlsx`: likely defines the fuzzy sets (inputs: e.g., "Cold", "Hot"; outputs: e.g., "Fan Speed High").
  - `Report.pdf`/`.docx`: Detailed project documentation or academic report explaining the control strategy.

## Key Features

- **Fuzzy Logic Control**: Unlike simple on/off controllers, this system uses fuzzy sets to make smooth adjustments to actuators (fans, heaters, irrigation).
- **Custom Fuzzy Library**: Includes a lightweight C implementation (`fuzzy.c`) for embedded systems, capable of handling triangular norms and other fuzzy operators.
- **Sensor Integration**: Reads environmental data from high-precision sensors like the SHT85.

## Usage

1. **Hardware Setup**:
   - STM32 Microcontroller (Project configured for a specific STM32 series, check `.ioc` file).
   - SHT85 Sensor connected via I2C.
   - Actuators (Relays, PWM drivers) connected to output pins.

2. **Firmware**:
   - Open `MCU Code/1/Fuzzy_Controller/Fuzzy_Controller.ioc` in STM32CubeIDE to view pin settings.
   - Build and upload the code using the IDE.

3. **Tuning**:
   - Modify `MembershipFunctions.xlsx` to adjust the logic rules.
   - Update `fuzzy.c` or main application logic if new rules need to be coded.

## Gallery

![Fuzzy Inputs](Pictures/Inputs.png)
![Fuzzy Outputs](Pictures/Outputs.png)

