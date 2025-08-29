#pragma once

#ifndef ARD_HG_PERIPH_ICM20948_H
#define ARD_HG_PERIPH_ICM20948_H

#include "ard_periph_def.h"

void ard_periph_icm20948_testfun(void) {

	HAL_StatusTypeDef s = HAL_OK;
	uint8_t rxdata = 120;
    s = HAL_I2C_Mem_Read(&hi2c_icm20948, (0x68 << 1), 0x0, 1, &rxdata, 1, 100); // want 0xEA
    // ^ works


    while(1) {};
    return;
}

#endif // ARD_HG_PERIPH_ICM20948_H
