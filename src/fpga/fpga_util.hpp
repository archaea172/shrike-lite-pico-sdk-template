#pragma once

#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/spi.h"

#include <cstdint>

const uint FPGA_CS   = 1;   // SPI_SS
const uint FPGA_SCK  = 2;   // SPI_SCLK
const uint FPGA_MOSI = 3;   // SPI_SI
const uint FPGA_MISO = 0;   // SPI_SO / CONFIG (input)

const uint FPGA_EN  = 13;
const uint FPGA_PWR = 12;

void fpga_spi_pins_hiz(void);
void fpga_spi_init(void);
void spi_write_zeros(size_t nbytes);
bool fpga_program_mcu_mode(const uint8_t *bit, size_t len);