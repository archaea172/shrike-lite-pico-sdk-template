#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

#include "fpga/fpga_util.hpp"
#include "FPGA_bitstream_MCU_bin.h"


int main() {
    stdio_init_all();

    fpga_spi_init();

    bool ok = fpga_program_mcu_mode((const uint8_t*)FPGA_bitstream_MCU_bin, (size_t)FPGA_bitstream_MCU_bin_len);

    const uint LED_PIN = 4;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    if (!ok) {
        gpio_put(LED_PIN, 1);
        while (1) tight_loop_contents();
    }

    while (true) {
        gpio_put(LED_PIN, 1);
        sleep_ms(200);
        gpio_put(LED_PIN, 0);
        sleep_ms(200);
    }
}
