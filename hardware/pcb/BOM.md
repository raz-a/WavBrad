# WavBrad PCB bill of materials

Draft BOM for the finished WavBrad PCB. It currently covers only the STM32F042F6P6 USB side of the board. Reference designators are provisional until the schematic exists.

Passives are 0603 to keep hand assembly easy. Capacitors are X5R or X7R ceramic rated for at least 10 V.

## Integrated circuits

| Ref | Qty | Part | Package | Purpose | Source |
|---|---|---|---|---|---|
| U1 | 1 | STMicroelectronics STM32F042F6P6 | TSSOP-20 | USB HID microcontroller | [DigiKey 497-17344-ND](https://www.digikey.com/en/products/detail/stmicroelectronics/STM32F042F6P6/5268189) |
| U2 | 1 | Microchip MCP1700T-3302E/TT, 3.3 V 250 mA LDO | SOT-23-3 | USB 5 V to 3.3 V | [DigiKey](https://www.digikey.com/en/products/detail/microchip-technology/MCP1700T-3302E-TT/652676) |
| U3 | 1 | STMicroelectronics USBLC6-2SC6 | SOT-23-6 | ESD protection on USB `D+`, `D-` and `VBUS` | [DigiKey](https://www.digikey.com/en/products/detail/stmicroelectronics/USBLC6-2SC6/1040559) |

## Connectors

| Ref | Qty | Part | Package | Purpose | Source |
|---|---|---|---|---|---|
| J1 | 1 | GCT USB4105-GF-A, USB 2.0 Type-C receptacle | SMD, right angle | USB power and data | [DigiKey](https://www.digikey.com/en/products/detail/gct/USB4105-GF-A/11198441) |

## Resistors

| Ref | Qty | Value | Purpose |
|---|---|---|---|
| R1, R2 | 2 | 5.1 kΩ 1% | USB-C `CC1` and `CC2` to ground, so hosts supply 5 V |
| R3 | 1 | 10 kΩ | STM32 `BOOT0` pull-down, so it boots from flash |
| R4 | 1 | 10 kΩ | SPI CS (U1 `PA4`, pin 10) pull-up to 3.3 V, so CS stays high while the radio is unpowered, booting or resetting. See the [SPI framing](../../firmware/protocol/README.md#framing). |

## Capacitors

| Ref | Qty | Value | Purpose |
|---|---|---|---|
| C1 | 1 | 1 µF | U2 input |
| C2 | 1 | 1 µF | U2 output |
| C3 | 1 | 100 nF | U1 `VDD` (pin 16) decoupling |
| C4 | 1 | 4.7 µF | U1 `VDD` (pin 16) bulk |
| C5 | 1 | 10 nF | U1 `VDDA` (pin 5) decoupling |
| C6 | 1 | 1 µF | U1 `VDDA` (pin 5) bulk |
| C7 | 1 | 100 nF | U1 `NRST` (pin 4) to ground |

## Footprints with no part

- **SWD programming footprint** for U1 with `SWDIO`, `SWCLK`, `NRST`, 3.3 V and GND. A Tag-Connect TC2030 pad pattern needs no part on the board.

## Open questions

- **Passive part numbers:** choose specific manufacturer parts once the PCB assembler and its parts library are known.
