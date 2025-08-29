#pragma once

#ifndef ARD_HG_MAIN_H
#define ARD_HG_MAIN_H

#include "ard_periph_def.h"
#include "ard_periph_bmp388.h"
//#include "ard_periph_icm20948.h"
#include "ard_periph_lsm6dso.h"
//#include "ard_periph_rfm95.h"

#include "main.h"
#include "fatfs.h"
#include <stdio.h>
#include <string.h>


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


static void blink_led1(uint8_t count) {
//	first turn off the leds
    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);



    for (uint8_t i = 0; i < count; i++) {
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
        HAL_Delay(200);
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
        HAL_Delay(200);
    }
}

void ard_main(void) {

//	ard_comm_canard_testfun();
//	ard_periph_rfm95_testfun();
//	ard_periph_lsm6dso_testfun();
//	ard_periph_icm20948_testfun();
//	ard_periph_bmp388_testfun();

	DWORD free_clusters;
	FATFS* getFreeFs;
	uint8_t sd_initialised = 0;

	ard_periph_bmp388_handle_t hbmp;
	ard_periph_lsm6dso_handle_t hlsm;

	ard_periph_bmp388_init_default(&hbmp);
	ard_periph_lsm6dso_init_default(&hlsm);
	//	ard_periph_rfm95_global_init();

    // FatFs variables
    FATFS FatFs;
    FIL fil;
    FRESULT fres;
    UINT bytesWrote;
//    DWORD free_clusters;
//    FATFS* getFreeFs;


    char databuffer[200];
      float pressure_pa;
      float temperature_c;
      float altitude_m;
      ard_vec3_t accel;
      txdata_t txdata = {0};
      uint32_t loop_count = 0;

	// Add a longer delay for SD card power-up
	  HAL_Delay(500);

	  // Mount the file system
	  //THIS IS SECTION OF CODE: MOUNTING THE SD CARD
	  // IF IT FAILS THEN IT WILL BLINK LED1 FOREVER
	  fres = f_mount(&FatFs, "", 1); // 1=mount now, ""=default drive
	  if (fres != FR_OK) {
		  // if it fails to mount the sd it will keep blinking at you
	        while(1) {
	            blink_led1(1);
	            return;
	        }
	  }

	  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
	  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);

	  // SECTION 2 - 2 BLINKS ON FAIL

	  fres = f_getfree("", &free_clusters, &getFreeFs);
	  if (fres == FR_OK) {
	      // Estimate free bytes (assuming 512-byte sectors; adjust for your card)
	      uint32_t free_bytes = free_clusters * getFreeFs->csize * 512;
	      if (free_bytes < 2000) {  // Less than 2KB free? Stop logging
	          f_close(&fil);
	          while (1) {
	              blink_led1(5);  // 5 blinks for "disk full" error
	          }
	      }
	  }



	  // Try to write a file
	  fres = f_open(&fil, "test3.txt", FA_WRITE | FA_OPEN_ALWAYS | FA_CREATE_ALWAYS);
	  if (fres != FR_OK) {
		  while (1) {
			  blink_led1(1); // 1 blinks for Section 1 failure
			  return;
		  }
	  }

	  const char* header = "Time,Pressure_Pa,Temp_C,Altitude_m,AccelX,AccelY,AccelZ\r\n";
	  fres = f_write(&fil, header, strlen(header), &bytesWrote);
	  if (fres != FR_OK || bytesWrote != strlen(header)) {
		  f_close(&fil);
		  while (1) {
			  blink_led1(2); // 2 blinks for Section 2 failure
			  return;
		  }
	  }

	  sd_initialised=1;

	  // before writing data to the sd card, we need the csv column titles

		while (loop_count < 1000) {

			HAL_Delay(10);

			pressure_pa = ard_periph_bmp388_read_pressure_pa(&hbmp);
			temperature_c = ard_periph_bmp388_read_temperature_c(&hbmp);
			altitude_m = ard_periph_bmp388_calc_altitude_m(&hbmp, pressure_pa, 101000.0f);
			accel = ard_periph_lsm6dso_read_accel(&hlsm);

			// Fill data structure
			txdata.time = loop_count;
			txdata.pressure = pressure_pa;
			txdata.bmptemp = temperature_c;
			txdata.altitude = altitude_m;
			txdata.accelx = accel.x;
			txdata.accely = accel.y;
			txdata.accelz = accel.z;

            // Format as txt in csv format and write to SD card
            snprintf(databuffer, sizeof(databuffer),
                    "%lu,%.3f,%.2f,%.2f,%.4f,%.4f,%.4f\r\n",
                    txdata.time, txdata.pressure, txdata.bmptemp,
                    txdata.altitude, txdata.accelx, txdata.accely, txdata.accelz);

            fres = f_write(&fil, databuffer, strlen(databuffer), &bytesWrote);
            if (fres != FR_OK || bytesWrote != strlen(databuffer)) {
				f_close(&fil);
				while (1) {
					blink_led1(3); // 3 blinks for Section 3 failure
					return;
				}
			}

            fres = f_sync(&fil);
            if (fres != FR_OK) {
				f_close(&fil);
				while (1) {
					blink_led1(5); // 5 blinks for Section 5 failure
					return;
				}
			}

			loop_count++;
	 }


	 // Close the file
	 f_close(&fil);
	 f_mount(NULL, "", 0);

	 HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
	 HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);

//	 alternate between led1 and led2 to indicate finish
	 for(int j = 0; j < 5; j++){
	    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
	    HAL_Delay(300);
	    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
	    HAL_Delay(50);
	    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
	    HAL_Delay(300);
	    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
	    HAL_Delay(50);
	 }

	// leave as-is
	while (1) {}
	return;
}

#endif // ARD_HG_MAIN_H
