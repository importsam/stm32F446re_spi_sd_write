#pragma once

#ifndef ARD_HG_PERIPH_CAN_H
#define ARD_HG_PERIPH_CAN_H

#include "ard_periph_def.h"

void ard_periph_can_testfun(void) {

	const CAN_TxHeaderTypeDef txheader = {
		.StdId = /*my (11 bit) can id*/ 0,
		.ExtId = /*my extended (29 bit) can id*/ 0,
		.IDE = CAN_ID_STD, // or CAN_ID_EXT for extended can (29 bit identifier/id)
		.RTR = CAN_RTR_DATA, // or CAN_RTR_REMOTE
		.DLC = 8, // 8 (max) bytes
		.TransmitGlobalTime = DISABLE, // uses 2 of our 8 data bytes
	};

	uint8_t mydata[8] = {0};

	uint32_t usingmailbox = CAN_TX_MAILBOX0; // 0 or 1 or 2
	HAL_CAN_AddTxMessage(&hcan_bus, &txheader, &mydata, &usingmailbox);


	return;
}

#endif // ARD_HG_PERIPH_CAN_H
