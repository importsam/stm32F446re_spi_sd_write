#pragma once

#ifndef ARD_HG_PERIPH_DEF_H
#define ARD_HG_PERIPH_DEF_H


#include "main.h"
#include "stm32f4xx_hal.h"

#define BIT(n) (1U << (n))





extern I2C_HandleTypeDef hi2c1;
#define hi2c_bmp388 hi2c1

extern I2C_HandleTypeDef hi2c2;
#define hi2c_icm20948 hi2c2

extern I2C_HandleTypeDef hi2c3;
#define hi2c_lsm6dso hi2c3

extern SPI_HandleTypeDef hspi1;
#define hspi_rfm95 hspi1

//extern CAN_HandleTypeDef hcan1;
//#define hcan_bus hcan1



#endif // ARD_HG_PERIPH_DEF_H
