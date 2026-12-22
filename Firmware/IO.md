# LVA_FCM_2027_REV2: STM32H755IIT3 pin map and CubeMX configuration
 
Generated from the latest `LVA_FCM_2027_REV2.sch` (all 176 pads of U1 read from the schematic). Package LQFP176. Pin numbers are the pad numbers in your symbol.
 
## 1. CubeMX global settings
 
| Where in CubeMX | Setting |
|---|---|
| Board / MCU | STM32H755IIT3 (LQFP176). Dual core: put peripherals on the M7 unless you plan to use the M4 |
| System Core > PWR | **Supply source = LDO supply** (`PWR_LDO_SUPPLY`). Required: VDDSMPS and VFBSMPS are tied to GND on this board. Do this before any other clock/peripheral setup |
| System Core > RCC | HSE = **Crystal/Ceramic Resonator** (25 MHz crystal), LSE = **Crystal/Ceramic Resonator** (32.768 kHz) |
| System Core > SYS | Debug = **Serial Wire** (or **Trace Asynchronous Sw** if you want SWO on PB3). Timebase source: a TIM (not SysTick) if you use an RTOS |
| Clock Configuration | Input frequency HSE = **25 MHz**. Pick PLL settings for your target speed |
| Connectivity > I2C1 / I2C2 / I2C4 | I2C mode, **Fast Mode 400 kHz** (I2C2 carries the magnetometer, which tops out at 400 kHz) |
| Connectivity > QUADSPI | Mode **Bank1 with Quad SPI Lines**, Chip Select = Bank1 NCS (PB10). Flash Size = log2(bytes) - 1 for your NAND. Start with a low clock (20-40 MHz) and raise it once it works |
| Connectivity > SDMMC1 | Mode **SD 4 bits Wide bus**. Start at 25 MHz or less |
| Connectivity > SPI2 | **Full-Duplex Master**, 8 bit, MSB first, CPOL = Low, CPHA = 1 Edge (mode 0), baud <= 10 MHz, **NSS = Disable**. PB12 is a separate GPIO output |
| Connectivity > FDCAN1 | **Classic mode** (the SN65HVD230 transceiver is not CAN FD capable, max 1 Mbit/s) |
| Connectivity > USART1 | Asynchronous, 115200 8N1 |
| Analog > ADC3 | IN0 (PC2_C) and IN1 (PC3_C), single-ended. These two pins are ADC3-only. If you want them on ADC1 or ADC2, close the analog switches: `HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PC2, SYSCFG_SWITCH_PC2_CLOSED)` (same for PC3) |
| NVIC | Enable EXTI0 (RFM_INT). Enable SDMMC1 and DMA/MDMA interrupts if you use them |
 
## 2. Pins in use (configure these in CubeMX)
 
