#include "ard_inc/ard_periph_bmp388.h"

#include "ard_inc/ard_def.h"
#include "ard_inc/ard_periph_def.h"

#include <stdint.h>

#define ARD_UTIL_BIT(n) ((0b1UL)<<(n))
// (mitch) could be simplified alot but i just wunna be safe
#define ARD_UTIL_BIT_IS_HIGH8(val,bitn) (((BIT(bitn))&(*(uint8_t*)&(val)))!=(0b0U))

#define BMP388_REG_ERR 0x02
#define BMP388_REG_STATUS 0x03
#define BMP388_REG_CMD 0x7E

#define BMP388_REGMASK_STATUS_cmd_rdy (BIT(4))
#define BMP388_REGMASK_ERR_cmd_err (BIT(1))

void ard_util_delay_ms(uint32_t ms) {
    HAL_Delay(ms);
}

typedef struct {
    uint16_t sda_pin; // = GPIO_PIN_[0...15]
    uint16_t scl_pin;
    GPIO_TypeDef* sda_port; // GPIO[A...G]
    GPIO_TypeDef* scl_port;
} ard_bus_i2c_hw_t;

typedef struct {
    uint16_t whoami_mem_addr;
    uint8_t whoami_val_expected;
} ard_bus_i2c_meta_t;

ard_status_t ard_bus_i2c_mem_read(I2C_HandleTypeDef* phi2c, uint8_t dev_addr_8bit, uint8_t mem_addr, uint8_t* prxbuf, uint16_t rxbuf_size) {
#ifndef ARD_CONFIG_NO_ERROR_CHECKS
    HAL_StatusTypeDef s = HAL_ERROR;
    s =
#endif // ARD_CONFIG_NO_ERROR_CHECKS
    HAL_I2C_Mem_Read(phi2c, dev_addr_8bit, (uint16_t)mem_addr, I2C_MEMADD_SIZE_8BIT, prxbuf, rxbuf_size, 100);
#ifndef ARD_CONFIG_NO_ERROR_CHECKS
    if (HAL_OK != s) {
        return ARD_STATUS_ERROR;
    }
#endif // ARD_CONFIG_NO_ERROR_CHECKS
    return ARD_STATUS_OK;
}

ard_status_t ard_bus_i2c_mem_write(I2C_HandleTypeDef* phi2c, uint8_t dev_addr_8bit, uint8_t mem_addr, uint8_t* ptxbuf, uint16_t txbuf_size) {
#ifndef ARD_CONFIG_NO_ERROR_CHECKS
    HAL_StatusTypeDef s = HAL_ERROR;
    s =
#endif // ARD_CONFIG_NO_ERROR_CHECKS
    HAL_I2C_Mem_Write(phi2c, dev_addr_8bit, (uint16_t)mem_addr, I2C_MEMADD_SIZE_8BIT, ptxbuf, txbuf_size, 100);
#ifndef ARD_CONFIG_NO_ERROR_CHECKS
    if (HAL_OK != s) {
        return ARD_STATUS_ERROR;
    }
#endif // ARD_CONFIG_NO_ERROR_CHECKS
    return ARD_STATUS_OK;
}

ard_status_t bmp388_reset_soft(ard_periph_bmp388_handle_t* phandle) {
    ard_status_t s = ARD_STATUS_ERROR;

    uint8_t reg_rxval = 0x0;
    uint8_t cmd_val = 0xB6; // softreset

    s = ard_bus_i2c_mem_read(phandle->phi2c, phandle->dev_addr_7bit << 1, BMP388_REG_STATUS, &reg_rxval, 1);
    if (ARD_STATUS_OK != s) {
        return s;
    }
    if ((reg_rxval & BMP388_REGMASK_STATUS_cmd_rdy) != BMP388_REGMASK_STATUS_cmd_rdy) {
        return ARD_STATUS_ERROR;
    }
    s = ard_bus_i2c_mem_write(phandle->phi2c, phandle->dev_addr_7bit << 1, BMP388_REG_CMD, &cmd_val, 1);
    if (ARD_STATUS_OK != s) {
        return s;
    }
    // Could not find data on how long a softreset takes the chip.
    ard_util_delay_ms(2);
    s = ard_bus_i2c_mem_read(phandle->phi2c, phandle->dev_addr_7bit << 1, BMP388_REG_ERR, &reg_rxval, 1);
    if (ARD_STATUS_OK != s) {
        return s;
    }
    if ((reg_rxval & BMP388_REGMASK_ERR_cmd_err)) {
        return ARD_STATUS_ERROR;
    }
    return ARD_STATUS_OK;
}

