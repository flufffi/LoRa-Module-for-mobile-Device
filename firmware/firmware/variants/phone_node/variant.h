/*
 * variant.h - pin assignment of my LoRa Phone Node PCB
 *
 * ProMicro nRF52840 (SuperMini, 13 pins per side) + Waveshare Core1262-HF
 *
 *   KiCad net     GPIO     ProMicro pin   Core1262 pin
 *   ---------------------------------------------------
 *   LORA_CS       P1.13    17             14  CS
 *   LORA_SCK      P1.11    16             13  CLK
 *   LORA_MOSI     P1.15    18             12  MOSI
 *   LORA_MISO     P0.02    19             11  MISO
 *   LORA_BUSY     P0.29    20              9  BUSY
 *   LORA_DIO1     P0.10    15              6  DIO1
 *   LORA_RESET    P0.09    14             10  RESET
 *   LORA_RXEN     P0.17     6              3  RXEN
 *   +3.3V         VCC      22              8  3V3
 *   (on the PCB)                           4  TXEN bridged to 5 DIO2
 *
 * Based on the MeshCore ProMicro variant (MIT, (c) 2023 Seeed K.K.,
 * (c) 2025 Scott Powell / rippleradios.com).
 */

#pragma once

#include "WVariant.h"

// Pin numbers in this variant are the real GPIO numbers, there is no extra lookup table to check.
#define P0_(n)  (n)
#define P1_(n)  (32 + (n))

////////////////////////////////////////////////////////////////////////////////
// Clock

#define VARIANT_MCK           (64000000ul)
#define USE_LFRC              // internal 32 kHz oscillator, not every ProMicro clone has the crystal fitted

////////////////////////////////////////////////////////////////////////////////
// LoRa module (Core1262-HF)

#define P_LORA_NSS            P1_(13)
#define P_LORA_SCLK           P1_(11)
#define P_LORA_MOSI           P1_(15)
#define P_LORA_MISO           P0_(2)
#define P_LORA_BUSY           P0_(29)
#define P_LORA_DIO_1          P0_(10)
#define P_LORA_RESET          P0_(9)

#define SX126X_RXEN           P0_(17)   // antenna switch: receive
#define SX126X_TXEN           (-1)      // antenna switch: transmit, done by DIO2 on the PCB
#define SX126X_DIO2_AS_RF_SWITCH  true
#define SX126X_DIO3_TCXO_VOLTAGE  (1.8f)

////////////////////////////////////////////////////////////////////////////////
// On the ProMicro itself

#define PIN_VCC_EN            P0_(13)   // high = 3.3 V on the VCC pin, this is what feeds the Core1262

#define PIN_LED               P0_(15)   // blue LED
#define LED_BUILTIN           PIN_LED
#define LED_BLUE              PIN_LED   // name used inside the Bluetooth library
#define LED_STATE_ON          1

////////////////////////////////////////////////////////////////////////////////
// Settings the Arduino core wants to see

#define PINS_COUNT            (48)      // P0.00 - P0.31 and P1.00 - P1.15
#define NUM_DIGITAL_PINS      (48)
#define NUM_ANALOG_INPUTS     (0)
#define NUM_ANALOG_OUTPUTS    (0)
#define ADC_RESOLUTION        12

// SPI is only used for the Core1262.
#define SPI_INTERFACES_COUNT  1
#define SPI_32MHZ_INTERFACE   1         // puts "SPI" on SPIM2. The default SPIM3 can corrupt data (nRF52840 anomaly 198)
#define PIN_SPI_SCK           P_LORA_SCLK
#define PIN_SPI_MISO          P_LORA_MISO
#define PIN_SPI_MOSI          P_LORA_MOSI
#define PIN_SPI_NSS           P_LORA_NSS

// UART and I2C have to be defined, but nothing is connected and the firmware never starts them.
#define PIN_SERIAL1_RX        P0_(8)
#define PIN_SERIAL1_TX        P0_(6)

#define WIRE_INTERFACES_COUNT 1
#define PIN_WIRE_SDA          P1_(4)
#define PIN_WIRE_SCL          P0_(11)