| Pin # | Pin | Net / goes to | CubeMX signal | GPIO settings | Notes |
|---:|---|---|---|---|---|
| 2 | PE3 | `VOUT_SHORT` | GPIO_Input | Input, No pull (R11 4.7k pull-up on board). Label `VOUT_SHORT` | TPS2553 /FAULT (open-drain, active-low). Low = 3.3V_OUT overcurrent. Optional: EXTI falling edge |
| 10 | PC14-OSC32_IN | `OSC32_IN` | RCC_OSC32_IN | Set RCC LSE = Crystal/Ceramic Resonator | 32.768 kHz crystal + 12 pF cap (C3) |
| 11 | PC15-OSC32_OUT | `OSC32_OUT` | RCC_OSC32_OUT | (set by LSE) | 32.768 kHz crystal + 12 pF cap (C39) |
| 18 | PF0 | `I2C2_SDA` | I2C2_SDA (AF4) | AF open-drain, No pull, speed Low (pull-ups R3 4.7k) | Shared bus: BMI323 primary, BMP581, MMC5633, MAX-M10M |
| 19 | PF1 | `I2C2_SCL` | I2C2_SCL (AF4) | AF open-drain, No pull, speed Low (pull-ups R2 4.7k) | Shared bus: BMI323 primary, BMP581, MMC5633, MAX-M10M |
| 26 | PF6 | `QUADSPI_BK1_IO3` | QUADSPI_BK1_IO3 (AF9) | AF push-pull, No pull, speed Very High (R26 10k pull-up on board) | NAND HOLD#/SIO3 |
| 27 | PF7 | `QUADSPI_BK1_IO2` | QUADSPI_BK1_IO2 (AF9) | AF push-pull, No pull, speed Very High (R28 10k pull-up on board) | NAND WP#/SIO2 |
| 28 | PF8 | `QUADSPI_BK1_IO0` | QUADSPI_BK1_IO0 (AF10) | AF push-pull, No pull, speed Very High | NAND SI/SIO0 |
| 29 | PF9 | `QUADSPI_BK1_IO1` | QUADSPI_BK1_IO1 (AF10) | AF push-pull, No pull, speed Very High | NAND SO/SIO1 |
| 30 | PF10 | `QUADSPI_CLK` | QUADSPI_CLK (AF9) | AF push-pull, No pull, speed Very High | NAND SCLK |
| 31 | PH0-OSC_IN | `OSC_IN` | RCC_OSC_IN | Set RCC HSE = Crystal/Ceramic Resonator | 25 MHz crystal (Y1) + 8 pF cap (C2) |
| 32 | PH1-OSC_OUT | `OSC_OUT` | RCC_OSC_OUT | (set by HSE) | 25 MHz crystal (Y1) + 8 pF cap (C1) |
| 33 | NRST | `NRST` | NRST (dedicated) | No CubeMX setting | SWD connector pin 5 + C42 100 nF to GND |
| 35 | PC1 | `GPS_INT` | GPIO_Output | Output push-pull, No pull, speed Low, initial level **Low**. Label `GPS_INT` | GPS EXTINT pin. This is an INPUT on the GPS (MCU drives it). R27 10k pull-down. No PPS is wired |
| 36 | PC2_C | `PYRO_ADC_1` | ADC3_INP0 (analog) | Analog. ADC3 only (see notes). Label `PYRO_ADC_1` | Pyro channel 1 continuity divider (33k/10k). Max ~2.79 V |
| 37 | PC3_C | `PYRO_ADC_2` | ADC3_INP1 (analog) | Analog. ADC3 only (see notes). Label `PYRO_ADC_2` | Pyro channel 2 continuity divider (33k/10k). Max ~2.79 V |
| 41 | PA0 | `RFM_INT` | GPIO_EXTI0 | External interrupt, **rising edge**, No pull. Label `RFM_INT` | RFM69 G0 (DIO0 interrupt). Enable EXTI0 in NVIC |
| 61 | PF14 | `I2C_SCL_OUT` | I2C4_SCL (AF4) | AF open-drain, No pull, speed Low (R24 4.7k pull-up) | External I2C connector (I2C_BUS pin 1) |
| 62 | PF15 | `I2C_SDA_OUT` | I2C4_SDA (AF4) | AF open-drain, No pull, speed Low (R23 4.7k pull-up) | External I2C connector (I2C_BUS pin 3) |
| 67 | PE7 | `PYRO_GPIO_1` | GPIO_Output | Output push-pull, No pull, speed Low, initial level **Low**. Label `PYRO_GPIO_1` | Q2 gate: pyro channel 1 trigger (high = FET on). R20 10k pull-down |
| 68 | PE8 | `PYRO_GPIO_2` | GPIO_Output | Output push-pull, No pull, speed Low, initial level **Low**. Label `PYRO_GPIO_2` | Q3 gate: pyro channel 2 trigger (high = FET on). R21 10k pull-down |
| 69 | PE9 | `PYRO_GPIO_MAIN` | GPIO_Output | Output push-pull, No pull, speed Low, initial level **Low**. Label `PYRO_GPIO_MAIN` | Q1 gate: pyro ARM / main switch (high = T1 on, 12 V live). R22 10k pull-down |
| 78 | PB10 | `QUADSPI_BK1_NCS` | QUADSPI_BK1_NCS (AF9) | AF push-pull, No pull, speed Very High (R9 + R31 10k pull-ups on board) | NAND CS# |
| 85 | PB12 | `SPI_CS` | GPIO_Output | Output push-pull, No pull, speed High, initial level **High**. Label `SPI_CS`. In SPI2 set NSS = Disable | RFM69 CS (software chip select). No pull-up on board, so drive high early |
| 86 | PB13 | `SPI_SCK` | SPI2_SCK (AF5) | AF push-pull, No pull, speed High | RFM69 SCK |
| 87 | PB14 | `SPI_MISO` | SPI2_MISO (AF5) | AF push-pull, No pull, speed High | RFM69 MISO |
| 88 | PB15 | `SPI_MOSI` | SPI2_MOSI (AF5) | AF push-pull, No pull, speed High | RFM69 MOSI |
| 110 | PG2 | `MSD_CD` | GPIO_Input | Input, No pull (R10 10k pull-up on board). Label `MSD_CD`. Optional EXTI both edges | microSD card-detect switch. Polarity unknown: read it with a card in and out |
| 124 | PC8 | `MSD_DAT0` | SDMMC1_D0 (AF12) | AF push-pull, speed Very High, pull-up (default is fine; R6 10k on board) | microSD DAT0 |
| 125 | PC9 | `MSD_DAT1` | SDMMC1_D1 (AF12) | AF push-pull, speed Very High, pull-up (default is fine; R7 10k on board) | microSD DAT1 |
| 128 | PA9 | `UART1_TX` | USART1_TX (AF7) | AF push-pull, No pull, speed High | UART header pin 1 (3.3 V console) |
| 129 | PA10 | `UART1_RX` | USART1_RX (AF7) | AF push-pull, No pull, speed High (or Pull-up) | UART header pin 3 |
| 132 | PA13 | `SWDIO` | SYS_JTMS-SWDIO (AF0) | Set SYS Debug = Serial Wire (do not repurpose) | SWD connector pin 4 |
| 138 | PA14 | `SWCLK` | SYS_JTCK-SWCLK (AF0) | Set by SYS Debug = Serial Wire (do not repurpose) | SWD connector pin 2 |
| 140 | PC10 | `MSD_DAT2` | SDMMC1_D2 (AF12) | AF push-pull, speed Very High, pull-up (default is fine; R8 10k on board) | microSD DAT2 |
| 141 | PC11 | `MSD_CD_DAT3` | SDMMC1_D3 (AF12) | AF push-pull, speed Very High, pull-up (default is fine; R12 10k on board) | microSD CD/DAT3 |
| 142 | PC12 | `MSD_CLK` | SDMMC1_CK (AF12) | AF push-pull, No pull, speed Very High | microSD CLK |
| 143 | PD0 | `FDCAN1_RX` | FDCAN1_RX (AF9) | AF push-pull, No pull, speed Low | SN65HVD230 R (RXD) |
| 144 | PD1 | `FDCAN1_TX` | FDCAN1_TX (AF9) | AF push-pull, No pull, speed Low | SN65HVD230 D (TXD) |
| 145 | PD2 | `MSD_CMD` | SDMMC1_CMD (AF12) | AF push-pull, speed Very High, pull-up (default is fine; R5 10k on board) | microSD CMD |
| 161 | PG15 | `RFM_EN` | GPIO_Output | Output push-pull, No pull, speed Low, initial level **High**. Label `RFM_EN` | Adafruit RFM69 EN. Must be HIGH (or input) for the radio to run; low cuts its regulator |
| 162 | PB3 | `SWO` | SYS_JTDO-SWO (AF0) | Set SYS Debug = Trace Asynchronous Sw if you want SWO | SWD connector pin 6 |
| 167 | BOOT0 | `BOOT0` | BOOT0 (dedicated) | No CubeMX setting | R1 10k pull-down. No jumper on board |
| 168 | PB8 | `I2C_BACKUP_SCL` | I2C1_SCL (AF4) | AF open-drain, No pull, speed Low (R30 4.7k pull-up) | Backup BMI323 only |
| 169 | PB9 | `I2C_BACKUP_SDA` | I2C1_SDA (AF4) | AF open-drain, No pull, speed Low (R29 4.7k pull-up) | Backup BMI323 only |
 
