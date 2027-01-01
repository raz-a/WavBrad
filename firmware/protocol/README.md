# Protocol

This directory defines the SPI signals and the controller state packet in [controller_state.h](controller_state.h).

## SPI signals

The SPI master only sends. The SPI slave only receives.

| Signal | Direction | Description |
|---|---|---|
| SCK | Master → slave | Serial clock |
| MOSI | Master → slave | Serial data |
| CS | Master → slave | Chip select, active low |

MISO is not used.

| Setting | Value |
|---|---|
| SPI mode | 0 (`CPOL = 0`, `CPHA = 0`): SCK idles low, data is sampled on the rising edge |
| Frame size | 8 bits |
| Bit order | MSB first |
| SCK frequency | 1 to 4 MHz |

## Framing

- CS goes low, exactly 8 bytes are sent, then CS goes high. CS stays low for the whole packet.
- CS stays high between packets. A packet is never cut short or split across two CS assertions.
- CS is high whenever the master is not sending a packet, including while it is starting up or resetting.
- A packet is sent each time there is a new controller state, at least once per millisecond.

## Packet

Each packet is the 8 bytes of `ControllerState` in struct order, with no header, length or checksum.

| Byte | Field |
|---|---|
| 0 | `AnalogStickX` |
| 1 | `AnalogStickY` |
| 2 | `CStickX` |
| 3 | `CStickY` |
| 4 | `LButtonAnalog` |
| 5 | `RButtonAnalog` |
| 6 | `Buttons` |
| 7 | `Dpad` |

`Dpad` bits 4 to 7 are reserved and sent as 0.
