#include "fpga_util.hpp"

void fpga_spi_pins_hiz(void)
{
    gpio_set_function(FPGA_SCK,  GPIO_FUNC_SIO);
    gpio_set_function(FPGA_MOSI, GPIO_FUNC_SIO);
    gpio_set_function(FPGA_MISO, GPIO_FUNC_SIO);

    gpio_set_dir(FPGA_SCK,  GPIO_IN);
    gpio_set_dir(FPGA_MOSI, GPIO_IN);
    gpio_set_dir(FPGA_MISO, GPIO_IN);

    gpio_disable_pulls(FPGA_SCK);
    gpio_disable_pulls(FPGA_MOSI);
    gpio_disable_pulls(FPGA_MISO);
}

void fpga_spi_init(void)
{
    gpio_init(FPGA_CS);
    gpio_set_dir(FPGA_CS, GPIO_OUT);
    gpio_put(FPGA_CS, 0);

    gpio_init(FPGA_EN);  gpio_set_dir(FPGA_EN,  GPIO_OUT);
    gpio_init(FPGA_PWR); gpio_set_dir(FPGA_PWR, GPIO_OUT);

    gpio_pull_down(FPGA_MISO);

    spi_init(spi0, 8 * 1000 * 1000);
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_LSB_FIRST);

    gpio_set_function(FPGA_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(FPGA_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(FPGA_MISO, GPIO_FUNC_SPI);

    gpio_put(FPGA_PWR, 1);
    gpio_put(FPGA_EN,  1);
}

void spi_write_zeros(size_t nbytes)
{
    uint8_t z[64] = {0};
    while (nbytes)
    {
        size_t chunk = (nbytes > sizeof(z)) ? sizeof(z) : nbytes;
        spi_write_blocking(spi0, z, chunk);
        nbytes -= chunk;
    }
}

bool fpga_program_mcu_mode(const uint8_t *bit, size_t len)
{
    sleep_ms(3);

    gpio_put(FPGA_CS, 1);
    sleep_us(3);
    gpio_put(FPGA_CS, 0);

    absolute_time_t t0 = get_absolute_time();
    while (gpio_get(FPGA_MISO) != 0)
    {
        if (absolute_time_diff_us(t0, get_absolute_time()) > 500000)
        {
            return false;
        }
    }

    spi_write_zeros(320 * 4);

    spi_write_blocking(spi0, bit, len);

    for (int i = 0; i < 2000; i++)
    {
        if (gpio_get(FPGA_MISO)) break;
        spi_write_zeros(4);
    }

    if (!gpio_get(FPGA_MISO)) return false;

    gpio_put(FPGA_CS, 1);
    fpga_spi_pins_hiz();
    return true;
}