## 3. Power and dedicated pins (nothing to configure)
 
| Pins | Name | Connected to |
|---|---|---|
| 7, 13, 25, 44, 65, 71, 84, 92, 99, 105, 113, 126, 136, 152, 160, 176 | VDD | +3.3V (100 nF each nearby, bulk 4.7 uF) |
| 6, 12, 24, 45, 47, 64, 70, 81, 83, 93, 100, 106, 112, 119, 134, 137, 151, 159, 173 | VSS | GND |
| 82, 135, 175 | VDDLDO | +3.3V |
| 80, 133, 172 | VCAP | Shorted together, 2 x 2.2 uF (C43, C44) to GND |
| 8 | VBAT | +3.3V |
| 174 | PDR_ON | +3.3V (power-down reset enabled) |
| 40 | VDDA | +3.3V (1 uF + 100 nF) |
| 39 | VREF+ | +3.3V |
| 38 | VSSA | GND |
| 14 | VSSSMPS | GND |
| 15 | VLXSMPS | Not connected (SMPS unused) |
| 16 | VDDSMPS | GND (SMPS unused, LDO supply mode) |
| 17 | VFBSMPS | GND (SMPS unused, LDO supply mode) |
| 120 | VDD50USB | +3.3V (USB unused) |
| 121 | VDD33USB | +3.3V (USB unused) |
| 48 | NC | Not connected |
 
## 4. Unused pins
 
Leave these at **Reset_State** in CubeMX (nothing connected).
 
