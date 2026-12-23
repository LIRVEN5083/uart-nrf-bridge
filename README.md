# UART-NRF Bridge

**Low-latency UART-to-2.4 GHz wireless bridge based on Arduino Nano and NRF24L01+ PA/LNA.**

A lightweight embedded firmware project that forwards fixed-size binary control packets from a host PC to an NRF24L01+ radio transceiver.

Designed for real-time input transmission — gamepads, keyboards, mice, and other control devices — with minimal protocol overhead and predictable latency.

<p align="center">
  <img src="https://github.com/user-attachments/assets/c5e3cfb8-c46f-464c-8f7a-810339c75cc2"
       width="48%"
       alt="UART-NRF Bridge — Module 1">
  <img src="https://github.com/user-attachments/assets/95e3c21a-617f-45ff-810a-12119131aad2"
       width="48%"
       alt="UART-NRF Bridge — Module 2">
</p>


<p align="center">
  <b>Arduino Nano v3 · ATmega328P · NRF24L01+ PA/LNA</b>
</p>

---

## Features

- **Low-latency transmission** — direct forwarding of 8-byte binary packets.
- **UART communication** — 115200 baud, 8N1.
- **Wireless communication** — NRF24L01+ operating in the 2.4 GHz ISM band.
- **Fixed-size protocol** — predictable 8-byte payload with XOR checksum.
- **Runtime channel switching** — change the radio channel without reflashing.
- **Connection diagnostics** — UART PING/PONG commands with radio initialization status.
- **Minimal overhead** — automatic acknowledgements and retransmissions disabled.

## Hardware

| Component | Specification |
|---|---|
| Microcontroller | Arduino Nano v3 |
| MCU | ATmega328P |
| Clock speed | 16 MHz |
| SRAM | 2 KB |
| Flash | 32 KB (approximately 30 KB available for application) |
| Radio transceiver | NRF24L01+ PA/LNA |
| Radio interface | SPI |
| Host interface | UART |
| UART baud rate | 115200 |
| Radio data rate | 1 Mbps |
| Payload size | 8 bytes |

### Hardware connections

The NRF24L01+ PA/LNA module is connected through an external power adapter with a 5V-to-3.3V voltage regulator.

| NRF24L01+ / Adapter | Arduino Nano v3 | Description |
|---|---|---|
| CE | D9 | Chip Enable |
| CSN | D10 | SPI Chip Select |
| MOSI | D11 | SPI MOSI |
| MISO | D12 | SPI MISO |
| SCK | D13 | SPI Clock |
| IRQ | Not connected | Not used |
| VCC | 5V | Adapter power input |
| GND | GND | Common ground |
| Status LED | D4 | Optional external LED |

> **Important:** D13 is reserved for SPI SCK. Do not use the built-in LED (`LED_BUILTIN`) for status indication.

The external status LED on D4 should be connected through a 220–330 Ω current-limiting resistor.

## Radio Configuration

The transmitter and receiver must use identical radio configuration parameters.

| Parameter | Value |
|---|---|
| RF module | NRF24L01+ PA/LNA |
| Pipe address | `RC_01` |
| Default channel | `108` |
| Center frequency | 2508 MHz |
| Available channels | 0–125 |
| Payload size | 8 bytes |
| Data rate | `RF24_1MBPS` |
| PA level | `RF24_PA_MAX` |
| Auto-ACK | Disabled |
| Retransmissions | Disabled |

**Latency-oriented configuration:**

```cpp
radio.setAutoAck(false);
radio.setRetries(0, 0);
radio.setPayloadSize(8);
radio.setDataRate(RF24_1MBPS);
radio.setPALevel(RF24_PA_MAX);
radio.setChannel(108);
```

Disabling automatic acknowledgements and retransmissions reduces protocol overhead but removes link-layer delivery confirmation. Packet delivery is therefore not guaranteed.


## Communication Protocol

### UART Configuration

| Parameter | Value |
|---|---|
| Baud rate | 115200 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Frame size |

### Packet Structure (`ControlPacket`)

All packets are fixed at **8 bytes** (`#pragma pack(push, 1)`).

| Byte | Field | Type | Description |
| :--- | :--- | :--- | :--- |
| `0` | `header1` | `uint8_t` | Start byte 1 (`0x55`) |
| `1` | `header2` | `uint8_t` | Start byte 2 (`0xAA`) |
| `2` | `type` | `uint8_t` | Command / packet type |
| `3` | `leftX` | `uint8_t` | Left stick X (`0..255`) or status byte |
| `4` | `leftY` | `uint8_t` | Left stick Y (`0..255`) |
| `5` | `rightX` | `uint8_t` | Right stick X (`0..255`) or RF channel (`0..125`) |
| `6` | `rightY` | `uint8_t` | Right stick Y (`0..255`) |
| `7` | `checksum` | `uint8_t` | Bitwise XOR of bytes `0..6` |

### Command Codes

| Code | Name | Direction | Description |
| :--- | :--- | :--- | :--- |
| `0x01` | `CMD_PING` | PC → Nano | Link check request |
| `0x02` | `CMD_PONG` | Nano → PC | Link check response (`leftX = 0x01` if NRF24 initialized, `0x00` otherwise) |
| `0x03` | `CMD_SET_FREQ` | PC → Nano | Switch RF channel at runtime (`rightX` = channel `0..125`) |
| `0x10` | `DATA_STICKS` | PC → Nano | Control frame forwarded directly over NRF24L01+ |

## Build & Upload

Built with [PlatformIO](https://platformio.org):

```bash
# Build firmware
pio run

# Upload to Arduino Nano v3 (ATmega328P old bootloader, 57600 baud)
pio run --target upload
