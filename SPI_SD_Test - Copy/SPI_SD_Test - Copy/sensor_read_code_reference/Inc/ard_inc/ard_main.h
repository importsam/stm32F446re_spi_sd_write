#pragma once

#ifndef ARD_HG_MAIN_H
#define ARD_HG_MAIN_H

#include "ard_periph_def.h"
#include "ard_periph_bmp388.h"
//#include "ard_periph_icm20948.h"
#include "ard_periph_lsm6dso.h"
//#include "ard_periph_rfm95.h"

typedef struct {
	uint32_t time;
	float bmptemp;
	float imutemp;
	float pressure;
	float altitude;
	float accelx;
	float accely;
	float accelz;
	float angx;
	float angy;
	float angz;
} __attribute__((packed)) txdata_t;

// comment out if failing :)
ARD_UTIL_STATIC_ASSERT(sizeof(txdata_t) == 4+4+4+4+4+12+12, "ARD_STATIC_ERROR: txdata_t is wrong size.");

void ard_main(void) {

//	ard_comm_canard_testfun();
//	ard_periph_rfm95_testfun();
//	ard_periph_lsm6dso_testfun();
//	ard_periph_icm20948_testfun();
//	ard_periph_bmp388_testfun();

	ard_periph_bmp388_handle_t hbmp;
	ard_periph_lsm6dso_handle_t hlsm;

	ard_periph_bmp388_init_default(&hbmp);
	ard_periph_lsm6dso_init_default(&hlsm);
//	ard_periph_rfm95_global_init();

	float pressure_pa;
	float temperature_c;
	float altitude_m;

	ard_vec3_t accel;

	txdata_t txdata = {0};
	uint32_t loop_count = 0x0;
	while (1) {

		HAL_Delay(10); // wait 10 ms (mitchell: idk if neccecary)

		pressure_pa = ard_periph_bmp388_read_pressure_pa(&hbmp);
		temperature_c = ard_periph_bmp388_read_temperature_c(&hbmp);
		altitude_m = ard_periph_bmp388_calc_altitude_m(&hbmp, pressure_pa, 101000.0f);

		accel = ard_periph_lsm6dso_read_accel(&hlsm);

		txdata.time = loop_count;
		txdata.pressure = pressure_pa;
		txdata.bmptemp = temperature_c;
		txdata.altitude = altitude_m;
		txdata.accelx = accel.x;
		txdata.accely = accel.y;
		txdata.accelz = accel.z;

		//ard_periph_rfm95_global_transmit_buf((const uint8_t*)&txdata, sizeof(txdata));

		// transmit just time data
//		ard_periph_rfm95_global_transmit_buf((const uint8_t*)&txdata.time, sizeof(txdata.time));

		loop_count++;
	}

	// leave as-is
	while (1) {}
	return;
}

#endif // ARD_HG_MAIN_H