PE2 (1), PE4 (3), PE5 (4), PE6 (5), PC13 (9), PF2 (20), PF3 (21), PF4 (22), PF5 (23), PC0 (34), PA1 (42), PA2 (43), PA3 (46), PA4 (49), PA5 (50), PA6 (51), PA7 (52), PC4 (53), PC5 (54), PB0 (55), PB1 (56), PB2 (57), PF11 (58), PF12 (59), PF13 (60), PG0 (63), PG1 (66), PE10 (72), PE11 (73), PE12 (74), PE13 (75), PE14 (76), PE15 (77), PB11 (79), PD8 (89), PD9 (90), PD10 (91), PD11 (94), PD12 (95), PD13 (96), PD14 (97), PD15 (98), PJ8 (101), PJ9 (102), PJ10 (103), PJ11 (104), PK0 (107), PK1 (108), PK2 (109), PG3 (111), PG4 (114), PG5 (115), PG6 (116), PG7 (117), PG8 (118), PC6 (122), PC7 (123), PA8 (127), PA11 (130), PA12 (131), PA15 (139), PD3 (146), PD4 (147), PD5 (148), PD6 (149), PD7 (150), PG9 (153), PG10 (154), PG11 (155), PG12 (156), PG13 (157), PG14 (158), PB4 (163), PB5 (164), PB6 (165), PB7 (166), PE0 (170), PE1 (171)
 
Free pins that are easy to use for an LED or buzzer: PE10 (72), PE14 (76), PD8 (89), PC0 (34), PF2-PF5 (20-23). Do not use PA13, PA14 or PB3, which are for SWD.
 
## 5. What is on each bus
 
| Device | Bus / pins | 7-bit address | Notes |
|---|---|---|---|
| BMI323 (primary IMU) | I2C2 | 0x69 | SDO high, CSB high. INT1/INT2 not wired, so poll it. I2C reads return 2 dummy bytes first |
| BMP581 (barometer) | I2C2 | 0x46 | SDO low, CSB high. INT not wired |
| MMC5633NJL (magnetometer) | I2C2 | 0x30 | 400 kHz max |
| MAX-M10M (GPS) | I2C2 (DDC) | 0x42 | UART pins unused. Read the stream with the u-blox DDC registers (0xFD/0xFE length, 0xFF data) |
| BMI323 (backup IMU) | I2C1 (PB8/PB9) | 0x68 | SDO low, CSB high |
| RFM69HCW (Adafruit breakout) | SPI2 + PB12 CS, PG15 EN, PA0 DIO0 | n/a | RST is tied to GND on the board, so there is no software reset |
| SPI NAND (AS5F38G04SND) | QUADSPI Bank 1 | n/a | Needs bad-block management; set the Quad Enable bit |
| microSD | SDMMC1 4-bit, card detect PG2 | n/a | No card power switch |
| SN65HVD230 CAN transceiver | FDCAN1 PD0 (RX), PD1 (TX) | n/a | RS to GND (high speed). 120 ohm termination fitted (R25) |
 
## 6. Connector pinouts
 
| Connector | Pin 1 | Pin 2 | Pin 3 | Pin 4 | Pin 5 | Pin 6 |
|---|---|---|---|---|---|---|
| SWD (Micro-Lock 6) | +3.3V | SWCLK | GND | SWDIO | NRST | SWO |
| UART (1x3 header) | UART1_TX | GND | UART1_RX | | | |
| I2C_BUS (Micro-Lock 3) | I2C_SCL_OUT | GND | I2C_SDA_OUT | | | |
| FDCAN_1 (Micro-Lock 3) | CANL | CANH | GND | | | |
| PYRO_TRIGGER_1 (Micro-Lock 2) | IGNITION_LINE (switched 12 V) | TRIGGER_1_N | | | | |
| PYRO_TRIGGER_2 (Micro-Lock 2) | IGNITION_LINE (switched 12 V) | TRIGGER_2_N | | | | |
| 12V_IN (Micro-Lock 2) | +12V | GND | | | | |
| 3.3V_IN (Micro-Lock 2) | +3.3V | GND | | | | |
| 3.3V_OUT (Micro-Lock 2) | Switched 3.3 V (about 1 A limit) | GND | | | | |
 
## 7. Firmware reminders
 
- Pyro fires only when **PE9 (arm) AND PE7 or PE8 (trigger)** are high. Initialise all three LOW and keep fire pulses short (about 100-250 ms).
- Continuity check: set PE9 high with PE7/PE8 low, then read PC2_C / PC3_C. A connected e-match reads high, an open circuit reads near 0 V.
- Drive PG15 (radio EN) high and PB12 (radio CS) high at start-up.
- Put SD and QuadSPI DMA buffers in AXI SRAM, 32-byte aligned, and handle cache (clean/invalidate or use a non-cacheable MPU region).
- If the debugger cannot connect after flashing, use connect-under-reset (NRST is on the SWD connector).
 