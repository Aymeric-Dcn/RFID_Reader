# RFID Attendance System

Embedded attendance tracking system based on RFID technology and an STM32 microcontroller.

This project was developed as an embedded systems project with the objective of designing a complete RFID-based identification system capable of reading student cards, processing attendance data, and communicating information through a wireless link.

> **Note about the repository**
>
> This repository contains the final version of the project. The initial development phase was carried out outside this Git repository, which is why the commit history only contains the final integration stage rather than the complete development process.
>
> The original project also included a FreeRTOS-based implementation. However, the FreeRTOS version is not included in this repository.

---

## Features

- RFID card reading for user identification
- STM32-based embedded firmware
- Wireless communication using LoRa
- Data processing and attendance management
- Hardware integration between sensors, communication modules, and microcontroller

---

## System Architecture

```
+----------------+
| RFID Card      |
+-------+--------+
        |
        v
+----------------+
| RFID Reader    |
+-------+--------+
        |
        v
+----------------+
| STM32 MCU      |
|                |
| - Card parsing |
| - Data logic   |
| - Communication|
+-------+--------+
        |
        v
+----------------+
| LoRa Module    |
+-------+--------+
        |
        v
+----------------+
| Attendance     |
| Database / PC  |
+----------------+
```

---

## Hardware

- STM32 microcontroller board
- RFID reader module
- RFID cards
- LoRa communication module
- Custom electronic connections and peripherals

---

## Software

### Embedded firmware

Developed in C using STM32 tools.

Main tasks:
- Peripheral configuration
- RFID communication handling
- Data processing
- Wireless transmission

### RTOS version (not included)

A FreeRTOS implementation was also developed during the project.

The RTOS architecture separated functionalities into independent tasks such as:

- RFID acquisition task
- Communication task
- Data processing task
- System management task

This improved modularity and allowed better management of concurrent operations.

---

## Skills demonstrated

- Embedded C programming
- STM32 firmware development
- Peripheral communication protocols
- RFID systems
- LoRa wireless communication
- Hardware/software integration
- Real-time embedded concepts with FreeRTOS

---

## Project context

Academic embedded systems project carried out during my engineering studies in Embedded Systems and Microelectronics.

The project allowed the application of concepts related to microcontrollers, communication interfaces, wireless systems, and real-time programming.
