#pragma once

#ifndef ARD_HG_PERIPH_BMP388_H
#define ARD_HG_PERIPH_BMP388_H

#include "ard_def.h"
#include "ard_periph_def.h"

#include "vendor/BMP388_STM32_HAL/BMP388.h"

typedef struct {
    BMP388_HandleTypeDef handle;
    I2C_HandleTypeDef* phi2c;
    uint16_t dev_addr_7bit;
} ard_periph_bmp388_handle_t;

// Function declarations only (remove the implementations from header)
ard_status_t ard_periph_bmp388_init_default(ard_periph_bmp388_handle_t* handle);
float ard_periph_bmp388_read_pressure_pa(ard_periph_bmp388_handle_t* handle);
float ard_periph_bmp388_read_temperature_c(ard_periph_bmp388_handle_t* handle);
float ard_periph_bmp388_calc_altitude_m(ard_periph_bmp388_handle_t* handle, float pressure_pa, float pressure_pa_reference);
void ard_periph_bmp388_testfun(void);

#endif // ARD_HG_PERIPH_BMP388_H
