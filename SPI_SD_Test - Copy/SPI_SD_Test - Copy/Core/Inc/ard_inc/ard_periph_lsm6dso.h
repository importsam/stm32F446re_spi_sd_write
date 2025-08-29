#pragma once

#ifndef ARD_HG_PERIPH_LSM6DSO_H
#define ARD_HG_PERIPH_LSM6DSO_H

#include "ard_def.h"
#include "ard_periph_def.h"

#include "vendor/stm32_lsm6dso/lsm6dso.h"

int32_t ard_periph_lsm6dso_intf_init(void) { return 0; }
int32_t ard_periph_lsm6dso_intf_deinit(void) { return 0; }
int32_t ard_periph_lsm6dso_intf_get_tick(void) { return 0; }
void ard_periph_lsm6dso_intf_delay(uint32_t ms) {
    HAL_Delay(ms);
}
int32_t ard_periph_lsm6dso_intf_read_reg(uint16_t dev_addr, uint16_t mem_addr, uint8_t* prxdata, uint16_t len) { 
    HAL_StatusTypeDef s = HAL_I2C_Mem_Read(&hi2c_lsm6dso, dev_addr, mem_addr, 1, prxdata, len, 100);
    return !(HAL_OK == s);
}
int32_t ard_periph_lsm6dso_intf_write_reg(uint16_t dev_addr, uint16_t mem_addr, uint8_t* ptxdata, uint16_t len) { 
    HAL_StatusTypeDef s = HAL_I2C_Mem_Write(&hi2c_lsm6dso, dev_addr, mem_addr, 1, ptxdata, len, 100);
    return !(HAL_OK == s);
}

typedef struct {
    LSM6DSO_Object_t handle;
} ard_periph_lsm6dso_handle_t;

ard_status_t ard_periph_lsm6dso_init_default(ard_periph_lsm6dso_handle_t* handle) {

    LSM6DSO_IO_t lsmio = {
    		.Address    =(0x6A<<1),
			.BusType    =0x0U,
			.Init       =ard_periph_lsm6dso_intf_init,
            .DeInit     =ard_periph_lsm6dso_intf_deinit,
            .WriteReg   =ard_periph_lsm6dso_intf_write_reg,
            .ReadReg    =ard_periph_lsm6dso_intf_read_reg,
            .GetTick    =ard_periph_lsm6dso_intf_get_tick,
            .Delay      =ard_periph_lsm6dso_intf_delay,
    };
    LSM6DSO_RegisterBusIO(&handle->handle, &lsmio);
    int32_t s = LSM6DSO_Init(&handle->handle);
    if (0 != s) {
        return ARD_STATUS_ERROR;
    }

    LSM6DSO_ACC_Enable(&handle->handle);

    return ARD_STATUS_OK;
}

typedef union {
    struct {    
        int32_t x;
        int32_t y;
        int32_t z;
    };
    int32_t data[3];
} ard_vec3_t;

ard_vec3_t ard_periph_lsm6dso_read_accel(ard_periph_lsm6dso_handle_t* handle) {
    LSM6DSO_Axes_t accax = {0,0,0};
    LSM6DSO_ACC_GetAxes(&handle->handle, &accax);
    ard_vec3_t v;
    v.x = accax.x;
    v.y = accax.y;
    v.z = accax.z;
    return v;
}

void ard_periph_lsm6dso_testfun(void) {

    HAL_StatusTypeDef s = HAL_OK;
	uint8_t rxdata = 120;
    s = HAL_I2C_Mem_Read(&hi2c_lsm6dso, (0x6A << 1), 0xF, 1, &rxdata, 1, 100); // want 0x6C
    // ^ works

    LSM6DSO_Object_t lsm;
    LSM6DSO_IO_t lsmio = {
    		.Address    =(0x6A<<1),
			.BusType    =0x0U,
			.Init       =ard_periph_lsm6dso_intf_init,
            .DeInit     =ard_periph_lsm6dso_intf_deinit,
            .WriteReg   =ard_periph_lsm6dso_intf_write_reg,
            .ReadReg    =ard_periph_lsm6dso_intf_read_reg,
            .GetTick    =ard_periph_lsm6dso_intf_get_tick,
            .Delay      =ard_periph_lsm6dso_intf_delay,
    };
    LSM6DSO_RegisterBusIO(&lsm, &lsmio);
    LSM6DSO_Init(&lsm);
    
    uint8_t whoami_val = 118;
    LSM6DSO_ReadID(&lsm, &whoami_val);

    LSM6DSO_ACC_Enable(&lsm);
    LSM6DSO_Axes_t accax = {1,2,3};

    while(1) {

        LSM6DSO_ACC_GetAxes(&lsm, &accax);        

    };

    return;
}

#endif // ARD_HG_PERIPH_LSM6DSO_H
