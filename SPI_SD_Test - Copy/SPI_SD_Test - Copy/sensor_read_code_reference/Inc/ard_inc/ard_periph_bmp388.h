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

ard_status_t ard_periph_bmp388_init_default(ard_periph_bmp388_handle_t* handle);
float ard_periph_bmp388_read_pressure_pa(ard_periph_bmp388_handle_t* handle);
float ard_periph_bmp388_read_temperature_c(ard_periph_bmp388_handle_t* handle);
float ard_periph_bmp388_calc_altitude_m(ard_periph_bmp388_handle_t* handle, float pressure_pa, float pressure_pa_reference);
void ard_periph_bmp388_testfun(void);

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
	float device_alt = 0;

	while (1) {
		HAL_Delay(100);
		BMP388_ReadRawPressTempTime(&hbmp388, &raw_press, &raw_temp, &sensor_time);
		BMP388_CompensateRawPressTemp(&hbmp388, raw_press, raw_temp, &press, &temp);
		device_alt = BMP388_FindAltitude(101000.f, press);
	}

	return;
}


#endif // ARD_HG_PERIPH_BMP388_H
