#pragma once

#ifndef ARD_HG_PERIPH_RFM95_H
#define ARD_HG_PERIPH_RFM95_H

#include "ard_periph_def.h"

#include "vendor/stm32_hal_rfm95/rfm95.h"

uint8_t ard_util_random_uint8(uint8_t max_val) {
	return 11 % (max_val + 1);
}

void ard_vendor_rfm95_precision_sleep_until(uint32_t ticks_target) {
	while (HAL_GetTick() < ticks_target) {}
}


static rfm95_handle_t rh = {
	.spi_handle = &hspi_rfm95,
	.nss_pin = GPIO_PIN_1,
	.nss_port = GPIOB,
	.nrst_pin = GPIO_PIN_12,
	.nrst_port = GPIOB,
	.device_address = {0x0,0x3,0x0,0x0},
	.network_session_key = {0x0,0x0,0x0,0x0, 0x0,0x0,0x0,0xa, 0x0,0x0,0x0,0x0, 0x0,0x0,0x0,0x0},
	.application_session_key = {0x0,0x0,0x0,0x0, 0x0,0x0,0xb,0x0, 0x0,0x0,0x0,0x0, 0x0,0x0,0x0,0x0},
	.receive_mode = RFM95_RECEIVE_MODE_NONE,
	.random_int = ard_util_random_uint8,
	.precision_tick_frequency = (uint32_t)1000 /*(uint32_t)HAL_GetTickFreq()*/,
	.precision_tick_drift_ns_per_s = 0,
	.get_precision_tick = HAL_GetTick,
	.precision_sleep_until = ard_vendor_rfm95_precision_sleep_until,
	.interrupt_times = {10,10,10},
};

ard_status_t ard_periph_rfm95_global_init(void) {

	uint8_t s = rfm95_init(&rh);
	if (1 != s) {
		return ARD_STATUS_ERROR;
	}

	rfm95_set_power(&rh, 10);

	return ARD_STATUS_OK;
}

ard_status_t ard_periph_rfm95_global_transmit_buf(const uint8_t* buffer, size_t buffer_len) {

	uint8_t s = rfm95_send_receive_cycle(&rh, &(buffer[0]), buffer_len);
	if (1 != s) {
		return ARD_STATUS_ERROR;
	}

	return ARD_STATUS_OK;
}

void ard_periph_rfm95_testfun(void) {

	uint8_t s = rfm95_init(&rh);
	rfm95_set_power(&rh, 2);
	while (!s) {}

	uint8_t txdata[] = {
		0x1, 0x2, 0x3, 0x4,
	};

	uint8_t ss = rfm95_send_receive_cycle(&rh, &txdata[0], sizeof(txdata));
	while (!ss) {}

	uint8_t a = 0;
	a++;

	while (1) {}
	return;
}

void HAL_GPIO_EXTI_Callback(uint16_t gpio_pin) {

	if (gpio_pin == GPIO_PIN_8) {
		rfm95_on_interrupt(&rh, RFM95_INTERRUPT_DIO0);
	}

	return;
}

#endif // ARD_HG_PERIPH_RFM95_H
