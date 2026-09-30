# RFID Reader – STM32 + MFRC522

**Bare-metal RFID card reader on an STM32F072 (Nucleo), talking to an MFRC522 module over SPI.**
My part of a school project at Polytech Montpellier: an RFID attendance system built by a team of 7 students (students scan their ID card, attendance is sent over LoRa to the school's system).

> **My role:** the RFID reading part — the MFRC522 driver and the card identification sequence. The rest of the system (LoRa link, PCB, back-end, FreeRTOS integration) was done by other members of the team and is not in this repository.

---

## What the firmware does

1. Initializes the clock, a status LED, the user button and a UART console (USART2, 115200 baud).
2. Initializes the MFRC522 (SPI + control pins), resets it and checks the SPI link by reading its version register.
3. Runs a **state machine** that implements the ISO/IEC 14443-A card identification sequence:

| State | Step | Command |
|---|---|---|
| 0 | Look for a card in the RF field | `REQA` (0x26, 7-bit frame) |
| 1 | Anticollision, cascade level 1 | `0x93 0x20` |
| 2 | Select, cascade level 1 (+ CRC_A) | `0x93 0x70 …` |
| 3 | Anticollision, cascade level 2 (7-byte UIDs) | `0x95 0x20` |
| 4 | Select, cascade level 2 (+ CRC_A) | `0x95 0x70 …` |
| 5 | Print the card UID on the console | — |
| 6 | Wait until the card is removed, then start again | `REQA` polling |

- Supports **4-byte and 7-byte UIDs** (UID size read from the ATQA answer).
- **CRC_A** computed in software for the SELECT frames.
- Every exchange is logged on the UART console, which makes the protocol easy to follow and debug.

---

## Code structure

```
app/
  src/main.c        clock setup, init and the card identification state machine
  src/nfc.c         MFRC522 configuration and NFC_Transceive() (FIFO, commands, IRQ flags)
  src/crc.c         ISO 14443 CRC_A / CRC_B
bsp/
  src/mfrc522.c     low-level MFRC522 driver: GPIO + SPI setup, register read/write
  src/bsp.c         LED, push button, UART console
  src/delay.c       blocking delays
cmsis/              CMSIS device headers and startup code
```

All peripherals are configured **at register level** (RCC, GPIO, SPI, USART), without the ST HAL.

### Wiring (MFRC522 → Nucleo-F072RB)

| MFRC522 | STM32 |
|---|---|
| SCK / MISO / MOSI | PB3 / PB4 / PB5 (SPI1, AF0) |
| NSS (chip select) | PB8 |
| RST | PB9 |
| IRQ | PB10 |

---

## Build and run

1. Open the folder as a project in **STM32CubeIDE** (the `.project` / `.cproject` files are included).
2. Build and flash on a **Nucleo-F072RB**.
3. Open a serial terminal on the ST-Link virtual COM port at **115200 baud**.
4. Present an ISO 14443-A card (MIFARE, student card…): the console prints each step and the UID.

---

## Skills

Embedded C · STM32 register-level programming · SPI · UART · MFRC522 · ISO/IEC 14443-A (REQA, anticollision, SELECT, CRC_A) · state machines · teamwork on a 7-person project

---

## Author

**Aymeric Duchene**, engineering student in Electronics and Embedded Systems at Polytech Montpellier (France).
[LinkedIn](https://www.linkedin.com/in/aymeric-duchene) · [GitHub](https://github.com/Aymeric-Dcn)
