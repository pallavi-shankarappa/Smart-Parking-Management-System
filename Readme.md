# Smart Parking Management System

A C++ and Arduino-based Smart Parking Management System that monitors parking slot availability using IR sensors and displays real-time parking information on a 16×2 I2C LCD and Serial Monitor.

## Project Overview

The system uses four IR sensors to detect vehicles in individual parking slots. It automatically calculates the number of available and occupied slots and updates the dashboard.

## Features

- Real-time vehicle detection using IR sensors
- Individual parking slot monitoring
- Automatic available and occupied slot counting
- LCD display for parking status
- Serial Monitor dashboard
- Sensor reading stabilization using debouncing

## Technologies Used

- C++
- Arduino Uno (ATmega328P)
- IR Obstacle Sensors
- 16×2 I2C LCD
- Arduino IDE

## Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| IR Sensors | 4 |
| 16×2 I2C LCD | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Circuit Connections

| Component | Arduino Pin |
|---|---|
| IR Sensor 1 OUT | D2 |
| IR Sensor 2 OUT | D3 |
| IR Sensor 3 OUT | D4 |
| IR Sensor 4 OUT | D5 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC | 5V |
| LCD GND | GND |

All components must share a common ground.

## Project Structure

```text
Smart-Parking-Management-System/
│
├── SmartParkingSystem/
│   └── SmartParkingSystem.ino
│
├── images/
│   ├── circuit-diagram.png
│   ├── hardware-setup.jpg
│   └── lcd-output.jpg
│
├── README.md
│
└── LICENSE
```

## Installation and Setup

1. Install Arduino IDE.
2. Connect the Arduino Uno to your computer.
3. Connect the four IR sensors and I2C LCD according to the circuit diagram.
4. Install the `LiquidCrystal_I2C` library using Arduino Library Manager.
5. Open `SmartParkingSystem.ino`.
6. Select Arduino Uno and the correct COM port.
7. Upload the program.
8. Open Serial Monitor and select 9600 baud.

## Expected Output

```text
SMART PARKING SYSTEM

Parking Slot 1 : OCCUPIED
Parking Slot 2 : AVAILABLE
Parking Slot 3 : OCCUPIED
Parking Slot 4 : AVAILABLE

Total Parking Slots : 4
Available Slots     : 2
Occupied Slots      : 2
```

LCD Display:

```text
Free:2 Occ:2
1:O 2:F 3:O 4:F
```

## Future Enhancements

- Add ESP32 Wi-Fi connectivity.
- Develop a web-based parking dashboard.
- Store parking history in a database.
- Add automatic vehicle entry and exit barriers.
- Implement parking fee calculation.

## Author

Pallavi S.

## License

This project is licensed under the MIT License. See the LICENSE file for details.

<img width="1600" height="1204" alt="image" src="https://github.com/user-attachments/assets/85636191-2f5e-4f69-8af6-764332d24dfc" />
<img width="1600" height="1204" alt="image" src="https://github.com/user-attachments/assets/3252a58c-a068-45f5-af11-e9290058a31d" />
<img width="1599" height="712" alt="image" src="https://github.com/user-attachments/assets/8012166b-2c86-4939-97a9-c8919026a6b5" />

**Live Demo**
https://drive.google.com/file/d/1l-0-WlM8sltsYYtRrw9K73BEgtMfFUi-/view?usp=drivesdk