ard_status_t ard_periph_bmp388_init_hw(ard_periph_bmp388_handle_t* phandle, ard_bus_i2c_hw_t* phw, ard_bus_i2c_meta_t* pmeta) {
    uint8_t whoami_val_recieved = 17 + pmeta->whoami_val_expected; // must be different to expected whoami val
    ard_status_t s = ARD_STATUS_ERROR;
    s = ard_bus_i2c_mem_read(phandle->phi2c, phandle->dev_addr_7bit << 1, pmeta->whoami_mem_addr, &whoami_val_recieved, sizeof(whoami_val_recieved));
    if (ARD_STATUS_OK != s) {
        return s;
    }
    if (whoami_val_recieved != pmeta->whoami_val_expected) {
        return ARD_STATUS_ERROR;
    }
    s = bmp388_reset_soft(phandle);
    if (ARD_STATUS_OK != s) {
        return s;
    }

    // Add missing return statement
    return ARD_STATUS_OK;
}

ard_status_t ard_periph_bmp388_init_default(ard_periph_bmp388_handle_t* handle) {
    handle->handle.hi2c = &hi2c_bmp388;

    HAL_StatusTypeDef s = BMP388_Init(&handle->handle);
    if (HAL_OK != s) {
        return ARD_STATUS_ERROR;
    }

    BMP388_SetTempOS(&handle->handle, BMP388_NO_OVERSAMPLING);
    BMP388_SetPressOS(&handle->handle, BMP388_OVERSAMPLING_8X);
    BMP388_SetIIRFilterCoeff(&handle->handle, BMP3_IIR_FILTER_COEFF_3);
    BMP388_SetOutputDataRate(&handle->handle, BMP3_ODR_50_HZ);

    return ARD_STATUS_OK;
}

float ard_periph_bmp388_read_pressure_pa(ard_periph_bmp388_handle_t* handle) {
    uint32_t pressure_pa_raw;
    uint32_t temperature_c_raw;
    uint32_t time_raw;
    float pressure_pa;
    float temperature_c;

    BMP388_ReadRawPressTempTime(&handle->handle, &pressure_pa_raw, &temperature_c_raw, &time_raw);
    BMP388_CompensateRawPressTemp(&handle->handle, pressure_pa_raw, temperature_c_raw, &pressure_pa, &temperature_c);

    return pressure_pa;
}

float ard_periph_bmp388_read_temperature_c(ard_periph_bmp388_handle_t* handle) {
    uint32_t pressure_pa_raw;
    uint32_t temperature_c_raw;
    uint32_t time_raw;
    float pressure_pa;
    float temperature_c;

    BMP388_ReadRawPressTempTime(&handle->handle, &pressure_pa_raw, &temperature_c_raw, &time_raw);
    BMP388_CompensateRawPressTemp(&handle->handle, pressure_pa_raw, temperature_c_raw, &pressure_pa, &temperature_c);

    return temperature_c;
}

float ard_periph_bmp388_calc_altitude_m(ard_periph_bmp388_handle_t* handle, float pressure_pa, float pressure_pa_reference) {
    float altitude_m = BMP388_FindAltitude(pressure_pa_reference, pressure_pa);
    return altitude_m;
}

void ard_periph_bmp388_testfun(void) {
    BMP388_HandleTypeDef hbmp388;
    hbmp388.hi2c = &hi2c_bmp388;
    BMP388_Init(&hbmp388);
    BMP388_SetTempOS(&hbmp388, BMP388_NO_OVERSAMPLING);
    BMP388_SetPressOS(&hbmp388, BMP388_OVERSAMPLING_8X);
    BMP388_SetIIRFilterCoeff(&hbmp388, BMP3_IIR_FILTER_COEFF_3);
    BMP388_SetOutputDataRate(&hbmp388, BMP3_ODR_50_HZ);

    uint32_t raw_press = 0;
    uint32_t raw_temp = 0;
    uint32_t sensor_time = 0;
    float press = 0;
    float temp = 0;
    float device_alt = 0; // This variable is set but not used - warning will remain unless you use it

    while (1) {
        HAL_Delay(100);
        BMP388_ReadRawPressTempTime(&hbmp388, &raw_press, &raw_temp, &sensor_time);
        BMP388_CompensateRawPressTemp(&hbmp388, raw_press, raw_temp, &press, &temp);
        device_alt = BMP388_FindAltitude(101000.f, press);

        // If you want to eliminate the warning, either use device_alt or add:
        // (void)device_alt; // Suppress unused variable warning
    }

    return;
}
